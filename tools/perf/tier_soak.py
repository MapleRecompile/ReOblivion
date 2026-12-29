"""Compare secondary routing off (A) and on (B) in one lookup + math player."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import math_batch, quick_soak, scalar_sidecar_soak as paired
from tools.perf.play_compact import continuous_runtime


def install(routes,host):
    paired.instrument(routes,host,60,False,True)

    def edit(path,changes):
        mime,read=routes[path]
        code=read().decode()
        for old,new in changes:
            require(code.count(old)==1,'unexpected tier probe '+old)
            code=code.replace(old,new)
        routes[path]=(mime,lambda:code.encode())

    # Preserve the same read-only GPU and continuous math batching in A and B.
    marker='sidecarActive:!!candidate,'
    edit('/web/host/runtime.mjs',[(marker,continuous_runtime(marker))])
    edit(paired.SAVE,[('rt.attachDisplay(target);',"""Object.defineProperty(target,'lost',{writable:false,configurable:false});
    rt.attachDisplay(target,{constantReadOnly:true});""")])
    edit(paired.SOAK,[
        ('const polls=batchPoll({poll:rt.poll,pollBatch:(n,b,p)=>rt.pollBatch(n,b,p,trial.enabled())});',
         """if (!rt.continuousBatch) throw Error('missing continuous batching');
  rt.mathBatch(true);
  const polls=batchPoll(rt);"""),
        ("return {mode:'poll',pollCalls,",
         "return {mathHits:rt.mathCount(),constantHits:rt.constantCount(),mode:'poll',pollCalls,"),
        ('  driver.run=w.run;',"""  driver.run=w.run;
  const counts=()=>[w.tier_count(0)>>>0,w.tier_count(1)>>>0,w.tier_count(2)>>>0];
  let tier=[counts()];
  w.tier_select(+run);"""),
        ('    enabled:()=>run,','    select:()=>w.tier_select(+run),'),
        ('      run=kernels[pattern[++index%pattern.length]];',
         '      tier.push(counts());\n      run=kernels[pattern[++index%pattern.length]];'),
        ('const result={pattern,rows};','const result={pattern,rows,tier};\n      tier=[tier.at(-1)];'),
        # take() may have flipped the next pattern at this checkpoint. Switch
        # only after Present and the enclosing poll have both completed.
        ('      swapped=false;', '      if (swapped) trial.select();\n      swapped=false;')])


def verify(samples):
    require(len(samples)==3,'expected two 30-second windows')
    orders=quick_soak.order_summaries(samples,False)
    result={}
    prior=None
    for prev,cur in zip(samples,samples[1:]):
        pair=cur['paired']
        rows,pattern,counts=pair['rows'],pair['pattern'],pair['tier']
        steps=cur['pollTurns']-prev['pollTurns']-cur['idle']+prev['idle']
        batched=[cur[k]-prev[k] for k in ('sideCalls','constantHits','mathHits')]
        require(min(batched)>0 and sum(batched)<=steps==sum(r[1] for r in rows),'unexpected helper coverage')
        require(len(counts)==len(rows)+1 and all(len(row)==3 and
                all(type(n) is int and 0<=n<2**32 for n in row) for row in counts),'invalid tier counters')
        require(prior is None or prior==counts[0],'discontinuous tier counters')
        prior=counts[-1]
        active=[]
        for i,(a,b) in enumerate(zip(counts,counts[1:])):
            hits,blocks,misses=((y-x)&0xffffffff for x,y in zip(a,b))
            if pattern[i%8]=='A':
                require(not (hits or blocks or misses),'tier changed while disabled')
                continue
            # Validate warmup and the incomplete tail too. One guest entry
            # can execute at most its 65,536-block budget. A full uint32
            # wrap between adjacent Presents would exceed any measured frame.
            require(0<hits<=blocks and max(blocks,misses)<=min(2**31-1,65536*rows[i][1]),
                    'missing or inconsistent tier coverage')
            if 32<=i<len(rows)//8*8:
                active.append((hits,blocks,misses))
        n=len(active)
        require(n==orders[pattern]['B']['n'],'unequal measured tier frames')
        hits,blocks,misses=map(sum,zip(*active))
        result[pattern]=dict(frames=n,hits=hits,blocks=blocks,misses=misses,
                             hitsPerFrame=hits/n,blocksPerFrame=blocks/n,missesPerFrame=misses/n,
                             hitRate=hits/(hits+misses),blocksPerHit=blocks/hits)
    return dict(orders=orders,tier=result)


def run(image,chrome,key,build,sha256):
    require(re.fullmatch('[0-9a-f]{64}',sha256) and quick_soak.digest(build/'oblivion.wasm')==sha256,
            'wrong tier build')
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        require(hashlib.sha256(math_batch.prepare(host)).hexdigest()==math_batch.DIGEST,'wrong math helper')
        # The secondary dispatcher is linked as prefix.cpp. Only the object
        # check should expect this extra source, never a second run export.
        checked=quick_soak.checked_wasm
        def tier_objects(path,is_pair):
            require(not is_pair and path==build,'unexpected tier object check')
            return checked(path,True)
        with patch.object(quick_soak,'seed',lambda routes,*_:install(routes,host)), \
                patch.object(quick_soak,'checked_wasm',tier_objects):
            data=quick_soak.check(image,chrome,key,build,'1920x1080',60,True)
    require(data['reload']['wasmSha256']==sha256,'changed tier engine')
    data['summary'].update(verify(data['reload']['soak']))
    data.update(sidecarSha256=math_batch.DIGEST,continuousBatch=True,mathBatch=True,
                tierModes={'A':'disabled','B':'enabled'})
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--sha256',required=True,help='expected SHA-256 of the lookup engine with tier counters')
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['tier'])
