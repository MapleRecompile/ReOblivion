"""Recheck reviewed AOT scan results against the original instruction graph."""
import hashlib

from tools.analyze.aot_gaps import decode, guarded_switch
from tools.analyze.cfg import TABLE
from tools.analyze.evidence import inside, TEXT
from tools.analyze.pe import require


def verify(image,start,site,ins):
    require(start<site<=start+40 and inside(TEXT,start,site+7-start),'bad switch span')
    ops=decode(image,start,site+7)
    require(ops and ops[0][0]==start and ops[-1][0]==site and
            all(ins(pc)==(m,s) for pc,m,s in ops),'bad switch instruction boundaries')
    found=guarded_switch(image,ops)
    require(found and found['guard']==start and found['site']==site,'unguarded switch')
    ranges=[(found['table'],4*len(found['targets']))]
    if found['byteMap'] is not None:
        ranges.append((found['byteMap'],found['count']))
    return found,ranges


def fingerprint(image,verified):
    digest=hashlib.sha256()
    for found,ranges in verified:
        digest.update(image.data[found['guard']:found['site']+7])
        for start,size in ranges:
            digest.update(image.data[start:start+size])
    return digest.hexdigest()


def extend_switches(image,graph,seed,ins,mapping):
    sites=[(int(a,16),int(b,16)) for a,b in seed['guardsAndSites']]
    require(sites and sites==sorted(set(sites)),'duplicate or unordered switches')
    verified=[verify(image,start,site,ins) for start,site in sites]
    require(fingerprint(image,verified)==seed['sha256'],'changed switch targets or guards')
    forbidden={pc for start,site in sites for pc in range(start+1,site+1)}
    for row in mapping.values():
        if not row['targets']:
            continue
        # A conditional branch can legitimately fall through into the
        # guarded selector. No other original edge may enter its interior.
        require(not any(int(t,16) in forbidden and not
                    (t==row['endRva'] and row['exit']=='branch' and i==1)
                    for i,t in enumerate(row['targets'])),'original switch guard bypass')
    reserved=set()
    for found,ranges in verified:
        for start,size in ranges:
            if (start,size) in reserved or not inside(TEXT,start,size):
                continue
            require(not any(graph.sizes[start:start+size]) and not any(graph.leaders[start:start+size]),
                    f'overlapping switch payload {start:#x}')
            graph.sizes[start:start+size]=bytes([TABLE])*size
            reserved.add((start,size))
    for found,_ in verified:
        for target in sorted(set(found['targets'])):
            graph.add(target,'reviewed-switch',found['site'])
    graph.walk()
    require(not forbidden.intersection(graph.direct),'new switch guard bypass')
