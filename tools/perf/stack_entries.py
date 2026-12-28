"""Select stack group test PCs from the real one-block translations."""
from collections import Counter, defaultdict
import json

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import sha
from tools.perf.play_dispatch import selection
from tools.perf.walk_cpu import graph
from tools.perf.zone_stack import groups


def select():
    source=ROOT/'generated/post'
    manifest=json.loads((source/'manifest.json').read_bytes())
    reports=[json.loads((REPORT/f'walk-{name}.json').read_bytes()) for name in ('steady','wide','visits')]
    pcs=selection(tuple(int(k,16) for k in manifest['sceneRegions']),sha(source/'source-map.json'),reports)
    stores=json.loads((REPORT/'walk-zone-pair-store.json').read_bytes())
    # Intentionally keep 0x723e00 in the regression inventory, even
    # though the stack generator routes that entire zone to its original.
    excluded={0x41cc00,0x716e00,0x749c00}|{int(pc,16)&~511 for pc in stores['sites']}
    units=defaultdict(list)
    for pc,row in graph(source,set(pcs)).items():
        if pc&~511 not in excluded:
            units[row['unit']].append((pc,row))
    counts=Counter()
    safe=[]
    total=0
    for name,rows in units.items():
        path=source/name
        require(sha(path)==manifest['files'][name],'stale source shard')
        lines=path.read_text().splitlines()
        for pc,row in rows:
            start=row['line']-1
            require(row['entry']+'(' in lines[start],'wrong stack entry')
            original='\n'.join(lines[start:lines.index('}',start+1)+1])+'\n'
            changed=groups(groups(original,True,counts),False,counts)
            if changed!=original:
                total+=1
                if 'rep_' not in original.lower() and '.REP' not in original:
                    safe.append(pc)
    require(total==1643 and counts['push']+counts['pop']==1903 and counts['words']==4945,
            'unexpected stack group inventory')
    return sorted(safe)


if __name__=='__main__':
    print(json.dumps(select()))
