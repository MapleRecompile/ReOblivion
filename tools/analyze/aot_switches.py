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


def fixed_index_edge(ins,mapping):
    # The null receiver path loads index 7 without executing CMP EAX,11.
    # The sealed two-instruction block has no other way to reach its jump.
    block=mapping['0x00002AC8']
    require(block['endRva']=='0x00002ACF' and block['exit']=='jump' and
            block['targets']==['0x00002ABA'] and
            [ins(r) for r in (0x2aa8,0x2ab5,0x2aba,0x2ac8,0x2acd)]==[
                ('je','0x402ac8'),('cmp','eax, 0xb'),('movzx','eax, byte ptr [eax + 0x402b00]'),
                ('mov','eax, 7'),('jmp','0x402aba')],'unbounded alternate switch entry')


def extend_switches(image,graph,seed,ins,mapping):
    sites=[(int(a,16),int(b,16)) for a,b in seed['guardsAndSites']]
    require(sites and sites==sorted(set(sites)),'duplicate or unordered switches')
    verified=[verify(image,start,site,ins) for start,site in sites]
    require(fingerprint(image,verified)==seed['sha256'],'changed switch targets or guards')
    forbidden={pc for start,site in sites for pc in range(start+1,site+1)}
    if (0x1b199c,0x1b19a8) in sites:
        # This recognized equality edge enters the selector with EDI=26.
        require([ins(p) for p in (0x1b198d,0x1b1990,0x1b199c,0x1b19a1)]==[
            ('cmp','edi, 0x1a'),('je','0x5b19a1'),('cmp','edi, 0x1a'),
            ('movzx','eax, byte ptr [edi + 0x5b19f4]')],'changed menu equality edge')
        forbidden.add(0x1b1990)
    constant=(0x2ab5,0x2ac1) in sites
    if constant:
        fixed_index_edge(ins,mapping)
    for key,row in mapping.items():
        if not row['targets'] or (constant and key=='0x00002AC8'):
            continue
        # A conditional branch can legitimately fall through into the
        # guarded selector. No other original edge may enter its interior.
        require(not any(int(t,16) in forbidden and not
                    (t==row['endRva'] and row['exit']=='branch' and i==1)
                    for i,t in enumerate(row['targets'])),'original switch guard bypass')
    if (0x1b199c,0x1b19a8) in sites:
        forbidden.remove(0x1b19a1)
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
    return forbidden
