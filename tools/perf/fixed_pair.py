"""Alternate immediate and batched fixed draws in one private exterior run."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools import accept_exterior as exterior
from tools.analyze.pe import require


def instrument(routes):
    def edit(name,changes):
        mime,read=routes[name]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected fixed draw site '+old)
            code=code.replace(old,new)
        routes[name]=(mime,lambda:code.encode())

    # Share device, resources and programmable pipelines. The two fixed
    # renderers retain separate uniform buffers, views and pipeline caches.
    edit('/web/gpu/display.mjs',[
        ('  const allocations=new Map();','  const allocations=new Map(),modes=[];\n  let mode=0;'),
        ('fixed??=fixedRenderer(device,{batch:batch && fixedBatch});',
         'fixed??=modes[mode]??=fixedRenderer(device,{batch:!!mode});'),
        ('fixed?.close();','for (const renderer of modes) renderer?.close();'),
        ('return {resize,clear,present,close,drawIndexed,',"""return {fixedMode(next){
      flush();
      mode=Number(next);
      fixed=modes[mode];
    },resize,clear,present,close,drawIndexed,""")])
    edit('/web/gpu/fixed.mjs',[
        ('    open.pass.end();','    if (globalThis.fixedCounts) globalThis.fixedCounts.submits++;\n    open.pass.end();'),
        ('    pass.drawIndexed(', '    if (globalThis.fixedCounts) globalThis.fixedCounts.draws++;\n    pass.drawIndexed(')])
    edit('/tests/host/exterior_soak.mjs',[
        ('const trial=pair && pairedFrames(pair.driver,pair.w,pair.reverse);',"""let reverse=false;
  function begin() {
    const pattern=reverse?'BAABABBA':'ABBABAAB';
    const counts=globalThis.fixedCounts={submits:0,draws:0};
    const rows=[],submissions=[];
    let wait=0,park=0;
    target.fixedMode(pattern[0]==='A');
    return {
      record(ms,programs,waitMs,parked) {
        rows.push([Math.round(ms*1000),counts.draws+programs,programs,
          Math.round((waitMs-wait)*1000),Math.round((parked-park)*1000)]);
        submissions.push(counts.submits);
        wait=waitMs;
        park=parked;
        counts.submits=counts.draws=0;
        target.fixedMode(pattern[rows.length%8]==='A');
      },
      take() {
        reverse=!reverse;
        trial=begin();
        return {pattern,rows,submissions};
      },
      restore(){delete globalThis.fixedCounts;target.fixedMode(false);}
    };
  }
  let trial=begin();""")])
    return routes


def summarize(samples):
    results=[]
    for sample,pattern in zip(samples[1:],('ABBABAAB','BAABABBA'),strict=True):
        window=[samples[0],sample]
        exterior.check_pairs(window,pattern)
        pair=sample['paired']
        rows=pair['rows']
        submits=pair['submissions']
        require(len(rows)==len(submits) and all(type(n) is int and 0<=n<=row[1]-row[2] and (n>0 or row[1]==row[2]) and
                (pattern[i%8]=='A' or n==row[1]-row[2]) for i,(row,n) in enumerate(zip(rows,submits))),
                'invalid fixed submissions')
        stats=exterior.pair_summary(window)
        for label in 'AB':
            part=stats[label]
            part['fixedDraws']=part.pop('entries')-part['draws']
            part['programDraws']=part.pop('draws')
            part['fixedSubmits']=sum(submits[i] for i in range(32,8*(len(rows)//8)) if pattern[i%8]==label)
        results.append(dict(pattern=pattern,**stats))
    return results


def run(image,chrome,key,build):
    serve=exterior.server_routes
    with patch.object(exterior,'server_routes',lambda *a,**kw:instrument(serve(*a,**kw))):
        data=exterior.check(image,chrome,key,soak=60,dispatch=build,poll_soak=True,resolution='1920x1080')
    reload=data['reload']
    samples=reload['soak']
    return dict(wasm=reload['wasmSha256'],browser=reload['browser'],resolution=reload['resolution'],
                movement=reload['movement'],musicUnderruns=[data[k]['music']['underruns'] for k in ('exit','reload')],
                summary=summarize(samples),windows=[{k:s[k] for k in ('timing','paired','waitMs','yieldMs')} for s in samples[1:]])


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--chrome',required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'provide a fresh report path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build)
    with args.output.open('x') as stream:
        stream.write(json.dumps(result,indent=2)+'\n')
    print(result['summary'])
