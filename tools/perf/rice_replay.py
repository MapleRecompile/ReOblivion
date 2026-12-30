"""Hold the exact sequence of cold sound requests fixed across pack formats."""
import argparse
from collections import defaultdict
import json
from pathlib import Path

from tools.analyze.pe import REPORT, require
from tools.pack import assets
from tools.perf import sound_capacity, sound_stages
from tools.perf.sound_demand import SOUNDS


def compare(data, root):
    compact, rice = [json.loads((REPORT/('packs-sound-'+kind+'.json')).read_bytes())
                     for kind in ('compact','rice')]
    require(assets.zstd.zstd_version==rice['zstd']==compact['zstd'], 'different Zstd versions')
    releases = [{k:r[k] for k in ('catalog','catalogBytes')} for r in (compact,rice)]
    game = data['reload']
    require(game['assets']['release'] in releases, 'unknown observed release')
    observed = releases.index(game['assets']['release'])
    reader = assets.Reader(root,rice['catalog'])
    archive = reader.files[SOUNDS.casefold()]
    summary = sound_stages.analyze(data)
    require(summary['network']==summary['pages'], 'expected only network pages')
    frames = defaultdict(list)
    sizes = {}
    for window in game['soak'][1:]:
        d = window['demand']
        for receipt,row in zip(d['soundReceipts'],d['soundTiming']):
            frame,page,length = receipt
            if page not in sizes:
                raw = reader.page(archive,page)
                record = assets.RECORD.unpack_from(reader.index,(page%assets.PAGES)*assets.RECORD.size)
                old, wire = assets.encode_sound(raw,compact=True)
                require(record[4]<=len(wire) and
                        (record[-1]==4 if record[4]<len(wire) else record[-1]==old),
                        'unexpected Rice coding')
                sizes[page] = (len(wire),record[4],len(raw))
            require(sizes[page][observed]==row[2] and sizes[page][2]==length,
                    'different observed request size')
            frames[frame].append(page)
    result = dict(pages=summary['pages'], unique=len(sizes), frames=len(frames),
                  improved=sum(b<a for a,b,_ in sizes.values()))
    quantum = sound_capacity.resolution(game['soak'])
    for i,label in enumerate(('compact','rice')):
        bursts = {f:sound_capacity.capacity([sizes[p][i] for p in pages],quantum)
                  for f,pages in frames.items()}
        result[label] = dict(bytes=sum(r['bytes'] for r in bursts.values()),
                             charged=sum(r['charged'] for r in bursts.values()),
                             earlyBytes=sum(r['earlyBytes'] for r in bursts.values()),
                             over=[f for f,r in bursts.items() if r['earlyPages']])
    result['fit'] = {f:sound_capacity.capacity([sizes[p][1] for p in frames[f]],quantum)
                     for f in result['compact']['over'] if f not in result['rice']['over']}
    require(result[('compact','rice')[observed]]['bytes']==summary['bytes'], 'missing bytes')
    return result


if __name__=='__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('report',type=Path)
    cli.add_argument('--packs',type=Path,required=True,help='verified Rice directory')
    args = cli.parse_args()
    print(json.dumps(compare(json.loads(args.report.read_bytes()),args.packs),indent=2))
