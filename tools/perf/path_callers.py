"""Locate caller transitions and timed activity between collection and submission."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import path_collect, path_phases
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

INITIAL = '49bdd03288dc4415e6001ca98fa212073b53b1533d3e4731461736bba851ba77'
DIGEST = "0bff6dd2008dd49338c2f380d034a7ab65ff9a5d511ec56130b4ffbef94945a9"
BASE = path_collect.extend
PREPARE = path_phases.prepare
INSTRUMENT = path_phases.instrument
SUBMIT = (0x630ed2, 0x631160, 0x631dee, 0x637763)
COLLECT = tuple(x+0x16 for x in SUBMIT)
LABELS = ('', 'thread', 'check', 'endCheck', 'remove', 'endRemove', 'listAlloc', 'listFree', 'lookup11', 'inventory')

CODE = """
IMPORT(activity) void activity(U,U);
static volatile U GLOBAL enabled,observing;
EXPOSE(watch) void watch(U on) { enabled=on; observing=0; }
static inline U addrAt(U sp0,U offset) {
    if (sp0<65536 || bytes<offset+4 || sp0>bytes-offset-4) return 0;
    U value=load(guest+sp0+offset);
    return value-base<length ? value : 0;
}
// Capture before a lock mirror can overwrite the call frame. Only
// publish committed events. High byte is the tag, low 24 bits a code PC.
static inline U classify(U p,U a) {
    if (p!=tid && p!=enter && p!=leave) return 0;
    U target=addrAt(a,0);
    if (p==tid) return target==0x4529b2 ? 0x1000000|addrAt(a,12) : 0;
    U ret=addrAt(a,8);
    if (p==leave) {
        if (target!=0x401027) return 0;
        return ret==0x66c51e ? 0x3000000|addrAt(a,28) :
               ret==0x66ca22 ? 0x5000000|addrAt(a,28) : 0;
    }
    if (target==0x497b2a) {
        if (ret==0x66c4c2) return 0x2000000|addrAt(a,28);
        if (ret==0x66c90c) return 0x4000000|addrAt(a,28);
    }
    if (target==0x401a67 && addrAt(a,20)==0x401eb1 && addrAt(a,32)==0x5db967)
        return 0x6000000|addrAt(a,56);
    if (target==0x401d11 && addrAt(a,20)==0x401ed3 && addrAt(a,28)==0x5dba14)
        return 0x7000000|addrAt(a,52);
    if (target==0x41cd8e && addrAt(a,24)==0x41e7c7) return 0x8000000|addrAt(a,32);
    if (target==0x41e5d2 || target==0x41cb73 || target==0x41e513) return 0x9000000;
    return 0;
}
"""


def extend(source):
    code = BASE(source)
    for old, new in [
        ('IMPORT(pathMark) void pathMark(U,U,Counter,Counter);', CODE+'IMPORT(pathMark) void pathMark(U,U,Counter,Counter,U);'),
        ('mark=boundary(p);', '''mark=boundary(p);
        U event=0,route=0;
        if (mark==1 || mark==5 || mark==6 || mark==7)
            route=addrAt(load(regs+16),mark==1 ? 40 : 28);
        else if (!mark && observing && thread==1) event=classify(p,load(regs+16));'''),
        ('if (mark) pathMark(mark,thread,lock_enters+lock_leaves,lookups);', '''if (mark) {
            observing=enabled && (mark==6 || mark==7);
            pathMark(mark,thread,lock_enters+lock_leaves,lookups,route);
        } else if (event) {
            activity(event>>24,event&0xffffff);
            if ((event>>24)==9) observing=0;
        }''')]:
        require(code.count(old) == 1, 'unexpected caller hook')
        code = code.replace(old, new)
    return code


RUNTIME = """
  const pathClock=new Float64Array(32768),tags=new Uint8Array(32768),callers=new Uint32Array(32768);
  let used=0,watching=false,pathRecord;
  function activity(kind,pc) {
    if (used<pathClock.length) {
      pathClock[used]=performance.now();
      tags[used]=kind;
      callers[used]=pc;
    }
    used++;
  }
  function watchStart() { watching=true; candidate.watch(1); }
  function watchPresent(frame,previous) {
    if (!watching || !pathEvents.length) return;
    if (pathEvents.filter(e=>e[1]===1).length>=16) {
      watching=false;
      candidate.watch(0);
      pathRecord={frame,previous,events:pathEvents.slice()};
    } else {
      candidate.watch(1);
      used=0;
    }
  }
  function watchTake() {
    if (!pathRecord) return null;
    const {frame,previous,events}=pathRecord;
    pathRecord=null;
    if (used>pathClock.length || events.length>1024) throw Error('caller overflow');
    const rows=[];
    for (let i=0;i<used;i++) rows.push([Math.round((pathClock[i]-previous)*1000),tags[i],callers[i]]);
    return {frame,points:events.map(e=>e.slice(5)),rows};
  }
"""


def prepare(host):
    with patch.object(path_phases, 'DIGEST', DIGEST), patch.object(path_phases, 'extend', extend):
        raw = PREPARE(host)
    change(host, 'runtime', [
        ('  const pathEvents=[];', RUNTIME+'  const pathEvents=[];'),
        ('function pathMark(kind,thread,hits,lookups)', 'function pathMark(kind,thread,hits,lookups,route)'),
        ('Number(hits),Number(lookups)]', 'Number(hits),Number(lookups),route,used]'),
        ('advance,pathMark,', 'advance,pathMark,activity,'),
        ('pathEvents,pathLookups:', 'watchStart,watchPresent,watchTake,pathEvents,pathLookups:')])
    return raw


def instrument(routes):
    INSTRUMENT(routes)
    mime, read = routes[SOAK]
    code = read().decode()
    for old, new in [
        ('rt.pathEvents.length=0;', 'rt.pathEvents.length=0;\n  rt.watchStart();'),
        ('    const lookups=rt.pathLookups();', '    rt.watchPresent(frame,previous);\n    const lookups=rt.pathLookups();'),
        ('phases:phases.splice(0),', 'callTrace:rt.watchTake(),phases:phases.splice(0),')]:
        require(code.count(old) == 1, 'unexpected caller frame hook')
        code = code.replace(old, new)
    routes[SOAK] = mime, lambda: code.encode()


def run(image, chrome, key, build):
    with patch.object(path_phases, 'prepare', prepare), patch.object(path_phases, 'instrument', instrument), \
            patch.object(path_collect, 'DIGEST', DIGEST):
        return path_collect.run(image, chrome, key, build)


def profile(marks, trace, *, initial=False):
    """Attribute activity by both route and temporal adjacency, not CPU self time."""
    points, events = trace['points'], trace['rows']
    require(len(marks) == len(points) <= 1024 and len(events) <= 32768, 'invalid activity lengths')
    starts = Counter()
    groups = {}
    sites = {}
    edges = {}
    totals = Counter()
    workloads = {}
    prior = 0
    search = False
    collect = None
    for i, ((t, kind, thread, h, l), (route, stop)) in enumerate(zip(marks, points)):
        require(type(route) is int and type(stop) is int and prior <= stop <= len(events), 'invalid caller offset')
        if kind == 1:
            require(route in SUBMIT, 'unexpected submit return')
            starts[hex(route)] += 1
        elif kind in (5, 6, 7):
            require(route in COLLECT, 'unexpected collection return')
            if kind == 5:
                collect = route
            else:
                require(route == collect, 'collection caller changed')
                collect = None
        else:
            require(not route, 'unexpected caller')
        if kind in (3, 4):
            search = kind == 3
        if not i:
            require(stop == 0, 'unexpected preroll')
            continue
        t0, last, owner, h0, l0 = marks[i-1]
        activity = events[prior:stop]
        prior = stop
        if last not in (6, 7):
            require(not activity, 'activity outside collection gap')
        if kind != 1 or last not in (6, 7) or owner != thread or search:
            continue
        require(thread == 1, 'expected main thread')
        gap = t-t0
        key = (hex(points[i-1][0]), last == 6, hex(route))
        group = groups.setdefault(key, dict(source=key[0], yes=key[1], target=key[2], gaps=0, us=0, locks=0, lookups=0))
        group['gaps'] += 1
        group['us'] += gap
        group['locks'] += h-h0
        group['lookups'] += l-l0
        totals.update(gaps=1, us=gap, locks=h-h0, lookups=l-l0)
        # Count adjacent *observations*. Uninstrumented guest work can
        # occur between them. An inventory hit stops recording for this gap.
        visits = 0
        inventory = False
        for j, (_, tag, pc) in enumerate(activity):
            if tag == 9:
                require(j+1 == len(activity), 'activity after inventory cutoff')
                inventory = True
            elif tag == 1 and pc == 0x5f614e:
                visits += 1
                if [r[1] for r in activity[j+1:j+3]] == [6, 7]:
                    totals['listPairs'] += 1
            elif tag == 2 and pc == 0x63474d:
                totals['queueChecks'] += 1
                if [(r[1], r[2]) for r in activity[j+1:j+4]] == [
                        (3, 0x63474d), (4, 0x63475d), (5, 0x63475d)]:
                    totals['queueRemovals'] += 1
        bucket = ('inventory' if inventory else '0-4' if visits < 5 else '5-14' if visits < 15 else '15+')
        work = workloads.setdefault(bucket, dict(gaps=0, us=0, locks=0, visits=0, maxUs=0))
        work['gaps'] += 1
        work['us'] += gap
        work['locks'] += h-h0
        work['visits'] += visits
        work['maxUs'] = max(work['maxUs'], gap)
        prev, label = t0, 'collect'
        seen = set()
        spans = {}
        for at, tag, pc in [*activity, (t, 0, 0)]:
            require(all(type(x) is int for x in (at, tag, pc)) and prev <= at <= t and
                    0 <= tag < len(LABELS) and (not pc or 0x400000 <= pc < 0x1000000), 'invalid activity')
            # Initial run checked one word below the list caller. Its
            # allocation and free sites were correct. Ignore the extra word.
            if initial and tag in (6, 7):
                pc = 0
            current = LABELS[tag]+'@'+hex(pc) if tag else 'submit'
            edge = edges.setdefault((label, current), dict(start=label, end=current, us=0, events=0, maxUs=0))
            edge['events'] += 1
            edge['us'] += at-prev
            edge['maxUs'] = max(edge['maxUs'], at-prev)
            label, prev = current, at
            if tag == 0:
                continue
            site = sites.setdefault(current, dict(site=current, hits=0, gaps=0, coverageUs=0, slow=0))
            site['hits'] += 1
            if current not in seen:
                site['gaps'] += 1
                site['coverageUs'] += gap
                site['slow'] += gap >= 1000
                seen.add(current)
            if tag in (2, 4, 6):
                spans[tag] = at
            if tag in (3, 5, 7) and tag-1 in spans:
                totals[LABELS[tag-1]+'Us'] += at-spans.pop(tag-1)
    require(sum(e['us'] for e in edges.values()) == totals['us'], 'unaccounted gap time')
    return dict(frame=trace['frame'], submissions=dict(starts), totals=dict(totals), workloads=workloads,
                routes=sorted(groups.values(), key=lambda g:-g['us']),
                sites=sorted(sites.values(), key=lambda s:(-s['slow'], -s['hits']))[:32],
                intervals=sorted(edges.values(), key=lambda e:-e['us'])[:32])


def evidence(data):
    digest = data['sidecarSha256']
    require(digest in (INITIAL, DIGEST), 'unexpected caller helper')
    with patch.object(path_collect, 'DIGEST', digest):
        summary = path_collect.evidence(data)
    samples = data['reload']['soak']
    traces = [s['callTrace'] for s in samples if s['callTrace'] is not None]
    require(len(traces) == 1 and traces[0]['frame'] == summary['frame'], 'unexpected caller frame')
    marks = next(m for s in samples for n, _, m in s['phases'] if n == summary['frame'])
    result = profile(marks, traces[0], initial=digest == INITIAL)
    totals = result['totals']
    require(summary['counts']['toSubmit'] == totals['gaps'] and
            summary['parts']['toSubmit'] == [totals[k] for k in ('us', 'locks', 'lookups')],
            'different collection gap totals')
    return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--from-wasm', required=True)
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm, args.build)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    print(json.dumps(evidence(data), indent=2))
