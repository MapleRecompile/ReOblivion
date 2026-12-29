"""Specialize active zone calls to the current CPU and a by-value block budget."""
import argparse
import json
from pathlib import Path
import re

from tools.analyze.pe import require
from tools.build_client import sha,snapshot
from tools.perf import reference_engine,route_engine
from tools.perf.stack_trial import build_trial
from tools.perf.zone_priority import ARGS,CALL,EXCLUDE,ROUTE
from tools.perf.zone_tail import DEF,HEADER,ROUTER,definitions

# run() has already consumed one block. No successful zone can return
# UINT32_MAX, even if the caller requested the maximum unsigned budget.
MISS='~uint32_t(0)'
# The first paired build exposed different EAX/ECX at OOB traps in these
# three zones. Keep every entry in each on its original compiled path.
KEEP=EXCLUDE|{0x7c6400,0x87c800,0x57f200}


def specialize(name,body):
    label='local_'+name
    require(body.startswith(DEF+name+'(') and body.endswith('\n}\n')
            and body.count('return false;')==1 and 'default: return false;' in body,
            'unexpected zone miss '+name)
    # Preserve the source operations, including nested zone calls. Recheck
    # the compiled trap state as LLVM can reschedule individual writes.
    local=body.replace(DEF+name+'(',ROUTER+label+'(',1)
    return local+f'''__attribute__((noinline)) uint32_t ctx_{name}(uint32_t va,uint32_t left) {{
    return {label}(&cpu,va,left,previous) ? left : {MISS};
}}
'''


def transform(driver,regions,pcs):
    start=driver.index(ROUTER+'calls_region(')
    end=driver.index('extern "C" {',start)
    run=driver.index(route_engine.KERNEL,end)
    last=driver.index('\n}\n}',run)
    router=driver[start:end]
    original=driver[run+len(route_engine.KERNEL):last]
    sig='calls_region('+ARGS+')'
    require(router.count(sig)==original.count(CALL)==1 and 'ctx_zone_' not in driver
            and original.count('while (budget--)')==1 and driver.count('static X86 cpu;')==1
            and driver.count('static uint32_t previous;')==1,'unexpected context route')
    routes=ROUTE.findall(router)
    names={int(base,16):name for name,base in routes}
    require(len(names)==len(routes)==1439 and names.keys()=={pc&~511 for pc in pcs}
            and len(KEEP)==6 and KEEP<=names.keys(),'missing or duplicate active zone')
    known=definitions(driver,HEADER)
    ordinary=definitions(regions,HEADER)
    helpers=[]
    decl=[]
    copies=[]
    for zone,name in names.items():
        if zone in KEEP:
            continue
        code=regions if name.startswith('zone_') else driver
        pos=code.index(DEF+name+'(')
        body=code[pos:code.index('\n}\n',pos)+3]
        for key in re.findall(r'\bhot_([0-9a-f]{8})\(c\);',body):
            pc=int(key,16)
            if name.startswith('zone_'):
                require(pc in ordinary and (pc not in known or known[pc]==ordinary[pc]),
                        'conflicting ordinary helper')
                if pc not in known:
                    known[pc]=ordinary[pc]
                    helpers.append(known[pc])
            require(pc in known,'missing hot helper')
        copies.append(specialize(name,body))
        decl.append(f'uint32_t ctx_{name}(uint32_t,uint32_t);\n')
    def call(m):
        if int(m[2],16) in KEEP:
            return m[0]
        return f'if (!context) {m[0]} remaining=ctx_{m[1]}(va,left); break;'
    router=ROUTE.sub(call,router).replace(sig,sig[:-1]+',bool context)')
    switch='    switch(ids[i]) {'
    finish='    default: return false;\n    }\n}'
    require(router.count(switch)==router.count(finish)==1,'unexpected zone switch')
    router=router.replace(switch,'    uint32_t remaining;\n'+switch).replace(finish,
        finish[:-1]+f'    if (remaining=={MISS}) return false;\n    left=remaining;\n    return true;\n}}')
    loops=('extern unsigned route_enabled,route_runs[2];\n'+route_engine.KERNEL+
           '\n    const bool selected = route_enabled!=0;\n    ++route_runs[selected];\n'
           '    if (!selected) {'+original.replace(CALL,CALL[:-1]+',false)')+'\n    }'+
           original.replace(CALL,CALL[:-1]+',true)'))
    return (driver[:start]+''.join(decl)+router+driver[end:run]+loops+driver[last:]+'\n'+
            ''.join(helpers)+''.join(copies))


def rewrite(source,paired):
    require(paired,'expected late scan engine')
    reference_engine.rewrite(source,True)
    m=snapshot(source)
    require(m['files']['driver.cpp']==route_engine.DRIVER and m['sources'][-1]=='prefix.cpp'
            and len(m['sceneRegions'])==9042,'unexpected reference engine')
    path=source/'driver.cpp'
    path.write_text(transform(path.read_text(),(source/'regions.cpp').read_text(),
                              {int(v,16) for v in m['sceneRegions']}))
    m['files'][path.name]=sha(path)
    path=source/'prefix.cpp'
    path.write_text(path.read_text()+route_engine.CONTROL)
    m['files'][path.name]=sha(path)
    m['exports'].extend(['route_select','route_count'])
    m['generator']['tools/perf/'+Path(__file__).name]=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    print(json.dumps(build_trial(args.output,True,rewrite,late_prefix=True)))
