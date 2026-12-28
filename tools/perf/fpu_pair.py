"""Guard four stack-single x87 entries, using the untouched zone on every miss."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import REPORT,require
from tools.build_client import snapshot,sha
from tools.perf.fpu_constant import PINS,modes,specialization
from tools.perf.stack_trial import build_trial
from tools.perf.zone_arena import ARENA,START,collect
from tools.perf.zone_dot import HEADER
from tools.perf.zone_tail import DEF,ROUTE,definitions

PROFILE=REPORT/'fpu-entries-1920x1080-d8300c31d256-local.json'
PREFIX='''
alignas(16) extern uint8_t arena[GUEST_SIZE];
static inline bool span(unsigned a,unsigned n) {
    return a>=GUEST_NULL_LIMIT && a<=GUEST_SIZE-n;
}
'''


def guarded_case(zone,name,pc,pcs):
    marker=f'    case {pc:#x}u:\n    L_{pc:08x}:\n        hot_{pc:08x}(c);\n'
    require(zone.count(marker)==1,'missing selected case')
    tail=zone.split(marker)[1].split('        return true;\n',1)[0]
    def resume(m):
        addr=int(m[1],16)
        require(int(m[2],16)==addr and addr in pcs and addr>>9==pc>>9,'unexpected local edge')
        return f'return {name}(c,{addr:#x}u,left,prev);'
    tail=re.sub(r'if \(c->eip == (0x[0-9a-f]+)u\) \{ --left; goto L_([0-9a-f]{8});',
                lambda m:f'if (c->eip == {m[1]}u) {{ --left; '+resume(m),tail)
    require('goto' not in tail and tail.startswith(f'        prev={pc:#x}u;'),'changed exit')
    return f'''    if (va=={pc:#x}u && guarded_{pc:08x}(c)) {{
        fast_{pc:08x}(c);
{tail}        return true;
    }}
'''


def generate(driver,regions,pcs,states):
    require(driver.count(ARENA)==1 and 'run_prefix' not in driver,'unexpected driver')
    driver=driver.replace(ARENA,ARENA.replace('static ',''))
    start=driver.index(START)
    end=driver.index('extern "C" {',start)
    begin=driver.index('uint32_t run(uint32_t budget) {',end)
    stop=driver.index('\n}\n}',begin)+3
    router=driver[start:end]
    active=collect(regions,driver[stop+1:].lstrip(),router,pcs)
    hot=definitions(active,HEADER)
    zones=definitions(active,DEF+'arena_zone_')
    names={int(b,16):name for name,b in ROUTE.findall(router)}
    extra=[regions.split(HEADER,1)[0],PREFIX]
    trial=router.replace('stack_region(','fpu_region(')
    decl=[]
    for b in sorted({p&~511 for p in states}):
        name=names[b]
        target=f'fpu_zone_{b:08x}'
        trial=trial.replace('return '+name+'(','return '+target+'(')
        sig='(X86*,uint32_t,uint32_t&,uint32_t&);\n'
        decl.append('bool '+target+sig)
        extra.append('bool '+name+sig)
        cases=[]
        for pc in sorted(states):
            if pc&~511!=b:
                continue
            body=hot[pc].replace(HEADER,'__attribute__((noinline)) void fn_',1)
            extra.append(specialization(pc,body,*states[pc]))
            cases.append(guarded_case(zones[b],name,pc,pcs))
        extra.append(DEF+target+'(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {\n'+
                     ''.join(cases)+'    return '+name+'(c,va,left,prev);\n}\n')
    kernel=driver[begin:stop]
    require(kernel.count('stack_region(')==1 and trial.count('return fpu_zone_')==len(decl),'bad trial')
    alt=kernel.replace('stack_region(','fpu_region(').replace('uint32_t run(uint32_t budget) {',
        'uint32_t run_prefix(uint32_t budget) {\n    if (g_watch_len|g_dirty_count|recomp_frame_watch) return run(budget);')
    return driver[:end]+''.join(decl)+trial+driver[end:stop]+alt+driver[stop:],''.join(extra)


def rewrite(source,paired):
    m=snapshot(source)
    require(paired and sha(PROFILE)=='7761ed28819d2e91963643829b481d80453d0ec8df53f7cd09818d82cca27bba',
            'expected measured profile')
    states=modes(json.loads(PROFILE.read_bytes()))
    pcs=tuple(int(k,16) for k in m['sceneRegions'])
    driver,prefix=generate((source/'driver.cpp').read_text(),(source/'regions.cpp').read_text(),pcs,states)
    m['sources'].append('prefix.cpp')
    m['exports'].append('run_prefix')
    for name,code in [('driver.cpp',driver),('prefix.cpp',prefix)]:
        (source/name).write_text(code)
        m['files'][name]=sha(source/name)
    for tool in ('fpu_pair.py','fpu_constant.py'):
        m['generator']['tools/perf/'+tool]=sha(Path(__file__).with_name(tool))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',required=True,type=Path)
    print(json.dumps(build_trial(cli.parse_args().output,True,rewrite)))
