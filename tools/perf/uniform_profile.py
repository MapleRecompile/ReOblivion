"""Count shader-packing shapes and first differing words in a disposable outdoor trial."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import constant_soak
from tools.perf.scalar_soak import SOAK

GPU='/web/gpu/programmable.mjs'

PROBE="""
let uniformRows;
export function nextUniformWindow() {
  const result=uniformRows;
  uniformRows=[{},{}];
  return result;
}
function observeUniform(binding,ref,words,length,index) {
  if (!uniformRows) return;
  const row=uniformRows[binding];
  // No register contents or shader identifiers leave the worker.
  const key=[words,ref.floatRegionBytes,ref.intRegionBytes,ref.boolRegionBytes,
    ref.floatDefaults.length,ref.intDefaults.length,ref.boolDefaults.length,
    +(ref.alphaTestOffset>=0),ref.samplerBiasCount??0].join(',');
  const group=row[key]??={calls:0,changedLength:0,equal:0,first:{},plain:0};
  group.calls++;
  for(const entry of ref.floatDefaults)
    if(Array.isArray(entry.values) && entry.values.length===4) group.plain++;
  if (length!==words) group.changedLength++;
  else if (index===words) group.equal++;
  else group.first[index]=(group.first[index]??0)+1;
}
"""


def instrument(routes):
    def edit(path,prefix,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'changed uniform probe hook '+old)
            code=code.replace(old,new)
        data=(prefix+code).encode()
        routes[path]=(mime,lambda:data)

    # Keep both the re-use and changed-length cases in the histogram.
    edit(GPU,PROBE,[
        ('      if (i===values.length) {',
         '''      // A fast mismatch at c20 leaves i at 4. Recover the true
      // first difference for the histogram even if c1..c19 also changed.
      if (i===4) while (i<values.length && last[start+i]===values[i]) i++;
      observeUniform(binding,ref,values.length,lengths[binding],i);
      if (i===values.length) {'''),
        ('    if (batch) {\n      offsets[binding]=aligned(cursor);',
         '''    if (lengths[binding]!==values.length)
      observeUniform(binding,ref,values.length,lengths[binding],0);
    if (batch) {
      offsets[binding]=aligned(cursor);''')])
    edit(SOAK,f"import {{nextUniformWindow}} from '{GPU}';\n",[
        ('  const samples=[];','  const samples=[]; let drawn=0; nextUniformWindow();'),
        ('    if (!status) programs++;','    if (!status) { programs++; drawn++; }'),
        ('yieldMs:parked});','yieldMs:parked,drawn,uniforms:nextUniformWindow()});')])


def summary(samples):
    require(len(samples)==3,'expected two uniform windows')
    result=[]
    for before,after in zip(samples,samples[1:]):
        draws=after['drawn']-before.get('drawn',0)
        require(draws>=after['frame']-before['frame']>0 and len(after['uniforms'])==2,
                'missing programmable draws')
        window={}
        for name,groups in zip(('vs','ps'),after['uniforms']):
            calls=plain=defaults=equal=changed=compared=words=0
            for key,g in groups.items():
                layout=[int(x) for x in key.split(',')]
                require(len(layout)==9 and min(layout)>=0 and layout[0]>0,'invalid packing layout')
                n,_,_,_,floats,*_=layout
                count=g['calls']
                require(all(type(x) is int and x>=0 for x in
                            (count,g['plain'],g['equal'],g['changedLength'],*g['first'].values()))
                        and count>0 and g['plain']<=floats*count and
                        g['equal']+g['changedLength']+sum(g['first'].values())==count
                        and all(0<=int(k)<n for k in g['first']),'inconsistent uniform counts')
                calls+=count
                words+=n*count
                defaults+=floats*count
                plain+=g['plain']
                equal+=g['equal']
                changed+=g['changedLength']
                compared+=n*g['equal']+sum((int(k)+1)*v for k,v in g['first'].items())
            require(calls==draws,'missing or duplicate stage')
            window[name]=dict(calls=calls,layouts=len(groups),words=words,defaults=defaults,
                              plain=plain,equal=equal,changedLength=changed,compared=compared)
        result.append(window)
    return result


def run(image,chrome,key,build):
    original=constant_soak.install
    def install(*args,**kw):
        original(*args,**kw)
        instrument(args[0])
    with patch.object(constant_soak,'install',install):
        data=constant_soak.run(image,chrome,key,build,timing=True,math=True)
    data['uniformProfile']=summary(data['reload']['soak'])
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['uniformProfile'])
