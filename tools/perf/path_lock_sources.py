"""Measure JS lock completions and the busiest non-extra-data Enter return sites."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import path_lock_mix as mix
from tools.perf.scalar_batch import change

DIGEST = '671a3a537bc013b0b98f6100483f6d984ecc6de3b61ef481cdeb87e3717c8679'
BASE_EXTEND, BASE_PREPARE, BASE_INSTRUMENT = mix.extend, mix.prepare, mix.instrument
JS = ('jsEnter', 'jsLeave', 'jsExtraEnter', 'jsColdEnter', 'jsColdLeave')


def extend(source):
    code = BASE_EXTEND(source)
    marker = 'static inline U lock_fast('
    before = 'hit:\n    addr+=guest;'
    require(code.count(marker) == code.count(before) == 1, 'unexpected source hooks')
    return code.replace(marker, Path(__file__).with_suffix('.inc').read_text()+marker).replace(
        before, '''hit:
    if (!exiting && addr!=0xad5b00u) record_source(target,a,0);
    addr+=guest;''')


def prepare(host):
    with patch.multiple(mix, extend=extend, DIGEST=DIGEST):
        raw = BASE_PREPARE(host)
    change(host, 'critical', [
        ('  const records=new Map();', '''  const records=new Map();
  let jsEnter=0,jsLeave=0,extra=0,coldEnter=0,coldLeave=0;
  function jsLocks() {return [jsEnter,jsLeave,extra,coldEnter,coldLeave];}'''),
        ('    sync(p,r);\n    if (locks) publish(r);', '''    if (locks && !probe) {
      if (leave) {
        jsLeave++;
        if (r.slot<0) coldLeave++;
      } else {
        jsEnter++;
        if (r.slot<0) coldEnter++;
        if (p===0xad5b00) extra++;
        else locks.jsSite(p);
      }
    }
    sync(p,r);
    if (locks) publish(r);'''),
        ('available,lockProvider', 'available,lockProvider,jsLocks')])
    change(host, 'runtime', [('lockBatch,lockCount,', '''lockBatch,lockCount,
    jsLocks:critical.jsLocks,
    takeSites(){
      const rows=[];
      let small=0,smallJS=0;
      for(let i=0;i<32;i++) {
        const packed=BigInt.asUintN(64,candidate.srcRow(i));
        if(!packed) break;
        const cached=Number((packed>>24n)&0xfffffn),js=Number(packed>>44n);
        if(cached+js>=8) rows.push([Number(packed&0xffffffn),cached,js]);
        else {small+=cached;smallJS+=js;}
      }
      // Bound the 120s browser result. Keep less frequent calls in totals.
      if(rows.length>10) {
        rows.sort((a,b)=>(b[1]+b[2])-(a[1]+a[2]));
        for(const [,hit,js] of rows.splice(10)) {small+=hit;smallJS+=js;}
      }
      return [candidate.srcReset()>>>0,small,smallJS,rows];
    },''')])
    return raw


def instrument(routes):
    BASE_INSTRUMENT(routes)
    mime, read = routes[mix.SOAK]
    code = read().decode()
    for marker, replacement in [
        ('  let priorMix=rt.lockMix();', '''  let priorMix=rt.lockMix(),priorJS=rt.jsLocks();
  const sourceRows=[];
  rt.takeSites();'''),
        ('        priorMix=mix;', '''        priorMix=mix;
        const currentJS=rt.jsLocks();
        sourceRows.push([currentJS.map((n,i)=>n-priorJS[i]),...rt.takeSites()]);
        priorJS=currentJS;'''),
        ('mixTotals:priorMix,', 'mixTotals:priorMix,jsTotals:priorJS,sourceRows:sourceRows.splice(0),')]:
        require(code.count(marker) == 1, 'unexpected source route')
        code = code.replace(marker, replacement)
    routes[mix.SOAK] = mime, lambda: code.encode()


def check_js(row):
    require(len(row) == len(JS) and all(type(n) is int and 0 <= n < 2**53 for n in row)
            and max(row[2:4]) <= row[0] and row[4] <= row[1], 'invalid JS lock counts')


def decode(row, cached):
    js, missed, small, small_js, sites = row
    check_js(js)
    require(len(sites) <= 10 and all(type(n) is int and 0 <= n < 2**32 for n in (missed, small, small_js)),
            'invalid site coverage')
    hits, fallback = Counter(), Counter()
    for pc, n, m in sites:
        require(type(pc) is int and 0x401000 <= pc < 0x9e0000 and pc not in hits and
                all(type(v) is int and 0 <= v < 2**20 for v in (n, m)) and n+m >= 8, 'invalid source')
        hits[pc], fallback[pc] = n, m
    left = cached['otherLocks']-sum(hits.values())-small
    right = js[0]-js[2]-sum(fallback.values())-small_js
    require(min(left, right) >= 0 and left+right == missed, 'source totals disagree')
    counts = Counter(dict(zip(JS, js)), frames=1, cachedEnters=cached['enters'], cachedLeaves=cached['leaves'],
                     cachedOther=cached['otherLocks'], small=small+small_js, omitted=missed)
    return counts, hits, fallback


def report(group):
    counts, hits, js = group
    def fraction(a, b):
        return a/b if b else None
    enters = counts['cachedEnters']+counts['jsEnter']
    leaves = counts['cachedLeaves']+counts['jsLeave']
    fields = (*JS, 'frames', 'cachedEnters', 'cachedLeaves', 'cachedOther', 'small', 'omitted')
    return dict({k: counts[k] for k in fields}, operations=enters+leaves,
                jsShare=fraction(counts['jsEnter']+counts['jsLeave'], enters+leaves),
                jsEnterShare=fraction(counts['jsEnter'], enters),
                jsLeaveShare=fraction(counts['jsLeave'], leaves),
                ranked=[dict(site=hex(pc), cached=hits[pc], js=js[pc]) for pc, _ in (hits+js).most_common(12)])


def summarize(samples):
    baseline = samples[0]
    require(not baseline['sourceRows'], 'unexpected source preroll')
    totals = baseline['jsTotals']
    check_js(totals)
    groups = {name: (Counter(), Counter(), Counter()) for name in ('all', 'ordinary', 'slow', 'received')}
    peaks = {}
    end = 0
    for prev, cur in zip(samples, samples[1:]):
        rows = cur['sourceRows']
        require(len(rows) == len(cur['mixRows']) == len(cur['locks']) == len(cur['frameRows']) > 0,
                'missing source rows')
        check_js(cur['jsTotals'])
        arrivals = {r[0] for r in cur['demand']['rows'] if sum(r[4:])}
        for i, row in enumerate(rows):
            frame = prev['frame']+1+i
            us, _, wait, park = cur['frameRows'][i]
            end += us
            cached = mix.decode(cur['mixRows'][i], cur['locks'][i])
            group = decode(row, cached)
            totals = [a+b for a, b in zip(totals, row[0])]
            kind = 'received' if frame in arrivals else 'ordinary' if us-wait-park <= 50000 else 'slow'
            for key in ('all', kind):
                for aggregate, delta in zip(groups[key], group):
                    aggregate.update(delta)
            operations = cached['locks']+sum(row[0][:2])
            for label, score in [('mostCached', cached['locks']), ('mostOperations', operations),
                                 ('mostJS', sum(row[0][:2])), ('near102s', operations)]:
                if label == 'near102s' and not 95000000 <= end <= 110000000:
                    continue
                if label not in peaks or score > peaks[label]['score']:
                    peaks[label] = dict(score=score, frame=frame, endMs=end/1000, ms=us/1000,
                                        waitMs=wait/1000, yieldMs=park/1000, kind=kind, **report(group))
        require(totals == cur['jsTotals'], 'JS totals disagree')
    return dict(jsFields=list(JS), peaks=peaks, groups={k: report(v) for k, v in groups.items()})


def run(*args, **kwargs):
    with patch.multiple(mix, prepare=prepare, instrument=instrument, DIGEST=DIGEST):
        data = mix.run(*args, **kwargs)
    data['lockSources'] = summarize(data['reload']['soak'])
    return data


def evidence(data):
    with patch.object(mix, 'DIGEST', DIGEST):
        result = mix.evidence(data)
    sources = summarize(data['reload']['soak'])
    require(data['lockSources'] == sources, 'changed sources')
    return dict(lockSources=sources, **result)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output', 'replay'):
        cli.add_argument('--'+name, type=Path)
    cli.add_argument('--from-wasm')
    cli.add_argument('--io3', action='store_true')
    cli.add_argument('--music-timer', action='store_true')
    args = cli.parse_args()
    options = (args.chrome, args.build, args.output, args.from_wasm)
    if args.replay:
        require(not any(options) and not args.io3 and not args.music_timer, 'replay takes no options')
        data = json.loads(args.replay.read_bytes())
    else:
        require(all(options) and not args.output.exists() and args.output.parent.is_dir(),
                'provide Chrome, build, seed and fresh output')
        data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build,
                   io3=args.io3, timer=args.music_timer)
    result = evidence(data)
    if not args.replay:
        with args.output.open('x') as out:
            json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(json.dumps(result["lockSources"]))
