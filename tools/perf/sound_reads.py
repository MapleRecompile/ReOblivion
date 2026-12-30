"""Run outdoor_io with a bounded Sounds.bsa readAt probe in the temporary routes.

demand.soundReads rows contain first and last Present interval (one-based),
archive offset, requested bytes, wall microseconds and concurrent Sounds page
receipts. Overlapping calls can count the same receipt. Synchronous readCachedAt
hits bypass readAt. soundReceipts records the exact frame, page index and
length delivered to the game Worker. No path, payload or guest address is retained.
"""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import outdoor_engine, outdoor_io, path_resume

# At most 1024 reads and 3072 delivered pages across all checkpoints.
LIMIT = 1024
ASSETS = '/web/play-assets.mjs'


def instrument(routes):
    def replace(name, changes):
        mime, read = routes[name]
        code = read().decode()
        for marker, replacement in changes:
            require(code.count(marker) == 1, 'unexpected sound read hook '+marker)
            code = code.replace(marker, replacement)
        routes[name] = mime, lambda: code.encode()

    # Install inside the provider. The mount already bound its readAt before
    # the turn began. No extra await or Promise is needed on this path.
    replace(ASSETS, [
        ('pageObserver?.(files[id].path,bytes);', 'pageObserver?.(files[id].path,bytes,index);'),
        ('  return {files,stats,readCachedAt,observePages,', '''  let soundProbe;
  return {files,stats,readCachedAt,observePages,setSoundProbe(fn){soundProbe=fn;},'''),
        ('async readAt(name,offset,size) {', r'''async readAt(name,offset,size) {
    const finish=soundProbe && /[\\/]oblivion - sounds\.bsa$/i.test(name)
      ? soundProbe(offset,size) : undefined;'''),
        ('    return out;\n  }};', '    finish?.();\n    return out;\n  }};')])
    replace(path_resume.SOAK, [
        ('source.observePages((name,size)=>', 'source.observePages((name,size,index)=>'),
        ('  const bytes=[0,0,0,0];', '''  const bytes=[0,0,0,0];
  let soundFrame=1,soundPages=0,totalReads=0,dropped=0,inFlight=0;
  const soundReads=[],soundReceipts=[];
  source.setSoundProbe((offset,size)=>{
    if (++totalReads>'''+str(LIMIT)+''') {dropped++;return;}
    const first=soundFrame,prior=soundPages,begin=performance.now();
    inFlight++;
    return ()=>{
      inFlight--;
      soundReads.push([first,soundFrame,offset,size,Math.round((performance.now()-begin)*1000),soundPages-prior]);
    };
  });'''),
        ('    bytes[kind]+=size;', '''    bytes[kind]+=size;
    if (!kind) {
      if (++soundPages <= '''+str(3*LIMIT)+''') soundReceipts.push([soundFrame,index,size]);
      else dropped++;
    }'''),
        ('    record(frame,ms,wait,park) {', '    record(frame,ms,wait,park) {\n      soundFrame=frame+1;'),
        ('      const result={received,rows};', '''      const result={received,rows,soundReads:soundReads.splice(0),soundReceipts:soundReceipts.splice(0),dropped,inFlight};
      dropped=0;'''),
        ('    close\n  };', '    close(){source.setSoundProbe(undefined);close();}\n  };')])


def summarize(data):
    samples = data['reload']['soak']
    require(len(samples) > 1 and samples[0]['frame'] == 0, 'missing turn intervals')
    frames = set()
    count = longest = received = 0
    exact = any('soundReceipts' in sample['demand'] for sample in samples[1:])
    spans = []
    ranges = {}
    for prev, cur in zip(samples, samples[1:]):
        d = cur['demand']
        require(cur['frame'] > prev['frame'] and d['dropped'] == 0 and
                type(d['inFlight']) is int and 0 <= d['inFlight'] <= LIMIT, 'incomplete sound read log')
        if exact:
            totals = {}
            require(isinstance(d.get('soundReceipts'), list), 'missing sound receipts')
            for row in d['soundReceipts']:
                require(len(row) == 3 and all(type(x) is int for x in row), 'invalid sound receipt')
                frame, index, size = row
                require(prev['frame'] < frame <= cur['frame'] and 0 <= index < 65536 and
                        0 < size <= 65536, 'invalid sound receipt')
                totals[frame] = totals.get(frame, 0) + size
                received += 1
            require(received <= 3*LIMIT and totals == {r[0]:r[4] for r in d['rows'] if r[4]},
                    'sound receipt mismatch')
        for row in d['soundReads']:
            require(len(row) == 6 and all(type(x) is int and x >= 0 for x in row), 'invalid sound row')
            first, last, offset, size, us, pages = row
            require(1 <= first <= last and prev['frame'] < last <= cur['frame'] and
                    size <= 3*65536-offset%65536 and offset+size <= 2**32, 'invalid sound range')
            count += 1
            spans.append((first, last))
            if exact and size:
                for index in range(offset//65536, (offset+size-1)//65536+1):
                    ranges.setdefault(index, []).append((first, last))
            frames.add(last)
            longest = max(longest, us)
    require(count <= LIMIT, 'incomplete sound read log')
    for sample in samples[1:]:
        if exact:
            for frame, index, _ in sample['demand']['soundReceipts']:
                require(any(a <= frame <= b for a,b in ranges.get(index, ())),
                        'sound receipt outside requested ranges')
        active = sum(a <= sample['frame'] < b for a, b in spans)
        require(active == sample['demand']['inFlight'], 'incomplete sound read log')
    return dict(reads=count, frames=len(frames), longestUs=longest)


def run(image, chrome, key, build, engine='cold', timer=False, packs=None):
    freeze = outdoor_engine.freeze

    def capture(routes, pinned=None):
        instrument(routes)
        return freeze(routes, pinned)

    with patch.object(outdoor_engine, 'freeze', capture):
        return outdoor_io.run(image, chrome, key, build, engine, timer, packs=packs)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ('chrome', 'build', 'output'):
        cli.add_argument('--'+name, type=Path, required=True)
    cli.add_argument('--engine', choices=outdoor_engine.ENGINES, default='cold')
    cli.add_argument('--from-wasm', required=True)
    cli.add_argument('--music-timer', action='store_true')
    cli.add_argument('--packs', type=Path, help='load both engine and packed assets through the page Worker')
    args = cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(), 'fresh output required')
    data = run(Path(os.environ['REOBLIVION_IMAGE']), args.chrome, args.from_wasm,
               args.build, args.engine, args.music_timer, args.packs)
    with args.output.open('x') as out:
        json.dump(data, out, separators=(',', ':'), allow_nan=False)
    outdoor_io.evidence(data, args.engine)
    print(summarize(data))
