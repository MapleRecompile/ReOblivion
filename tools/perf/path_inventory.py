"""Count three extra-data lock sites at each path boundary and Present."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import path_phases
from tools.perf.scalar_batch import change
from tools.perf.scalar_soak import SOAK

DIGEST = '1a1b25494b486c7f925164192b56949e71bec468773c94edb536e1511a28f282'
SITES = ['0x41e5d2', '0x41cb73', '0x41e513']
BASE_EXTEND = path_phases.extend
BASE_INSTRUMENT = path_phases.instrument


def extend(source):
    source = BASE_EXTEND(source)
    for old, new in [
        ('IMPORT(pathMark) void pathMark(U,U,Counter,Counter);', '''
IMPORT(pathMark) void pathMark(U,U,Counter,Counter,Counter,Counter,Counter);
static volatile Counter GLOBAL inv_a,inv_b,inv_c;
EXPOSE(inventory) Counter inventory(U i) {
    Counter a=inv_a,b=inv_b,c=inv_c;
    return i==0 ? a : i==1 ? b : i==2 ? c : 0;
}'''),
        ('if (!exiting && addr==0xad5b00 && target==0x41cd8e) lookups++;', '''if (!exiting && addr==0xad5b00) {
        lookups+=target==0x41cd8e;
        inv_a+=target==0x41e5d2;
        inv_b+=target==0x41cb73;
        inv_c+=target==0x41e513;
    }'''),
        ('pathMark(mark,thread,lock_enters+lock_leaves,lookups);',
         'pathMark(mark,thread,lock_enters+lock_leaves,lookups,inv_a,inv_b,inv_c);')]:
        require(source.count(old) == 1, 'unexpected inventory counter hook')
        source = source.replace(old, new)
    return source


BASE_PREPARE = path_phases.prepare


def prepare(host):
    with patch.object(path_phases, 'DIGEST', DIGEST), patch.object(path_phases, 'extend', extend):
        raw = BASE_PREPARE(host)
    change(host, 'runtime', [
        ('function pathMark(kind,thread,hits,lookups)', 'function pathMark(kind,thread,hits,lookups,a,b,c)'),
        ('Number(hits),Number(lookups)]', 'Number(hits),Number(lookups),[Number(a),Number(b),Number(c)]]'),
        ('pathEvents,pathLookups:', 'pathEvents,inventory:()=>[0,1,2].map(i=>Number(candidate.inventory(i))),pathLookups:')])
    return raw


def instrument(routes):
    # Keep all five original phase fields untouched. Inventory mark vectors
    # use the same frame origin and index as the corresponding phase marks.
    BASE_INSTRUMENT(routes)
    mime, read = routes[SOAK]
    code = read().decode()
    for old, new in [
        ('  const phases=[];', '''  const phases=[],inventoryRows=[],inventoryMarks=[];
  let priorInventory=rt.inventory();'''),
        ('    if (rt.pathEvents.length) {', '''    const inv=rt.inventory();
    const relative=values=>values.map((x,i)=>x-priorInventory[i]);
    inventoryRows.push(relative(inv));
    if (rt.pathEvents.length) {
      inventoryMarks.push([frame,rt.pathEvents.map(event=>relative(event[5]))]);'''),
        ('    priorLookups=lookups;', '    priorLookups=lookups;\n    priorInventory=inv;'),
        ('phases:phases.splice(0),', '''phases:phases.splice(0),inventory:priorInventory,
      inventoryRows:inventoryRows.splice(0),inventoryMarks:inventoryMarks.splice(0),''')]:
        require(code.count(old) == 1, 'unexpected inventory frame hook')
        code = code.replace(old, new)
    routes[SOAK] = mime, lambda: code.encode()


def vector(values):
    require(len(values) == len(SITES) and all(type(x) is int and 0 <= x < 2**53 for x in values),
            'invalid inventory counts')
    return values


def add(a, b):
    return [x+y for x, y in zip(a, b, strict=True)]


def summarize(samples, *, first_gaps=None):
    phases = path_phases.summarize(samples)
    first = samples[0]
    require(first['frame'] == 0 and not first['inventoryRows'] and not first['inventoryMarks'],
            'unexpected inventory preroll')
    prior = vector(first['inventory'])
    rows = []
    active = set()
    for before, after in zip(samples, samples[1:]):
        frames = after['inventoryRows']
        require(len(frames) == len(after['locks']) == len(after['frameRows']) == after['frame']-before['frame']
                and len(after['inventoryMarks']) == len(after['phases']), 'incomplete inventory window')
        marked = {}
        for (frame, lookups, marks), (index, counts) in zip(after['phases'], after['inventoryMarks']):
            require(type(index) is int and index == frame and len(counts) == len(marks), 'unmatched inventory marks')
            marked[frame] = (lookups, marks, counts)
        for i, values in enumerate(frames):
            frame = before['frame']+i+1
            prior = add(prior, vector(values))
            hits = after['locks'][i]
            us = after['frameRows'][i][0]
            require(sum(values) <= hits, 'inventory exceeds cached locks')
            row = dict(frame=frame, us=us, locks=hits, counts=values)
            rows.append(row)
            if frame not in marked:
                continue
            lookups, marks, counts = marked[frame]
            last = [0, 0, 0, 0, 0]
            prev = [0, 0, 0]
            gaps = []
            parts = {name: [0, 0, 0] for name in ('before', 'submit', 'search', 'between', 'tail')}
            for j, (point, current) in enumerate(zip([*marks, [us, 0, 0, hits, lookups]], [*counts, values])):
                t, kind, thread, h, l = point
                delta = vector([x-y for x, y in zip(vector(current), prev)])
                require(sum(delta)+l-last[4] <= h-last[3], 'inventory overlaps other lock sites')
                # Use path_gaps.partition's priority, carrying open locks across
                # Presents. Only count adjacent exit -> entry pairs outside search.
                name = ('search' if 3 in active else 'submit' if 1 in active else
                        'before' if not j else 'tail' if not kind else 'between')
                parts[name] = add(parts[name], delta)
                if name == 'between' and last[1] == 2 and kind == 1:
                    gaps.append(dict(index=j-1, startUs=last[0], us=t-last[0], locks=h-last[3],
                                     lookups=l-last[4], counts=delta, threads=[last[2], thread]))
                if kind:
                    if kind % 2:
                        active.add(kind)
                    else:
                        active.remove(kind-1)
                last, prev = point, current
            if first_gaps is not None and frame == phases['firstSearch']['frame']:
                first_gaps.extend(gaps)
            row.update(parts=parts, gaps=len(gaps), gapCounts=[sum(g['counts'][i] for g in gaps) for i in range(3)],
                       busiest=max(gaps, key=lambda g:g['locks'], default=None),
                       longest=max(gaps, key=lambda g:g['us'], default=None),
                       mostInventory=max(gaps, key=lambda g:sum(g['counts']), default=None))
        require(prior == vector(after['inventory']), 'inventory checkpoint mismatch')
    return dict(sites=SITES, totals=[a-b for a, b in zip(prior, first['inventory'])],
                firstSearch=rows[phases['firstSearch']['frame']-1],
                mostLocks=max(rows, key=lambda r:r['locks']),
                mostInventory=max(rows, key=lambda r:sum(r['counts'])))


def coverage(gaps):
    """Only direct release-to-submit gaps, excluding overlapping searches."""
    def total(items):
        return dict(gaps=len(items), us=sum(g['us'] for g in items),
                    entries=[sum(g['counts'][i] for g in items) for i in range(len(SITES))],
                    locks=sum(g['locks'] for g in items))
    return dict(withSites=total([g for g in gaps if any(g['counts'])]),
                withoutSites=total([g for g in gaps if not any(g['counts'])]))


def evidence(data):
    from tools.perf import path_trace
    with patch.object(path_trace, 'DIGEST', DIGEST):
        require(path_trace.verify(data, '1') == data['pathTrial'], 'changed search trace')
    samples = data['reload']['soak']
    require(path_phases.summarize(samples) == data['pathPhases'], 'changed phase trace')
    gaps = []
    result = summarize(samples, first_gaps=gaps)
    require(result == data['pathInventory'], 'changed inventory trace')
    first = result['firstSearch']['frame']
    others = [counts for prev, cur in zip(samples, samples[1:])
              for n, counts in enumerate(cur['inventoryRows'], prev['frame']+1) if n != first]
    return dict(firstGaps=coverage(gaps), otherFrames=len(others),
                otherActive=sum(any(x) for x in others),
                otherPeak=max(sum(x) for x in others),
                otherTotals=[sum(row[i] for row in others) for i in range(len(SITES))])


def run(image, chrome, key, build, mode):
    with patch.object(path_phases, 'DIGEST', DIGEST), patch.object(path_phases, 'prepare', prepare), \
            patch.object(path_phases, 'instrument', instrument):
        data = path_phases.run(image, chrome, key, build, mode)
    data['pathInventory'] = summarize(data['reload']['soak'])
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
    print(data['pathInventory'])
