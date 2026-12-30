"""Toggle just one candidate in the merged, async, lock-cached exterior player."""
import argparse
import json
import os
import subprocess
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import ini_soak,lock_cache,lock_soak,plane_soak,quick_soak
from tools.perf.play_compact import SCAN
from tools.perf.scalar_soak import SOAK


ROUTES=('priority','context','source-fixed','compose','object-chain','direct-region','store-pair')
COUNTED=('cold-map','bitmap','state-parent','dynamic-tail','lod-math','combined','constant-resume')
MODES=(*ROUTES,'draw','list','sampler','returns',*COUNTED)


def install(routes,host,mode,*,distance=False):
    lock_soak.install(routes,host)
    ini_soak.install(routes,'distance' if distance else 'control',async_music=True)
    if distance:
        from tools.perf import approach
        approach.install(routes)
    mime,read=routes[SOAK]
    code=read().decode()
    if mode in (*ROUTES,'list','returns',*COUNTED):
        path=lock_soak.RUNTIME
        kind,source=routes[path]
        body=source().decode()
        marker='sidecarActive:!!candidate,'
        require(body.count(marker)==1,'missing runtime hook')
        if mode=='constant-resume':
            select='rt.resumeMode(trial.enabled());'
            stats='()=>({hits:rt.resumeCount(0),misses:rt.resumeCount(1)})'
        elif mode=='cold-map':
            body=body.replace(marker,marker+'''coldSelect:on=>{w.cold_enabled.value=on;},
    coldStats:()=>({hits:w.cold_hits.value>>>0,misses:w.cold_misses.value>>>0}),''')
            select='rt.coldSelect(+trial.enabled());'
            stats='rt.coldStats'
        elif mode=='bitmap':
            body=body.replace(marker,marker+'bitmapCount:i=>w.bitmap_count(i)>>>0,bitmapSelect:w.bitmap_select,')
            select='rt.bitmapSelect(+trial.enabled());'
            stats='()=>({hits:rt.bitmapCount(0),misses:rt.bitmapCount(1)})'
        elif mode=='state-parent':
            body=body.replace(marker,marker+'parentCount:i=>w.state_parent_count(i)>>>0,parentSelect:w.state_parent_select,')
            select='rt.parentSelect(+trial.enabled());'
            stats='()=>({hits:rt.parentCount(0),misses:rt.parentCount(1)})'
        elif mode in ('lod-math','dynamic-tail','combined'):
            from tools.perf.combined import PROBES
            names=PROBES if mode=='combined' else (mode.replace('-','_'),)
            toggles=''.join(f'w.{name}_select(on);' for name in names)
            counts=','.join(f'w.{name}_count({i})>>>0' for name in names for i in range(2))
            body=body.replace(marker,marker+'selectGroup:on=>{'+toggles+'},groupCounts:()=>['+counts+'],')
            select='rt.selectGroup(+trial.enabled());'
            stats='''()=>{
    const detail=rt.groupCounts();
    let hits=0,misses=0;
    for(let i=0;i<detail.length;i+=2) {hits+=detail[i];misses+=detail[i+1];}
    return {hits,misses,detail};
  }'''
        elif mode in ('list','returns'):
            body=body.replace(marker,marker+'listCount:i=>w.list_count(i)>>>0,listSelect:w.list_select,')
            select='rt.listSelect(+trial.enabled());'
            stats='()=>({hits:rt.listCount(0),misses:rt.listCount(1),completed:rt.listCount(2)})'
        else:
            body=body.replace(marker,marker+'routeCount:()=>w.route_count()>>>0,routeSelect:w.route_select,')
            select='rt.routeSelect(+trial.enabled());'
            stats='()=>({hits:rt.routeCount(),misses:0})'
            if mode in ('compose','object-chain'):
                methods = ('w.object_attempts','w.object_count') if mode=='object-chain' else (
                    'w.compose_attempts','w.compose_hits')
                body=body.replace(marker,marker+f'attempts:{methods[0]},composed:{methods[1]},')
                stats='()=>({hits:rt.routeCount(),misses:0,transforms:[rt.attempts()>>>0,rt.composed()>>>0]})'
        routes[path]=(kind,lambda:body.encode())
    elif mode=='sampler':
        from tools.perf import sampler_pair
        sampler_pair.install(routes)
        code="import {selectSamplerTrial,samplerStats} from '/web/gpu/programmable.mjs';\n"+code
        select='selectSamplerTrial(trial.enabled());'
        stats='samplerStats'
    else:
        require(mode=='draw','unknown experiment')
        delta=Path(__file__).with_name('draw_validation.patch').read_bytes()
        subprocess.run(['git','apply','-'],input=delta,cwd=host,check=True)
        for path in ('/web/host/d3d_draw.mjs','/web/host/d3d_state.mjs'):
            routes[path]=(routes[path][0],(host/path[1:]).read_bytes)
        code="import {cacheDrawState,drawCacheStats,completedDraws} from '/web/host/d3d_draw.mjs';\n"+code
        select='cacheDrawState(trial.enabled());'
        stats='()=>({...drawCacheStats(),completed:completedDraws()})'
    # Do not advance the switch until the just-completed frame has been
    # recorded and take() has switched order at a 30 second boundary.
    switch='rt.lockBatch(trial.enabled());'
    for old,new in [
        ('if (swapped) '+switch,'if (swapped) '+select),
        (switch,'rt.lockBatch(true);\n  '+select),
        ('  const locks=[];',f'''  const locks=[],probes=[];
  const probe={stats};
  let prior=probe();'''),
        ('        lastLocks=totalLocks;', '''        lastLocks=totalLocks;
        const next=probe();
        probes.push([(next.hits-prior.hits)>>>0,next.misses-prior.misses]);
        if (next.completed!==undefined) probes.at(-1).push(next.completed-prior.completed);
        if (next.transforms) probes.at(-1).push(...next.transforms.map((n,i)=>(n-prior.transforms[i])>>>0));
        if (next.detail?.length>2) probes.at(-1).push(...next.detail.map((n,i)=>(n-prior.detail[i])>>>0));
        prior=next;'''),
        ('locks:locks.splice(0)','locks:locks.splice(0),probes:probes.splice(0)')]:
        require(code.count(old)==1,'unexpected player hook '+old)
        code=code.replace(old,new)
    if mode=='cold-map':
        code=code.replace('next.misses-prior.misses','(next.misses-prior.misses)>>>0')
    routes[SOAK]=(mime,lambda:code.encode())


def verify(samples,mode):
    require(mode in MODES,'unknown experiment')
    # In contrast with the lock A/B trial, every frame here must use locks.
    lock_soak.verify(samples,timing=True)
    orders=quick_soak.order_summaries(samples,False)
    coverage={}
    if mode=='combined':
        from tools.perf.combined import PROBES
    for before,after in zip(samples,samples[1:]):
        key,rows,end=plane_soak.check_paired(before,after,*plane_soak.fixed_batches(before,after))
        probes=after['probes']
        require(len(probes)==len(rows) and end>32,'incomplete counter rows')
        total=miss=frames=completed=0
        fields=2 if mode in (*ROUTES,*COUNTED) else 3
        if mode in ('compose','object-chain'):
            attempts=composed=0
            fields=4
        if mode=='combined':
            detail=[0]*(2*len(PROBES))
            fields+=len(detail)
        for i,(probe,(_,steps,draws,_,_)) in enumerate(zip(probes,rows)):
            require(len(probe)==fields,'incomplete probe')
            hits,misses=probe[:2]
            enabled=key[i%8]=='B'
            require(all(type(v) is int and v>=0 for v in (hits,misses)) and
                    ((enabled or hits+misses==0) if mode in ('list','sampler','returns',*COUNTED) else (hits+misses>0)==enabled),
                    'probe in wrong arm')
            if mode=='draw':
                require(type(probe[2]) is int and hits+misses>=probe[2]==draws*enabled,
                        f'wrong number of draws {key} {i} {probe} for {draws}')
            elif mode=='sampler':
                require(type(probe[2]) is int and probe[2]==draws*enabled,
                        f'wrong sampler draw count {key} {i} {probe} for {draws}')
            elif mode=='returns':
                # Same selector ABI as the list loop, exactly three guest
                # blocks for each successful epilogue chain.
                require(type(probe[2]) is int and probe[2]==3*hits,'wrong number of merged returns')
            elif mode=='list':
                # Guest nodes can outnumber host polls. Even a frame with
                # no lookup is legitimate. Verify a nonempty window below.
                require(type(probe[2]) is int and 2*hits<=probe[2]<=32*hits,
                        'wrong number of merged list nodes')
            elif mode=='combined':
                values=probe[2:]
                require(all(type(n) is int and n>=0 for n in values) and
                        sum(values[::2])==hits and sum(values[1::2])==misses and
                        hits+misses<=65536*steps,'inconsistent combined probes')
                if enabled and 32<=i<end:
                    detail=[a+b for a,b in zip(detail,values)]
            elif mode=='constant-resume':
                require(hits+misses<=steps, 'more shader resumes than polls')
            elif mode=='cold-map':
                require(hits+misses<=65536*steps,'cold dispatch exceeds guest budget')
            elif mode in ('lod-math','dynamic-tail'):
                require(hits+misses<=65536*steps,'probe count exceeds guest budget')
            elif mode=='state-parent':
                # The eight optional virtual calls each add six blocks.
                require(85*hits+misses<=65536*steps,'state parent calls exceed guest budget')
            elif mode=='bitmap':
                require(7*hits+misses<=65536*steps,'bitmap calls exceed guest budget')
            else:
                require(not misses and hits<=steps,'wrong number of route calls')
                if mode in ('compose','object-chain'):
                    tries,done=probe[2:]
                    extra=18 if mode=='object-chain' else 4
                    require(type(tries) is int and type(done) is int and
                            0<=done<=tries and tries+extra*done<=65536*hits,
                            'transform count exceeds route budget')
                    if enabled and 32<=i<end:
                        attempts+=tries
                        composed+=done
            require(2*after['scanned'][i]+after['states'][i]+after['inlined'][i]+after['locks'][i]<=steps,
                    'batch exceeds step budget')
            if enabled and 32<=i<end:
                frames+=1
                total+=hits
                miss+=misses
                if mode in ('draw','list','sampler','returns'):
                    completed+=probe[2]
        require(frames==orders[key]['B']['n'] and (total+miss if mode in ('returns','state-parent','lod-math','dynamic-tail') else total),
                'inactive trial')
        coverage[key]=dict(frames=frames,hits=total,misses=miss)
        if mode in ('compose','object-chain'):
            require(attempts>0,'missing transform attempts')
            coverage[key].update(attempts=attempts,composed=composed,perFrame=composed/frames,
                                 hitRate=composed/attempts)
        if mode=='combined':
            coverage[key]['paths']={name:dict(hits=h,misses=m,hitsPerFrame=h/frames)
                                    for name,h,m in zip(PROBES,detail[::2],detail[1::2])}
        if mode=='constant-resume':
            require(sum(sum(p) for p in probes)<=after['constantHits']-before['constantHits'],
                    'more resume attempts than constant commits')
        if mode in ('cold-map','lod-math','dynamic-tail','constant-resume'):
            coverage[key].update(hitsPerFrame=total/frames,hitRate=total/(total+miss))
        if mode=='state-parent':
            coverage[key].update(minBlocks=85*total,maxBlocks=133*total,
                                 hitsPerFrame=total/frames,hitRate=total/(total+miss))
        if mode=='bitmap':
            coverage[key].update(blocks=7*total,hitsPerFrame=total/frames,hitRate=total/(total+miss))
        if mode=='list':
            coverage[key].update(nodes=completed,nodesPerGroup=completed/total)
        if mode=='returns':
            coverage[key].update(blocks=completed,chainsPerFrame=total/frames,hitRate=total/(total+miss))
        if mode=='sampler':
            coverage[key].update(completed=completed,slots=total+miss,slotHitRatio=total/(total+miss))
        if mode=='draw':
            coverage[key].update(completed=completed,extraAttempts=total+miss-completed)
    return dict(orders=orders,probeCoverage=coverage)


def run(image,chrome,key,build,digest,mode,*,distance=False):
    require(mode!='draw' or digest==SCAN,'draw trial requires pinned scan engine')
    def setup(routes,host):
        install(routes,host,mode,distance=distance)
    module=lock_cache
    if mode=='constant-resume':
        from tools.perf import constant_resume as module
        require(digest==module.LEAN_COLD, 'resume trial requires pinned lean cold engine')
    data=plane_soak.inline_run(image,chrome,key,build,digest,mode,setup,module=module)
    ini_soak.record(data,'distance' if distance else 'control',async_music=True)
    if distance:
        from tools.perf import approach
        lock_soak.check_preset(data['ini'],'distance')
        data['preset']='distance'
        data['summary']['approach']=approach.verify(data['reload'])
    data['summary'].update(verify(data['reload']['soak'],mode))
    data.update(mergeModes='on',lockModes='on',probe=mode,probeModes=dict(A='off',B='on'))
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--mode',choices=MODES,required=True)
    cli.add_argument('--short-distance',action='store_true',help='pace approach and use the distance graphics preset')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,args.mode,distance=args.short_distance)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['probeCoverage'])
