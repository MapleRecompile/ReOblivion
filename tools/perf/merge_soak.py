"""Alternate WebGPU command encoder reuse on a fixed inline-math runtime."""
import argparse
import json
import os
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import plane_soak,quick_soak,reference_soak
from tools.perf.scalar_soak import SOAK


def install(routes,host):
    reference_soak.install(routes,host,inline=True)

    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected merge probe '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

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
        ('programStats:()=>programs?.stats(),','''programStats:()=>programs?.stats(),
    mergeStats(){
      const s=programs.stats();
      return [+mergePasses,s.passes,clears,s.submissions+separate,s.uploads,s.draws];
    },''')])
    switch='rt.inlineMathBatch(trial.enabled());'
    edit(SOAK,[
        ('if (swapped) '+switch,'if (swapped) target.setMergePasses(trial.enabled());'),
        (switch,'''rt.inlineMathBatch(true);
  target.setMergePasses(trial.enabled());
  let beforePasses=target.mergeStats();
  const gpu=[];'''),
        ('        if (at>=nextTurn) {','''        const nowPasses=target.mergeStats();
        gpu.push(nowPasses.map((v,i)=>i?v-beforePasses[i]:v));
        beforePasses=nowPasses;
        if (at>=nextTurn) {'''),
        ('yieldMs:parked','yieldMs:parked,passCounts:gpu.splice(0)')])


def verify(samples):
    require(len(samples)==3,'expected two GPU windows')
    orders=quick_soak.order_summaries(samples,False)
    results={}
    for prev,cur in zip(samples,samples[1:]):
        pattern,rows,end=plane_soak.check_paired(prev,cur,*plane_soak.fixed_batches(prev,cur))
        gpu=cur['passCounts']
        require(len(rows)==len(gpu),'missing GPU frames')
        for i,(row,record) in enumerate(zip(rows,gpu)):
            require(len(record)==6 and all(type(n) is int and n>=0 for n in record),'invalid GPU counts')
            enabled,passes,clears,submitted,uploads,draws=record
            require(enabled==int(pattern[i%8]=='B') and 0<passes<=draws==row[2] and
                    0<submitted<=passes+clears and uploads<=submitted and
                    (enabled or submitted==passes+clears),'inconsistent GPU frame')
        results[pattern]={}
        for arm in 'AB':
            group=[gpu[i] for i in range(32,end) if pattern[i%8]==arm]
            require(group and len(group)==orders[pattern][arm]['n'],'misaligned GPU sample')
            totals=[sum(col) for col in zip(*group)]
            require(arm=='A' or totals[3]<totals[1]+totals[2],'no submissions merged')
            results[pattern][arm]=dict(zip(('frames','passes','clears','submits','uploads','draws'),
                                           [len(group),*totals[1:]]))
    return dict(orders=orders,gpu=results)


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=plane_soak.inline_run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,
                               args.build,args.sha256,'multi-pass',install)
    data['summary'].update(verify(data['reload']['soak']))
    data['mergeModes']={'A':'off','B':'on'}
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['gpu'])
