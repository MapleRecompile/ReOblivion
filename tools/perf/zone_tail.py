"""Private top-32 direct tail-call trial against the measured stack dispatcher."""
import argparse
import json
import mmap
from pathlib import Path
import re
import subprocess

from tools.analyze.pe import REPORT, ROOT, require
from tools.build_client import region_router, sha, snapshot
from tools.perf.spike_subset import uleb
from tools.perf.stack_trial import build_trial
from tools.perf.walk_cpu import graph
from tools.perf.zone_dot import HEADER

REPORT_PATH=REPORT/'ordinary-blocks-d8300c31d256-512.json'
ROUTER='static __attribute__((always_inline)) bool '
ROUTE=re.compile(r'return ((?:(?:stack|pair|prefix)_)?zone_([0-9a-f]{8}))\(')
DEF='__attribute__((noinline)) bool '
TAIL='__attribute__((noinline,target("tail-call"))) bool '
CHECK='''#if !__has_cpp_attribute(clang::musttail)
#error Expected -mtail-call
#endif
static_assert(image_base<=0x401000u && image_base+image_size>=0x975000u);
static_assert(stub_base>=0x975000u && return_sentinel<0x401000u);
'''


def select(rows,counts,n=32):
    candidates=[]
    for pc,a,b in counts:
        row=rows.get(pc)
        if not row or not a or row['exit'] not in ('call','jump','fallthrough'):
            continue
        require(len(row['targets'])==(2 if row['exit']=='call' else 1),'unexpected successor count')
        target=int(row['targets'][0],16)+0x400000
        if target in rows and target>>9!=pc>>9:
            candidates.append((pc,target,a,b))
    return sorted(candidates,key=lambda edge:(-edge[2],edge[0]))[:n]


def inject(body,pc,target,name):
    marker=f'        hot_{pc:08x}(c);\n        prev={pc:#x}u;\n'
    require(body.count(marker)==1 and 0x401000<=target<0x975000 and pc>>9!=target>>9,
            'invalid direct tail source or target')
    return body.replace(marker,marker+f'''        if (left && !reob_fault && c->eip=={target:#x}u) {{
            --left;
            prev={target:#x}u;
            [[clang::musttail]] return {name}(c,{target:#x}u,left,prev);
        }}
''')


def definitions(code,marker):
    result={}
    for part in code.split(marker)[1:]:
        pc=int(part[:8],16)
        require(pc not in result,'duplicate zone or helper')
        result[pc]=marker+part[:part.index('\n}\n')+3]
    return result


def route(driver,regions,pcs,edges,paired):
    start=driver.index(ROUTER+'stack_region(')
    end=driver.index('extern "C" {',start)
    router=driver[start:end]
    canonical=region_router(pcs,indexed=True,front=True,wide=True)
    require(ROUTE.sub(lambda m:'return zone_'+m[2]+'(',router)==canonical[canonical.index(ROUTER):].replace(
            'bool region(','bool stack_region(') and 'run_prefix' not in driver and
            'uint32_t dynamic_base() { return 0xce0000u; }' in driver,'unexpected stack router')
    names={int(base,16):name for name,base in ROUTE.findall(router)}
    sources={pc&~511 for pc,t in edges.items()}
    targets={t&~511 for t in edges.values()}
    require((edges.keys()|set(edges.values()))<=set(pcs) and
            all(names[b].startswith(('stack_','prefix_')) for b in sources),'wrong active sources')
    # Resolve each case against its *active* translation, not just the source map.
    bodies={}
    for b in sorted(sources|targets):
        name=names[b]
        code=regions if name.startswith('zone_') else driver
        marker=DEF+name+'('
        index=code.index(marker)
        bodies[b]=code[index:code.index('\n}\n',index)+3]
    for pc in edges.keys()|set(edges.values()):
        require(bodies[pc&~511].count(f'    case {pc:#x}u:\n    L_{pc:08x}:\n')==1,
                'missing target case')
    for b in sources:
        old=DEF+names[b]+'('
        names[b]=f'tail_zone_{b:08x}'
        bodies[b]=bodies[b].replace(old,TAIL+names[b]+'(',1)
    for pc,t in edges.items():
        b=pc&~511
        bodies[b]=inject(bodies[b],pc,t,names[t&~511])
    def declarations(keys):
        return ''.join(f'bool {names[b]}(X86*,uint32_t,uint32_t&,uint32_t&);\n' for b in sorted(keys))
    active=ROUTE.sub(lambda m:'return '+names[int(m[2],16)]+'(',router).replace('stack_region(','tail_region(')
    idx=driver.index('uint32_t run(uint32_t budget) {',end)
    stop=driver.index('\n}\n}',idx)+3
    original=driver[idx:stop]
    require(original.count('stack_region(&cpu,target,budget,previous)')==1,'unexpected stack kernel')
    trial=original.replace('stack_region(','tail_region(')
    extra=CHECK+''.join(bodies[b] for b in sorted(sources))
    if paired:
        active=router+active
        trial=original+trial.replace('uint32_t run(','uint32_t run_prefix(')
        header=regions.split(HEADER,1)[0]
        helpers=driver[driver.index(header):driver.index(HEADER)]
        hot=definitions(driver,HEADER)
        require('double dot_product(' in helpers,'missing dot helper')
        extra=helpers+declarations(sources|targets)+''.join(
            hot[pc] for pc in pcs if pc&~511 in sources)+extra
    code=driver[:start]+declarations(sources)+active+driver[end:idx]+trial+driver[stop:]
    return (code,extra) if paired else (code+'\n'+extra,None)


def rewrite(source,paired):
    m=snapshot(source)
    require(sha(REPORT_PATH)=='080b378601002cee0d5862837557e1f7d07649b8ecaee2bd5e390ae6245016a5',
            'unexpected ordinary sample')
    sample=json.loads(REPORT_PATH.read_bytes())
    require(sample['sourceMap']==m['files']['source-map.json'],'source map mismatch')
    pcs=tuple(int(pc,16) for pc in m['sceneRegions'])
    selected=select(graph(source,set(pcs)),sample['ordinary']['counts'])
    edges={pc:t for pc,t,a,b in selected}
    require(len(edges)==32 and sum(b for pc,t,a,b in selected)==39045,'unexpected top edges')
    driver=source/'driver.cpp'
    code,extra=route(driver.read_text(),(source/'regions.cpp').read_text(),pcs,edges,paired)
    driver.write_text(code)
    m['files']['driver.cpp']=sha(driver)
    if paired:
        (source/'prefix.cpp').write_text(extra)
        m['exports'].append('run_prefix')
        m['sources'].append('prefix.cpp')
        m['files']['prefix.cpp']=sha(source/'prefix.cpp')
    m['generator']['tools/perf/zone_tail.py']=sha(Path(__file__))
    (source/'manifest.json').write_text(json.dumps(m,sort_keys=True,indent=2)+'\n')


def spans(data,prefix=b'tail_zone_'):
    # Only disassemble the selected function range of the import-free module.
    ids=set()
    pos=8
    code=None
    while pos<len(data):
        section=data[pos]
        length,start=uleb(data,pos+1)
        pos=start+length
        require(section!=2 and pos<=len(data),'invalid or imported trial')
        if section==10:
            code=start
        if section!=0 or data[start:start+5]!=b'\4name':
            continue
        i=start+5
        while i<pos:
            kind=data[i]
            size,j=uleb(data,i+1)
            i=j+size
            if kind==1:
                count,j=uleb(data,j)
                for _ in range(count):
                    index,j=uleb(data,j)
                    n,j=uleb(data,j)
                    if data[j:j+len(prefix)]==prefix:
                        ids.add(index)
                    j+=n
    require(code is not None and ids,'missing matching zone functions')
    count,i=uleb(data,code)
    require(max(ids)<count,'unexpected zone indices')
    last=max(ids)
    for index in range(last+1):
        n,j=uleb(data,i)
        if index in ids:
            yield i,j+n
        i=j+n


def verify(path):
    ld=subprocess.check_output(['em++','-print-prog-name=wasm-ld'],text=True).strip()
    tool=Path(ld).with_name('llvm-objdump')
    with path.open('rb') as file,mmap.mmap(file.fileno(),0,access=mmap.ACCESS_READ) as data:
        ranges=list(spans(data))
    lines=subprocess.check_output([tool,'-d','--no-show-raw-insn',f'--start-address={ranges[0][0]}',
                                   f'--stop-address={ranges[-1][1]}',path],text=True)
    calls=[int(pc,16) for pc in re.findall(r'^\s*([0-9a-f]+):\s+return_call\s',lines,re.M)]
    counts=[sum(start<=pc<end for pc in calls) for start,end in ranges]
    require(all(counts),'missing return_call in linked trial')
    return dict(tailZones=len(counts),returnCalls=sum(counts))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--single',action='store_true')
    args=cli.parse_args()
    wasm=build_trial(args.output,not args.single,rewrite,tail_source='driver.cpp' if args.single else 'prefix.cpp')
    linked=verify(args.output/'oblivion.wasm')
    require(linked['tailZones']==24,'changed linked tail zones')
    print(json.dumps(dict(**wasm,**linked)))
