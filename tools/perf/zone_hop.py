"""Build a private paired dispatcher with one bounded direct cross-zone hop."""
import argparse
import json
from pathlib import Path
import re
from tempfile import TemporaryDirectory

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import build, sha, snapshot
from tools.perf.play_dispatch import prepare
from tools.perf.walk_cpu import graph
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_dot_single import measured, specialize_visits, verify_visits
from tools.perf.zone_pair_store_single import combine

CALL=re.compile(r'return ((?:pair_|prefix_)?zone_([0-9a-f]{8}))\(c,va,left,prev\);')


def select(rows,names):
    edges={}
    for pc,row in sorted(rows.items()):
        base=pc&~511
        if base==0x41cc00 or not names[base].startswith('zone_'):
            continue
        if row['exit'] not in ('call','jump','branch','fallthrough'):
            continue
        targets=row['targets']
        if row['exit']=='call':
            targets=targets[:1]  # The second address is the continuation.
        for t in sorted({int(addr,16)+0x400000 for addr in targets}):
            if t in rows and base!=t&~511 and t&~511!=0x41cc00:
                require(0x401000<=t<0x975000,'target outside the hot dispatch range')
                edges.setdefault(pc,[]).append(t)
    return edges


def specialize(code,names,edges):
    header,body=code.split(HEADER,1)
    hot,*zones=body.split(ZONE)
    selected={pc&~511 for pc in edges}
    destinations={names[t&~511] for targets in edges.values() for t in targets}
    output=[header,'''static_assert(image_base<=0x401000u && image_base+image_size>=0x975000u);
static_assert(stub_base>=0x975000u && return_sentinel<0x401000u);
''']
    output.extend(f'bool {name}(X86*,uint32_t,uint32_t&,uint32_t&);\n' for name in sorted(destinations))
    output.extend(HEADER+h for h in hot.split(HEADER) if int(h[:8],16)&~511 in selected)
    seen=set()
    for zone in zones:
        if int(zone[:8],16) not in selected:
            continue
        output.append(ZONE.replace('zone_','hop_zone_'))
        head,*cases=zone.split('    case ')
        output.append(head)
        for case in cases:
            pc=int(case.split('u:',1)[0],16)
            if pc in edges:
                before,sep,after=case.partition('        return true;\n')
                require(sep and f'        prev={pc:#x}u;\n' in before,'unexpected zone exit')
                seen.add(pc)
                # The original run sets previous before calling the next zone.
                # Use the B destination even when it is itself a trial source.
                # A failed lookup is side-effect free; refund and retry via run.
                for t in edges[pc]:
                    before+=f'''        if (left && !reob_fault && c->eip=={t:#x}u) {{
            --left;
            prev={t:#x}u;
            if ({names[t&~511]}(c,{t:#x}u,left,prev)) return true;
            ++left;
            prev={pc:#x}u;
        }}
'''
                case=before+sep+after
            output.append('    case '+case)
    require(seen==edges.keys() and seen,'missing source cases')
    return ''.join(output)


def paired(driver,regions,rows):
    start=driver.index('static __attribute__((always_inline)) bool trial_region(')
    end=driver.index('extern "C" {',start)
    router=driver[start:end]
    names={int(bucket,16):name for name,bucket in CALL.findall(router)}
    require(names.keys()=={pc&~511 for pc in rows} and
            len(names)==router.count('case ') and 'run_prefix' not in driver and
            'uint32_t dynamic_base() { return 0xce0000u; }' in driver,'unexpected store router')
    edges=select(rows,names)
    selected={pc&~511 for pc in edges}
    extra=specialize(regions,names,edges)
    declarations=''.join(f'bool hop_{names[b]}(X86*,uint32_t,uint32_t&,uint32_t&);\n'
                         for b in sorted(selected))
    trial=CALL.sub(lambda m:m[0].replace('return ','return hop_') if int(m[2],16) in selected
                   else m[0],router).replace('trial_region(','hop_region(')
    idx=driver.index('uint32_t run(uint32_t budget) {',end)
    stop=driver.index('\n}\n}',idx)+3
    run=driver[idx:stop]
    require(run.count('trial_region(&cpu,target,budget,previous)')==1,'unexpected kernel')
    alternate=run.replace('uint32_t run(','uint32_t run_prefix(').replace('trial_region(','hop_region(')
    return driver[:end]+declarations+trial+driver[end:stop]+alternate+driver[stop:],extra


def rewrite(source):
    m=snapshot(source)
    require(m['files']['regions.cpp']=='e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774',
            'expected measured 1439-zone code')
    rows=graph(source,{int(k,16) for k in m['sceneRegions']})
    driver=source/'driver.cpp'
    code,extra=paired(driver.read_text(),(source/'regions.cpp').read_text(),rows)
    driver.write_text(code)
    (source/'prefix.cpp').write_text(extra)
    m['exports'].append('run_prefix')
    m['sources'].append('prefix.cpp')
    for name in ('driver.cpp','prefix.cpp'):
        m['files'][name]=sha(source/name)
    for tool in ('zone_hop.py','walk_cpu.py'):
        m['generator']['tools/perf/'+tool]=sha(Path(__file__).with_name(tool))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def generate(output,base):
    cache=ROOT/'build/obj-cache'
    require(not output.exists() and not output.is_symlink() and
            all(not output.resolve().is_relative_to(p.resolve())
                for p in (ROOT/'generated',ROOT/'build/post',cache,base)),'provide a fresh trial directory')
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    original=measured(base,pins['pair-store-single'])
    reference=json.loads((REPORT/'walk-zone-dot.json').read_bytes())
    output.parent.mkdir(parents=True,exist_ok=True)
    with TemporaryDirectory(dir=output.parent,prefix='.hop-') as tmp:
        source,target=Path(tmp)/'source',Path(tmp)/'trial'
        prepare(ROOT/'generated/post',source,'visits')
        specialize_visits(source,reference)
        combine(source)
        rewrite(source)
        trial=build(source,target,1,cache)
        others=[o for o in trial['objects'] if o['source']!='prefix.cpp']
        require(len(others)+1==len(trial['objects']),'missing paired object')
        verify_visits(original,{**trial,'objects':others})
        target.rename(output)
        return trial['wasm']['sha256']


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--base',type=Path,default=ROOT/'build/fps-pair-store-single/candidate')
    args=cli.parse_args()
    print(generate(args.output,args.base))
