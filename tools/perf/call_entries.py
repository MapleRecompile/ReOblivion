"""Export bounded call paths for the independent cross-zone differential."""
import argparse
import hashlib
import json

from tools.analyze.pe import ROOT, require
from tools.perf.arena_entries import select as inventory
from tools.perf.call_coverage import compact_edges
from tools.perf.tail_entries import FIXED
from tools.perf.zone_calls import select, SAMPLE, DIGEST, graph, sha

# Extra continuations and caller each set ECX to 13, 9 and 13 before REP MOVSD.
BOUNDED={**FIXED,
    0x532455:'72bc650760f40cb19e2b306f821ccb03c61dd2580587504f54a309843bb8545f',
    0x7305d3:'561a4cbd028ff3457a730c6e291beeae5f2ec640c8075e92ae0e18d52374fba4',
    0x6cdfb0:'d985c5267e0035f389f025e490b67d465e9e7c0ad70b29e354129700f290f9ee',
}


def paths(compact=False):
    inv=inventory()
    source=ROOT/'generated/post'
    rows=graph(source,set(inv['added']+inv['excluded']))
    require(sha(SAMPLE)==DIGEST,'changed call samples')
    report=json.loads(SAMPLE.read_bytes())
    edges=compact_edges(rows,report) if compact else select(rows,report['ordinary']['counts'])
    checked=set()
    result=[]
    for p,t,k,exits,_,_ in edges:
        todo=[t]
        seen=set()
        nested=[]
        while todo:
            pc=todo.pop()
            if pc in seen:
                continue
            seen.add(pc)
            if rows[pc]['exit'].endswith('call'):
                nested.append(pc)
            elif rows[pc]['exit'] in ('branch','jump','fallthrough'):
                for x in rows[pc]['targets']:
                    addr=int(x,16)+0x400000
                    if addr in rows and addr>>9==t>>9:
                        todo.append(addr)
        require(len(seen)<=(9 if compact else 8) and (compact or not nested) and
                set(exits)=={x for x in seen if rows[x]['exit']=='return'},'unexpected callee')
        checked.update(seen|{p,k})
        result.append([p,t,k,exits,sorted(seen)]+([sorted(nested)] if compact else []))
    require(len(result)==(70 if compact else 32),'changed paths')
    rep=checked.intersection(inv['excluded'])
    require(rep==BOUNDED.keys(),f'unknown REP {sorted(map(hex,rep))}')
    for pc,digest in BOUNDED.items():
        r=rows[pc]
        lines=(source/r['unit']).read_text().splitlines()
        i=r['line']-1
        body='\n'.join(lines[i:lines.index('}',i+1)+1])
        require(hashlib.sha256(body.encode()).hexdigest()==digest,'changed REP')
    return result


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--compact',action='store_true')
    print(json.dumps(paths(cli.parse_args().compact)))
