"""Measure one bounded store guard per hot integer block on the late scan engine."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import REPORT,require
from tools.build_client import sha,snapshot
from tools.perf import reference_engine
from tools.perf.plane_engine import DRIVER
from tools.perf.stack_trial import build_trial
from tools.perf.zone_dot import HEADER,ZONE

PROFILE=REPORT/'lock-cache-cpu-733-1920x1080-ec00c32b8cf3-local.json'
DIGEST='782fd3b34dd7382cbb4c99cac58a5551b1c32a71eb6a4a41e9916ed5c9a968e8'
ENTRY='uint32_t run(uint32_t budget) {'
ROUTER='static __attribute__((always_inline)) bool calls_region('
GUARD='!(g_watch_len|g_dirty_count|recomp_frame_watch) && g_mem==arena'
CONTROL="""
bool store_enabled;
unsigned store_hits;
extern "C" void store_select(unsigned on) { store_enabled=on!=0; }
extern "C" unsigned store_count() { return store_hits; }
"""
STORE=re.compile(r'\bwr(8|16|32|64)\(([^,\n]+),')
ESP='c->r[4]'
PUSH=ESP+' -= 4; wr32(c->r[4],'
POP=ESP+' += 4;'
CALLS={'rd8','rd16','rd32','rd64','wr8','wr16','wr32','wr64','parity8','if',
       'recomp_return','recomp_jump','recomp_call','recomp_shim_call'}
# Keep 32-bit wrap for reads. Only validated writes can use the static arena.
HELPER="""
alignas(16) extern uint8_t arena[GUEST_SIZE];
static_assert(GUEST_SIZE==0x40000000u && GUEST_NULL_LIMIT==65536u);
template<class T>
static __attribute__((always_inline)) void store_word(uint32_t a,T v) {
    memcpy(arena+a,&v,sizeof(v));
}
"""


def span(raw):
    """Bound every store before changing registers. Reject unknown memory effects."""
    code=re.sub(r'/\*.*?\*/','',raw)
    calls=re.findall(r'\b(\w+)\s*\(',code)
    if set(calls)-CALLS or re.search(r'\b(?:goto|for|while|switch)\b|(?<!&)&c->|(?:\+\+|--)\s*c->',code):
        return
    writes=list(STORE.finditer(code))
    if len(writes)<3 or len(writes)!=sum(name.startswith('wr') for name in calls):
        return
    # The source is hash pinned. In particular ESP must not be loaded from
    # the guest, updated via partial register names or changed conditionally.
    delta=lo=hi=0
    prefix=code[:writes[-1].start()]+code[writes[-1].start():].split('\n',1)[0]
    if re.search(r'\bif\b|\?',prefix):
        return
    for line in prefix.splitlines():
        cleaned=line.replace(PUSH,'wr32(c->r[4],').replace(POP,'')
        if re.search(r'c->r\[4\]\s*(?:[-+*/&^|<>]*=(?!=)|\+\+|--)|c->r(?:8|16)\[',cleaned):
            return
        if PUSH in line:
            if not line.strip().startswith(PUSH) or line.count(PUSH)!=1:
                return
            delta-=4
        if POP in line:
            if 'wr' in line or line.count(POP)!=1:
                return
            delta+=4
        for match in STORE.finditer(line):
            width=int(match[1])//8
            address=match[2]
            if re.fullmatch(r'0x[0-9a-f]+u',address):
                if not 65536<=int(address[:-1],16)<=2**30-width:
                    return
                continue
            disp=re.fullmatch(r'\(c->r\[4\] \+ (0x[0-9a-f]+)u\)',address)
            if not disp and address!=ESP:
                return
            start=delta+(int(disp[1],16) if disp else 0)
            lo=min(lo,start)
            hi=max(hi,start+width)
    if hi-lo>65536:
        return
    return lo,hi,len(writes)


def specialize(raw,active):
    start=raw.index('{\n')+2
    body=raw[start:-2]
    window=span(body)
    if window is None:
        return active,0
    lo,hi,count=window
    check=GUARD
    if lo!=hi:
        check+=f' && c->r[4]>=GUEST_NULL_LIMIT+{-lo}u && c->r[4]<=GUEST_SIZE-{hi}u'
    fast=STORE.sub(lambda m:f'store_word<uint{m[1]}_t>({m[2]},',body)
    marker=active.index('{\n')+2
    return active[:marker]+f'    if ({check}) {{\n'+fast+'\n        return;\n    }\n'+active[marker:],count


def functions(text,marker):
    pattern=re.escape(marker)+r'([0-9a-f]{8})\(.*?\n\}'
    return {int(m[1],16):m[0] for m in re.finditer(pattern,text,re.S)}


def generate(driver,regions,rank,limit=64):
    raw=functions(regions,HEADER)
    active=functions(driver,HEADER)
    zone=functions(regions,ZONE)
    stack=functions(driver,ZONE.replace('zone_','stack_zone_'))
    start=driver.index(ROUTER)
    end=driver.index('\n}',start)+2
    router=driver[start:end]
    routes={int(pc,16):name for name,pc in re.findall(r'return ((?:stack_)?zone_([0-9a-f]{8}))\(',router)}
    # Include the old partial-EBP trap regression explicitly, even if cold.
    chosen=[]
    entries={}
    copies=[]
    helpers=[]
    for base in dict.fromkeys([0x87ea00,*rank]):
        if base not in routes or base==0x723e00:
            continue
        name=routes[base]
        code=(stack if name.startswith('stack') else zone)[base]
        blocks=[]
        changed={}
        for pc in sorted({int(k,16) for k in re.findall(r'\bhot_([0-9a-f]{8})\(c\)',code)}):
            require(pc&~511==base,'unexpected cross-zone helper')
            old=active[pc] if name.startswith('stack') else raw[pc]
            new,n=specialize(raw[pc],old)
            blocks.append(new)
            if n:
                changed[pc]=n
        if not changed:
            continue
        chosen.append(base)
        entries.update(changed)
        helpers.extend(blocks)
        replacement=f'store_zone_{base:08x}'
        copies.append(code.replace('bool '+name+'(','bool '+replacement+'('))
        call=f'return {name}(c,va,left,prev);'
        require(router.count(call)==1,'missing store dispatch')
        router=router.replace(call,f'if (direct) return {replacement}(c,va,left,prev); '+call)
        if len(chosen)==limit:
            break
    require(len(chosen)==limit and 0x87eacd in entries,'missing store candidates')
    decl='extern bool store_enabled;\nextern unsigned store_hits;\n'
    decl+=''.join(f'bool store_zone_{base:08x}(X86*,uint32_t,uint32_t&,uint32_t&);\n' for base in chosen)
    driver=driver[:start]+decl+router.replace(ROUTER,ROUTER+'bool direct,')+driver[end:]
    require(driver.count(ENTRY)==driver.count('calls_region(&cpu,')==
            driver.count('static uint8_t arena[GUEST_SIZE];')==1,'changed driver entry')
    driver=driver.replace('static uint8_t arena[GUEST_SIZE];','uint8_t arena[GUEST_SIZE];')
    driver=driver.replace(ENTRY,ENTRY+f'\n    const bool direct=store_enabled && {GUARD};\n    store_hits+=direct;')
    driver=driver.replace('calls_region(&cpu,','calls_region(direct,&cpu,')
    head=regions.split(HEADER,1)[0]
    extra=head+HELPER+CONTROL+'\n'.join(helpers+copies)+'\n'
    return driver,extra,entries,chosen


def rewrite(source,paired):
    require(paired and sha(PROFILE)==DIGEST,'expected original hot zone training data')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    require(m['files']['driver.cpp']==DRIVER and m['sources'][-1]=='prefix.cpp','changed reference engine')
    rows=json.loads(PROFILE.read_bytes())['zones']
    rank=[pc for pc,n,_ in sorted(rows,key=lambda r:(-r[1],r[0])) if n]
    path=source/'driver.cpp'
    driver,extra,entries,chosen=generate(path.read_text(),(source/'regions.cpp').read_text(),rank)
    path.write_text(driver)
    prefix=source/'prefix.cpp'
    prefix.write_text(prefix.read_text()+'\n'+extra)
    for item in (path,prefix):
        m['files'][item.name]=sha(item)
    m['exports'].extend(['store_select','store_count'])
    m['generator']['tools/perf/store_engine.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')
    print(json.dumps(dict(zones=len(chosen),entries=len(entries),writes=sum(entries.values()),
                          hits=[sum(row[i] for row in rows if row[0] in chosen) for i in (1,2)])))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,rewrite,late_prefix=True)))
