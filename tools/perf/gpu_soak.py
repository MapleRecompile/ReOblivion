"""Pair draw optimizations without recreating GPU resources on a mode change."""
import argparse
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import math_batch, quick_soak, scalar_sidecar_soak as paired
from tools.perf.play_compact import LOOKUP, continuous_runtime
from tools.perf.uniform_profile import GPU

OLD_BINDINGS="""function vertexBindings(program,buffers) {
  if (!fastDraw) {
    const slots=new Set();
    for (const {usage,usageIndex} of program.vs.result.reflection.inputs) {
      const matches=program.elements.filter(e=>e[4]===usage && e[5]===usageIndex);
      if (matches.length!==1) return;
      slots.add(matches[0][0]);
    }
    return [...slots].sort((a,b)=>a-b).map(slot=>({slot,binding:buffers.binding(slot)}));
  }"""


def install(routes,host,*,include_views=False):
    paired.instrument(routes,host,60,False,True)

    def edit(path,changes,prefix=''):
        mime,read=routes[path]
        code=read().decode()
        for before,after in changes:
            require(code.count(before)==1,'unexpected GPU hook '+before)
            code=code.replace(before,after)
        data=(prefix+code).encode()
        routes[path]=(mime,lambda:data)

    marker='sidecarActive:!!candidate,'
    edit('/web/host/runtime.mjs',[(marker,continuous_runtime(marker))])
    edit(paired.SAVE,[('rt.attachDisplay(target);',"""Object.defineProperty(target,'lost',{writable:false,configurable:false});
    rt.attachDisplay(target,{constantReadOnly:true});""")])
    # Keep the last identity tuple valid even when switching from A back to B.
    # Both modes update it. Only B avoids the actual WeakMap queries.
    changes=[('recent && '+name+'===last','fastDraw && recent && '+name+'===last')
             for name in ('vs','ps','elements')]
    changes.extend([
        ('  for (const d of reflection.floatDefaults) {',
         '''  if (!fastDraw) {
    for (const d of reflection.floatDefaults) floats.set(d.values,d.register*4);
  } else for (const d of reflection.floatDefaults) {'''),
        ('    stats.draws++;','    totals[+fastDraw]++;\n    stats.draws++;')])
    if include_views:
        # Leave views valid across transitions. B always copies current values,
        # even when A changed the backing store or used a different length.
        changes.extend([
            ('  if (i) {', '''  if (!fastDraw) {
    if (i) target.set(bank.I.subarray(0,i),f);
    if (b) target.set(bank.B.subarray(0,b),f+i);
  } else if (i) {'''),
            ('  if (b) {','  if (fastDraw && b) {')])
    edit(GPU,changes,"""export let fastDraw=false;
const totals=[0,0];
export function chooseDraw(on) { fastDraw=on; }
export function drawCounts() { return totals.slice(); }
""")
    edit('/web/host/d3d_draw.mjs',[('function vertexBindings(program,buffers) {',OLD_BINDINGS)],
         f"import {{fastDraw}} from '{GPU}';\n")
    edit(paired.SOAK,[
        ('const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});',
         """if (!rt.continuousBatch) throw Error('missing continuous batching');
  const polls=batchPoll(rt);
  chooseDraw(trial.enabled());"""),
        ("return {mode:'poll',pollCalls,",
         "return {drawCounts:drawCounts(),mathHits:rt.mathCount(),constantHits:rt.constantCount(),mode:'poll',pollCalls,"),
        ('      swapped=false;', '      if (swapped) chooseDraw(trial.enabled());\n      swapped=false;')],
         f"import {{chooseDraw,drawCounts}} from '{GPU}';\n")


def verify(samples):
    orders=quick_soak.order_summaries(samples,False)
    for prev,cur in zip(samples,samples[1:]):
        rows=cur['paired']['rows']
        pattern=cur['paired']['pattern']
        # Include warmup and incomplete tail in the draw-counter check.
        expected=[sum(row[2] for i,row in enumerate(rows) if pattern[i%8]==arm) for arm in 'AB']
        require([b-a for a,b in zip(prev['drawCounts'],cur['drawCounts'],strict=True)]==expected,
                'mismatched program draw mode')
        steps=cur['pollTurns']-prev['pollTurns']-cur['idle']+prev['idle']
        hits=[cur[k]-prev[k] for k in ('sideCalls','constantHits','mathHits')]
        require(min(hits)>0 and sum(hits)<=steps==sum(r[1] for r in rows),'unexpected batch coverage')
    return orders


def run(image,chrome,key,build,*,include_views=False):
    require(quick_soak.digest(build/'oblivion.wasm')==LOOKUP,'unverified lookup engine')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        math_batch.prepare(host)
        with patch.object(quick_soak,'seed',lambda routes,*_:install(routes,host,include_views=include_views)):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
    require(data['reload']['wasmSha256']==LOOKUP,'different engine')
    data['summary'].update(orders=verify(data['reload']['soak']))
    data.update(sidecarSha256=math_batch.DIGEST,continuousBatch=True,mathBatch=True,compareRegisterViews=include_views)
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--include-views',action='store_true',help='also switch integer and boolean register reuse')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,include_views=args.include_views)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['orders'])
