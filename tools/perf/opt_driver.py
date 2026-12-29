"""Post-link function-local Binaryen trials for the pinned, import-free scan engine."""
import argparse
from hashlib import sha256
import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT,require
from tools.perf.driver_sizes import names,number,sections
from tools.perf.play_compact import SCAN

HEADER=b'\0asm\1\0\0\0'
STUB=b'\0\0\x0b'  # no locals, unreachable, end. Never installed.
OPT=ROOT.parent/'emsdk/upstream/bin/wasm-opt'
BASE=ROOT/'build/fps-refscan-late/candidate'
LOCAL=('--rse','--coalesce-locals','--reorder-locals','--vacuum')
PASSES={
    'encode':(),
    'locals':LOCAL,
    'cse':('--simplify-locals-nostructure','--local-cse',*LOCAL),
    'stack':('--optimize-stack-ir',),
    'flow':('--optimize-level=3','--merge-blocks','--remove-unused-brs',
            '--optimize-instructions','--simplify-locals','--local-cse',
            '--code-folding','--code-pushing','--merge-blocks','--remove-unused-brs',
            '--simplify-locals','--optimize-instructions',*LOCAL,'--optimize-stack-ir'),
}


def size(n):
    require(0<=n<2**32,'invalid Wasm length')
    out=bytearray()
    while n>127:
        out.append(128|(n&127))
        n>>=7
    out.append(n)
    return bytes(out)


def block(body):
    return size(len(body))+body


def custom(data,start,end):
    n,p=number(data,start,end)
    require(p+n<=end,'invalid section name')
    return data[p:p+n],p+n


def parse(data):
    require(data.startswith(HEADER),'invalid engine')
    standard={}
    extra={}
    for kind,start,end in sections(data,len(HEADER),len(data)):
        if kind:
            require(kind not in standard,'duplicate Wasm section')
            standard[kind]=data[start:end]
        else:
            key,p=custom(data,start,end)
            require(key not in extra,'duplicate custom section')
            extra[key]=data[p:end]
    require(list(standard) in ([1,3,5,6,7,10,11],[1,3,5,6,7,10])
            and b'name' in extra,'unexpected module layout')
    code=standard[10]
    count,_=number(code,0,len(code))
    funcs=standard[3]
    require(number(funcs,0,len(funcs))[0]==count,'wrong function count')
    return standard,extra,count


def function_names(value):
    rows=[value[a:b] for k,a,b in sections(value,0,len(value)) if k==1]
    require(len(rows)==1,'expected function names')
    return rows[0]


def indexed_names(count):
    # Do not depend on arbitrary escaping of demangled C++ names. Give
    # every function a unique identity including the unselected bodies.
    raw=bytearray(size(count))
    for i in range(count):
        raw+=size(i)+block(f'f{i}'.encode())
    return bytes(raw)


def bodies(code):
    count,p=number(code,0,len(code))
    for i in range(count):
        start=p
        n,p=number(code,p,len(code))
        require(n and p+n<=len(code) and code[p+n-1]==11,'malformed function body')
        yield i,start,p,p+n
        p+=n
    require(p==len(code),'trailing function bytes')


def module(standard,extra):
    return b''.join([HEADER,*(bytes([k])+block(v) for k,v in standard.items()),
                     *(b'\0'+block(block(k)+v) for k,v in extra.items())])


def skeleton(standard,extra,count,selected):
    # Local passes only. No inlining, effect propagation or interprocedural
    # reasoning about placeholder callees. Keep all indices intact.
    code=standard[10]
    raw=bytearray(size(count))
    stub=block(STUB)
    for i,start,_,end in bodies(code):
        raw+=code[start:end] if i in selected else stub
    compact={k:v for k,v in standard.items() if k!=11}
    compact[10]=raw
    identities=indexed_names(count)
    return module(compact,{b'name':b'\1'+block(identities),b'target_features':extra[b'target_features']}),identities


def transplant(standard,extra,selected,identities,encoded):
    candidate,info,count=parse(encoded)
    require(11 not in candidate and all(candidate[k]==standard[k] for k in (1,3,5,6,7)),
            'Binaryen changed the ABI or function signatures')
    require(function_names(info[b'name'])==identities,'Binaryen changed function indices')
    old,new=standard[10],candidate[10]
    out=bytearray(size(count))
    touched=changed=before=after=0
    cursor=len(out)
    for i,start,pos,end in bodies(new):
        n,p=number(old,cursor,len(old))
        if i in selected:
            require((new[pos:end]==STUB)==(old[p:p+n]==STUB),'changed unreachable body')
            touched+=1
            before+=n
            after+=end-pos
            changed+=new[pos:end]!=old[p:p+n]
            out+=new[start:end]
        else:
            require(new[pos:end]==STUB,'modified stub')
            out+=old[cursor:p+n]
        cursor=p+n
    require(touched==len(selected) and cursor==len(old),'unmatched selected functions')
    # Original data and names remain valid. DWARF offsets no longer do.
    custom={k:v for k,v in extra.items() if not k.startswith(b'.debug_')}
    result=module({**standard,10:out},custom)
    return result,dict(selected=touched,changed=changed,before=before,after=after)


def optimize(base,output,mode,tool=OPT):
    require(not output.exists() and not output.is_symlink(),'fresh build path required')
    meta=json.loads((base/'objects.json').read_bytes())
    data=(base/'oblivion.wasm').read_bytes()
    require(meta['wasm']['sha256']==sha256(data).hexdigest()==SCAN and meta['latePrefix'],
            'expected pinned late scan engine')
    standard,extra,count=parse(data)
    raw=function_names(extra[b'name'])
    selected,_=names(raw,0,len(raw))
    require(len(selected)==1477 and count==421000,'unexpected driver')
    slim,identities=skeleton(standard,extra,count,selected)
    version=subprocess.check_output([tool,'--version'],text=True).strip()
    args=['--preserve-type-order','-g',*PASSES[mode]]
    output.parent.mkdir(exist_ok=True,parents=True)
    with TemporaryDirectory(dir=output.parent,prefix='.opt-') as folder:
        tmp=Path(folder)
        src,encoded=tmp/'input.wasm',tmp/'out.wasm'
        src.write_bytes(slim)
        subprocess.run([tool,src,*args,'-o',encoded],check=True,
                       env={**os.environ,'BINARYEN_CORES':'2'})
        result,stats=transplant(standard,extra,selected,identities,encoded.read_bytes())
        stage=tmp/'result'
        stage.mkdir()
        wasm=stage/'oblivion.wasm'
        wasm.write_bytes(result)
        subprocess.run(['node','-e',"new WebAssembly.Module(require('fs').readFileSync(process.argv[1]))",wasm],
                       check=True)
        stats.update(base=SCAN,mode=mode,tool=version,options=args,bytes=len(result))
        meta.update(postLink=stats)
        meta['wasm']['sha256']=sha256(result).hexdigest()
        (stage/'objects.json').write_text(json.dumps(meta,indent=2,sort_keys=True)+'\n')
        stage.rename(output)
    return dict(**stats,sha256=meta['wasm']['sha256'])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--base',type=Path,default=BASE)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--mode',choices=PASSES,required=True)
    args=cli.parse_args()
    print(json.dumps(optimize(args.base,args.output,args.mode)))
