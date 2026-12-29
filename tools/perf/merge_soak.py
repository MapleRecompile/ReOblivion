"""Alternate encoder reuse or direct uniform writes on a fixed inline-math runtime."""
import argparse
import json
import os
import subprocess
from tempfile import TemporaryDirectory
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import plane_soak,quick_soak,reference_soak
from tools.perf.scalar_soak import SOAK


def direct_overlay(routes):
    # The extra guards did not speed up the paired run. Keep the entire
    # experiment, including the display switch, out of the player scripts.
    with TemporaryDirectory() as folder:
        root=Path(folder)
        (root/'web/gpu').mkdir(parents=True)
        paths=('/web/gpu/display.mjs','/web/gpu/programmable.mjs')
        for path in paths:
            (root/path[1:]).write_bytes(routes[path][1]())
        subprocess.run(['git','apply','--no-index','-'],cwd=root,check=True,
                       input=Path(__file__).with_name('direct_uniforms.patch').read_bytes())
        for path in paths:
            data=(root/path[1:]).read_bytes()
            routes[path]=(routes[path][0],lambda data=data:data)


def install(routes,host,*,direct_uniforms=False):
    reference_soak.install(routes,host,inline=True)

    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected merge probe '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    toggle='target.setMergePasses(trial.enabled());'
    enabled='+mergePasses'
    extra=''
    if direct_uniforms:
        direct_overlay(routes)
        # Fix the encoder policy at display creation. Calling setMergePasses
        # at each boundary would add a flush unrelated to uniform writes.
        edit('/tests/host/exterior_worker.mjs',[('display(device,canvas,{batch:true})',
              'display(device,canvas,{batch:true,mergePasses:true})')])
        toggle='target.setDirectUniforms(trial.enabled());'
        enabled='mergePasses?+directUniforms:-1'
        extra=',programs.directCount()'
    # Keep counters private to the local benchmark. Count clears even
    # when the display submits them outside the programmable renderer.
    edit('/web/gpu/programmable.mjs',[
        ('submissions:0,uploads:0','passes:0,submissions:0,uploads:0'),
        ('const pass=enc.beginRenderPass(', 'stats.passes++;\n      const pass=enc.beginRenderPass(')])
    edit('/web/gpu/display.mjs',[
        ('  function clear(flags,','  let clears=0,separate=0;\n  function clear(flags,'),
        ('    encoder.beginRenderPass(desc).end();','''    encoder.beginRenderPass(desc).end();
    clears++;
    if (!shared) separate++;'''),
        ('programStats:()=>programs?.stats(),',f'''programStats:()=>programs?.stats(),
    mergeStats(){{
      const s=programs.stats();
      return [{enabled},s.passes,clears,s.submissions+separate,s.uploads,s.draws{extra}];
    }},''')])
    switch='rt.inlineMathBatch(trial.enabled());'
    edit(SOAK,[
        ('if (swapped) '+switch,'if (swapped) '+toggle),
        (switch,f'''rt.inlineMathBatch(true);
  {toggle}
  let beforePasses=target.mergeStats();
  const gpu=[];'''),
        ('        if (at>=nextTurn) {','''        const nowPasses=target.mergeStats();
        gpu.push(nowPasses.map((v,i)=>i?v-beforePasses[i]:v));
        beforePasses=nowPasses;
        if (at>=nextTurn) {'''),
        ('yieldMs:parked','yieldMs:parked,passCounts:gpu.splice(0)')])


def verify(samples,*,direct_uniforms=False):
    require(len(samples)==3,'expected two GPU windows')
    orders=quick_soak.order_summaries(samples,False)
    fields=('frames','passes','clears','submits','uploads','draws')
    if direct_uniforms:
        fields+=('directWrites',)
    results={}
    for prev,cur in zip(samples,samples[1:]):
        pattern,rows,end=plane_soak.check_paired(prev,cur,*plane_soak.fixed_batches(prev,cur))
        gpu=cur['passCounts']
        require(len(rows)==len(gpu),'missing GPU frames')
        for i,(row,record) in enumerate(zip(rows,gpu)):
            require(len(record)==len(fields) and all(type(n) is int and n>=0 for n in record),'invalid GPU counts')
            enabled,passes,clears,submitted,uploads,draws=record[:6]
            require(enabled==int(pattern[i%8]=='B') and 0<passes<=draws==row[2] and
                    0<submitted<=passes+clears and uploads<=submitted and
                    (direct_uniforms or enabled or submitted==passes+clears),'inconsistent GPU frame')
            if direct_uniforms:
                require((record[6]>0)==bool(enabled) and record[6]<=2*draws,'unexpected direct GPU writes')
        results[pattern]={}
        for arm in 'AB':
            group=[gpu[i] for i in range(32,end) if pattern[i%8]==arm]
            require(group and len(group)==orders[pattern][arm]['n'],'misaligned GPU sample')
            totals=[sum(col) for col in zip(*group)]
            if direct_uniforms or arm=='B':
                require(totals[3]<totals[1]+totals[2],'no submissions merged')
            results[pattern][arm]=dict(zip(fields,[len(group),*totals[1:]]))
    return dict(orders=orders,gpu=results)


def run(image,chrome,key,build,digest,*,direct_uniforms=False):
    mode='direct-uniforms' if direct_uniforms else 'multi-pass'
    data=plane_soak.inline_run(image,chrome,key,build,digest,mode,
                               lambda routes,host:install(routes,host,direct_uniforms=direct_uniforms))
    data['summary'].update(verify(data['reload']['soak'],direct_uniforms=direct_uniforms))
    data['mergeModes']='on' if direct_uniforms else {'A':'off','B':'on'}
    if direct_uniforms:
        data['directModes']={'A':'off','B':'on'}
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--direct-uniforms',action='store_true',help='compare direct uniform writes with pass merging always on')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             direct_uniforms=args.direct_uniforms)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['gpu'])
