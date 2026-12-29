"""Rank batched import returns between submissions on the first dense path frame.

Main guest thread only. Exclude releases and boundary events. A PC with
caller zero has no classified parent. Gap duration is coverage, not exclusive
cost. The top 48 entries per interval are retained, so a nonzero omitted
count makes the reported per-site hits and coverage lower bounds.
"""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import path_inventory
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

DIGEST = '9a64500b40b024f583494b601564642d583c4a4ce4ad2ad69283650e99e696e5'
BASE_EXTEND = path_inventory.extend
BASE_PREPARE = path_inventory.prepare
BASE_INSTRUMENT = path_inventory.instrument

# Capture only after a submission release and until the next boundary. No
# guest writes. Read selected callers before any aliased lock mirror writes.
CODE = """
IMPORT(pathHit) void pathHit(U,U);
static volatile U GLOBAL armed,between;
EXPOSE(siteArm) void siteArm(U enabled) { armed=enabled; between=0; }
static inline U parentPC(U a) {
    if (a<65536 || bytes<36 || a>bytes-36) return 0;
    a+=guest;
    U pc0=load(a),offset=0;
    if (pc0==0x401a67) offset=load(a+20)==0x401eb1 ? 32 : 20;
    else if (pc0==0x401d11) offset=load(a+20)==0x401ed3 ? 28 : 20;
    else if (pc0==0x41cd8e) {
        U child=load(a+24);
        offset=(child>=0x41d107 && child<=0x41d3f7 && (child&15)==7) ? 32 : 24;
    } else if (pc0==0x48f9fc) offset=32;
    else if (pc0==0x497b2a) offset=8;
    if (!offset) return 0;
    U ret=load(a+offset);
    return ret-base<length ? ret : 0;
}
"""


def extend(source):
    source = BASE_EXTEND(source)
    for old, new in [
        ('static inline U lock_fast(', CODE+'static inline U lock_fast('),
        ('mark=boundary(p);', '''mark=boundary(p);
        U observer=between && thread==1 && !mark && p!=leave;
        U caller=observer && p==enter ? parentPC(load(regs+16)) : 0;'''),
        ('inv_c+=target==0x41e513;', '''inv_c+=target==0x41e513;
        if (target==0x41e5d2 || target==0x41cb73 || target==0x41e513) between=0;'''),
        ('        if (mark) pathMark(', '''        if (mark) between=armed && mark==2;
        if (observer && between && pc-base<length) pathHit(pc,caller);
        if (mark) pathMark(''')]:
        require(source.count(old) == 1, 'unexpected path site hook')
        source = source.replace(old, new)
    return source


# Append pairs to fixed typed arrays. Defer histogram construction until
# checkpoint. The first dense frame stops recording, even on overflow.
RUNTIME = """
  const hitPC=new Uint32Array(65536),hitParent=new Uint32Array(65536);
  let hitCount=0,siteFrame,siteEvents,tracking=false;
  function pathHit(pc,parent) {
    if (hitCount<hitPC.length) {
      hitPC[hitCount]=pc;
      hitParent[hitCount]=parent;
    }
    hitCount++;
  }
  function siteStart() {
    hitCount=0;
    tracking=true;
    candidate.siteArm(1);
  }
  function sitePresent(frame) {
    if (!tracking || !pathEvents.length) return;
    let submits=0;
    for (const e of pathEvents) if (e[1]===1) submits++;
    if (submits>=16) {
      tracking=false;
      candidate.siteArm(0);
      siteFrame=frame;
      siteEvents=pathEvents.slice();
    } else {
      hitCount=0;
      candidate.siteArm(1);
    }
  }
  function siteTake() {
    if (!siteEvents) return null;
    const events=siteEvents;
    siteEvents=null;
    if (hitCount>hitPC.length || events.length>1024) throw Error('path site overflow');
    const rows=[];
    for (let j=1;j<events.length;j++) {
      const a=events[j-1],b=events[j];
      if (a[1]!==2 || b[1]!==1 || a[5].some((x,i)=>x!==b[5][i])) continue;
      const freq=new Map();
      for (let k=a[6];k<b[6];k++) {
        const key=hitPC[k]*0x1000000+hitParent[k];
        freq.set(key,(freq.get(key)??0)+1);
      }
      const ranked=Array.from(freq,([key,n])=>[Math.floor(key/0x1000000),key%0x1000000,n]);
      ranked.sort((a,b)=>b[2]-a[2]);
      rows.push([j-1,b[6]-a[6],ranked.slice(0,48)]);
    }
    return {frame:siteFrame,hitCount,rows};
  }
"""


def prepare(host):
    with patch.object(path_inventory, 'DIGEST', DIGEST), patch.object(path_inventory, 'extend', extend):
        raw = BASE_PREPARE(host)
    change(host, 'runtime', [
        ('  const pathEvents=[];', RUNTIME+'  const pathEvents=[];'),
        ('[Number(a),Number(b),Number(c)]]', '[Number(a),Number(b),Number(c)],hitCount]'),
        ('advance,pathMark,', 'advance,pathMark,pathHit,'),
        ('pathEvents,inventory:', 'siteStart,sitePresent,siteTake,pathEvents,inventory:')])
    return raw


def instrument(routes):
    BASE_INSTRUMENT(routes)
    mime, read = routes[SOAK]
    code = read().decode()
    for old, new in [
        ('rt.pathEvents.length=0;', 'rt.pathEvents.length=0;\n  rt.siteStart();'),
        ('    const inv=rt.inventory();', '    rt.sitePresent(frame);\n    const inv=rt.inventory();'),
        ('phases:phases.splice(0),', 'siteTrace:rt.siteTake(),phases:phases.splice(0),')]:
        require(code.count(old) == 1, 'unexpected path site frame hook')
        code = code.replace(old, new)
    routes[SOAK] = mime, lambda: code.encode()


def summarize(samples):
    gaps = []
    inventory = path_inventory.summarize(samples, first_gaps=gaps)
    frame = inventory['firstSearch']['frame']
    traces = [s['siteTrace'] for s in samples if s['siteTrace'] is not None]
    if not traces and not any(e[1] == 1 for s in samples for _, _, m in s['phases'] for e in m):
        return dict(frame=None, coverage=path_inventory.coverage([])['withoutSites'], hits=0,
                    omitted=0, ranked=[], byHits=[])
    require(len(traces) == 1 and traces[0]['frame'] == frame, 'first search is not the dense frame')
    trace = traces[0]
    require(type(trace['hitCount']) is int and 0 <= trace['hitCount'] <= 65536, 'invalid capture length')
    expected = {g['index']: g for g in gaps if not any(g['counts'])}
    marks = next(m for s in samples for n, _, m in s['phases'] if n == frame)
    counts = next(c for s in samples for n, c in s['inventoryMarks'] if n == frame)
    want = [i for i, (a, b) in enumerate(zip(marks, marks[1:]))
            if a[1] == 2 and b[1] == 1 and counts[i] == counts[i+1]]
    require(len(marks) <= 1024 and sum(m[1] == 1 for m in marks) >= 16 and
            [i for i, _, _ in trace['rows']] == want, 'unexpected site gap order')
    total = kept = captured = 0
    sites = {}
    for index, size, entries in trace['rows']:
        require(type(size) is int and 0 <= size <= 65536 and len(entries) <= 48, 'invalid histogram')
        captured += size
        gap = expected.pop(index, None)
        require(len({(pc,parent) for pc,parent,_ in entries}) == len(entries) and
                all(type(v) is int for e in entries for v in e) and
                all(0x400000 <= pc < 0x1000000 and (not parent or 0x400000 <= parent < 0x1000000)
                    and n > 0 for pc,parent,n in entries), 'bad site entry')
        seen = sum(n for _,_,n in entries)
        require(seen <= size and (seen == size or len(entries) == 48), 'missing path site hits')
        if gap is None:
            continue  # search spans both marks
        total += size
        kept += seen
        for pc, parent, hits in entries:
            row = sites.setdefault((pc,parent), dict(pc=hex(pc), caller=hex(parent), gaps=0, hits=0, us=0))
            row['gaps'] += 1
            row['hits'] += hits
            row['us'] += gap['us']
    require(not expected and captured <= trace['hitCount'], 'missing site intervals')
    return dict(frame=frame, coverage=path_inventory.coverage(gaps)['withoutSites'], hits=total,
                omitted=total-kept, ranked=sorted(sites.values(), key=lambda r:(-r['gaps'], -r['hits']))[:32],
                byHits=sorted(sites.values(), key=lambda r:-r['hits'])[:16])


def evidence(data):
    """Reconcile a saved background run against the original frame and lock counters."""
    with patch.object(path_inventory, 'DIGEST', DIGEST):
        stats = path_inventory.evidence(data)
    result = summarize(data['reload']['soak'])
    require(result == data['pathSites'] and result['coverage'] == stats['firstGaps']['withoutSites'],
            'changed path site evidence')
    return result


def run(image, chrome, key, build, mode):
    with patch.object(path_inventory, 'DIGEST', DIGEST), patch.object(path_inventory, 'prepare', prepare), \
            patch.object(path_inventory, 'instrument', instrument):
        data = path_inventory.run(image, chrome, key, build, mode)
    data['pathSites'] = summarize(data['reload']['soak'])
    return data


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--background', choices=('0', '1'), required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build, args.background)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'))
    print(data['pathSites'])
