"""Supply the exact 32 tail transfers after bounding both translated blocks."""
import hashlib
import json

from tools.analyze.pe import ROOT, require
from tools.perf.arena_entries import select as inventory
from tools.perf.walk_cpu import graph
from tools.perf.zone_tail import REPORT_PATH, select

# Each has exactly one REP MOVSD preceded by MOV ECX,9 in the same block.
FIXED={
    0x532438:'d50981b20eb057ce0bc53ddaeabce14eee59faaf8f371895bdc999fb2aab9a45',
    0x716f30:'d8c89e4677ecd826bf7b4f2a85a771746a5baeaf22f852ac994985ded8e8b6d1',
    0x717040:'24c6656e9e47499bc8e88a0fc3ad9e1a1c24751f5bb05bbdc06a202c44af359b',
}


def probes():
    source=ROOT/'generated/post'
    active=inventory()
    rows=graph(source,set(active['added']+active['excluded']))
    sample=json.loads(REPORT_PATH.read_bytes())
    edges=[[pc,t] for pc,t,_,_ in select(rows,sample['ordinary']['counts'])]
    both={pc for edge in edges for pc in edge}
    require(len(edges)==32 and both.intersection(active['excluded'])==FIXED.keys(),'unexpected REP inventory')
    for pc,digest in FIXED.items():
        row=rows[pc]
        lines=(source/row['unit']).read_text().splitlines()
        first=row['line']-1
        body='\n'.join(lines[first:lines.index('}',first+1)+1])
        require(hashlib.sha256(body.encode()).hexdigest()==digest,'unverified REP count')
    return edges


if __name__=='__main__':
    print(json.dumps(probes()))
