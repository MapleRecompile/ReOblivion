"""List bounded two-block probes from the measured store router."""
from collections import defaultdict
import json

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.play_dispatch import selection
from tools.perf.walk_cpu import graph
from tools.perf.zone_hop import select


def probes():
    source=ROOT/'generated/post'
    manifest=json.loads((source/'manifest.json').read_bytes())
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    pcs=selection(tuple(int(k,16) for k in manifest['sceneRegions']),sha(source/'source-map.json'),reports)
    rows=graph(source,set(pcs))
    stores=json.loads((REPORT/'walk-zone-pair-store.json').read_bytes())
    excluded={0x716e00,0x749c00}|{int(pc,16)&~511 for pc in stores['sites']}
    names={pc&~511:'special' if pc&~511 in excluded else 'zone_normal' for pc in pcs}
    edges=select(rows,names)
    require(len(edges)==1746 and sum(map(len,edges.values()))==1806,'unexpected hop topology')
    # Do not run variable-length string operations with synthetic counts,
    # even on the untaken path of a conditional branch.
    def successors(pc):
        row=rows[pc]
        targets=row['targets'][:1] if row['exit']=='call' else row['targets']
        return [int(k,16)+0x400000 for k in targets]

    # Untaken branches can also lead outside the 1,439 zones.
    blocks=graph(source,set(edges)|{t for pc in edges for t in successors(pc)})
    units=defaultdict(list)
    for pc,row in blocks.items():
        units[row['unit']].append(pc)
    repeat=set()
    for name,entries in units.items():
        lines=(source/name).read_text().splitlines()
        for pc in entries:
            start=blocks[pc]['line']-1
            require(blocks[pc]['entry']+'(' in lines[start],'stale block location')
            for i in range(start,len(lines)):
                if lines[i]=='}':
                    break
                if 'rep_' in lines[i].lower() or '.REP' in lines[i]:
                    repeat.add(pc)
                    break
    return [[pc,targets] for pc,targets in edges.items()
            if pc not in repeat and not repeat.intersection(successors(pc))]


if __name__=='__main__':
    print(json.dumps(probes()))
