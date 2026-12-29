"""Observe successful allocator lock entries by validated caller and size category."""
import argparse
from collections import Counter
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import path_lock_sources as sources
from tools.perf.scalar_batch import change

DIGEST = '3d562cbf1aa673f7ad72bb3c32f8474bf57a97ce6ce5be63988c920248c5eae2'
BASE_EXTEND, BASE_PREPARE, BASE_INSTRUMENT = sources.extend, sources.prepare, sources.instrument
LIMIT = 512
FIELDS = ('allocCached', 'allocJS', 'freeCached', 'freeJS')
PARENTS = ('invalid', 'otherWrapper', 'direct', 'temporaryList', 'typedPayload', 'listCopy',
           'appendNode', 'dropTemporaryList', 'dropTypedPayload', 'dropListCopy')


def extend(source):
    code = BASE_EXTEND(source)
    marker = 'static __attribute__((noinline)) void record_source(U target,U a,U js) {'
    require(code.count(marker) == 1, 'unexpected allocator hook')
    return code.replace(marker, Path(__file__).with_suffix('.inc').read_text()+marker+'''
    if (target==0x401a67 || target==0x401d11) record_heap(target==0x401d11,a,js);''')


def prepare(host):
    with patch.multiple(sources, extend=extend, DIGEST=DIGEST):
        raw = BASE_PREPARE(host)
    change(host, 'runtime', [('    takeSites(){', '''    takeHeap(){
      const counts=[];
      for (let i=0;i<2;i++) {
        const v=BigInt.asUintN(64,candidate.heapTotal(i));
        counts.push(Number(v&0xffffffffn),Number(v>>32n));
      }
      if(counts[0]+counts[1]+counts[2]+counts[3]>=LIMIT_VALUE) {
        const rows=[];
        for(let i=0;i<32;i++) {
          const v=BigInt.asUintN(64,candidate.heapRow(i));
          if(!v) break;
          rows.push([Number(v&65535n),Number((v>>16n)&0xffffffn),Number(v>>40n)]);
        }
        counts.push(rows);
      }
      candidate.heapReset();
      return counts;
    },
    takeSites(){'''.replace('LIMIT_VALUE', str(LIMIT)))])
    return raw


def instrument(routes):
    BASE_INSTRUMENT(routes)
    key = sources.mix.SOAK
    mime, read = routes[key]
    code = read().decode()
    for marker, after in [
        ('  const sourceRows=[];', '  const sourceRows=[],heapRows=[];\n  rt.takeHeap();'),
        ('        priorJS=currentJS;', '        priorJS=currentJS;\n        heapRows.push(rt.takeHeap());'),
        ('sourceRows:sourceRows.splice(0),', 'sourceRows:sourceRows.splice(0),heapRows:heapRows.splice(0),')]:
        require(code.count(marker) == 1, 'unexpected allocator route')
        code = code.replace(marker, after)
    routes[key] = mime, lambda: code.encode()


def decode(row, source):
    counts = row[:4]
    require(len(counts) == 4 and all(type(n) is int and 0 <= n < 2**32 for n in counts)
            and len(row) == 4+int(sum(counts) >= LIMIT), 'invalid allocator counts')
    # The inherited top-ten table drops small and excess entries. Check exact
    # matches where present, and bound any missing pair by the residual mass.
    _, omitted, small, small_js, sites = source
    ranked = {pc: [cached, js] for pc, cached, js in sites}
    missing = [0, 0]
    for i, pc in enumerate((0x401a67, 0x401d11)):
        pair = counts[2*i:2*i+2]
        if pc in ranked:
            require(pair == ranked[pc], 'allocator/source mismatch')
        else:
            for j in range(2):
                missing[j] += pair[j]
    require(max(0, missing[0]-small)+max(0, missing[1]-small_js) <= omitted,
            'missing allocator source count')
    result = dict(zip(FIELDS, counts))
    result['entries'] = sum(counts)
    if len(row) == 4:
        return result
    seen, rows, rest = set(), [], counts.copy()
    require(1 <= len(row[4]) <= 32, 'invalid allocator rows')
    for key, cached, js in row[4]:
        require(type(key) is int and 0 <= key < 32768 and key not in seen and
                all(type(n) is int and 0 <= n < 2**24 for n in (cached, js)) and cached+js > 0,
                'invalid allocator slot')
        seen.add(key)
        free, group, size = key >> 14, (key >> 10) & 15, key & 1023
        require(group in ((0,1,2,7,8,9) if free else (0,1,2,3,4,5,6)) and
                ((size == 0 and (not group or free)) or (group and 8 <= size <= 513-free)),
                'invalid allocator category')
        rest[2*free] -= cached
        rest[2*free+1] -= js
        rows.append(dict(operation='free' if free else 'allocate', source=PARENTS[group],
                         size=('above512' if size == 513 else size or None), cached=cached, js=js))
    require(min(rest) >= 0 and (not sum(rest) or len(rows) == 32 or
            any(max(r['cached'], r['js']) == 2**24-1 for r in rows)), 'invalid allocator remainder')
    result.update(omitted=dict(zip(FIELDS, rest)),
                  ranked=sorted(rows, key=lambda r: -(r['cached']+r['js'])))
    return result


def summarize(samples, peaks):
    require(not samples[0]['heapRows'], 'unexpected allocator preroll')
    total, selected, high, elapsed = Counter(), {}, 0, 0
    for prev, cur in zip(samples, samples[1:]):
        require(len(cur['heapRows']) == len(cur['sourceRows']) == len(cur['frameRows']) ==
                cur['frame']-prev['frame'] > 0, 'missing allocator rows')
        for i, row in enumerate(cur['heapRows']):
            frame = prev['frame']+i+1
            us, _, wait, park = cur['frameRows'][i]
            elapsed += us
            values = decode(row, cur['sourceRows'][i])
            total.update(dict(zip(FIELDS, row[:4])))
            high += int('ranked' in values)
            rec = dict(frame=frame, endMs=elapsed/1000, ms=us/1000, waitMs=wait/1000,
                       yieldMs=park/1000, **values)
            for name, peak in peaks.items():
                if peak['frame'] == frame:
                    selected[name] = rec
            if 'mostAllocator' not in selected or values['entries'] > selected['mostAllocator']['entries']:
                selected['mostAllocator'] = rec
    require(peaks.keys() <= selected.keys(), 'missing allocator peak')
    return dict(fields=list(FIELDS), threshold=LIMIT, detailedFrames=high, totals=dict(total), peaks=selected)


def run(*args, **kwargs):
    with patch.multiple(sources, prepare=prepare, instrument=instrument, DIGEST=DIGEST):
        data = sources.run(*args, **kwargs)
    data['allocator'] = summarize(data['reload']['soak'], data['lockSources']['peaks'])
    return data


def evidence(data):
    with patch.object(sources, 'DIGEST', DIGEST):
        report = sources.evidence(data)
    result = summarize(data['reload']['soak'], report['lockSources']['peaks'])
    require(data['allocator'] == result, 'changed allocator evidence')
    return result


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
    print(json.dumps(result))
