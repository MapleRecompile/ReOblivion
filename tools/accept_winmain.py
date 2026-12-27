"""Test a local worker against a closed route list. No game directory is served."""
import argparse
import hashlib
import zlib
import json
import os
from tempfile import TemporaryDirectory
from pathlib import Path

from tools.accept_probe import check_browser
from tools.analyze.pe import CONFIG, ROOT, REPORT, require
from tools.build_client import sha
from tools.image.default_ini import read_template
from tools.image.resources import bsa_entry

PAGE=b"""<!doctype html><meta charset=utf-8><script type=module>
const report=data=>fetch('/result',{method:'POST',body:JSON.stringify(data)});
const w=new Worker('/tests/host/worker.mjs',{type:'module'});
w.onmessage=({data})=>report(data);
w.onerror=event=>report({error:event.message});
</script>"""


# Independent of the guest read tracer. Each count covers at least the
# full S1 table extent, including original CRT look-ahead up to a page.
ARCHIVE_PAGES={'Meshes':12,'Textures - Compressed':12,'Sounds':4,
               'Voices1':28,'Voices2':37,'Misc':4}


def intervals(ranges):
    """Ignore HTTP request boundaries, but reject any byte requested twice."""
    result=[]
    for path,start,length in sorted(ranges):
        if result and result[-1][0]==path:
            end=result[-1][2]
            require(start>=end,'overlapping asset transfers')
            if start==end:
                result[-1]=(path,result[-1][1],end+length)
                continue
        result.append((path,start,start+length))
    return result


def check_pending_reads(loading,scene=None):
    # Each wait is assigned once, even with concurrent reads. Per-bucket
    # microsecond rounding can differ from the cumulative wait counter.
    buckets=loading.get('pendingAtWaitUs')
    require(isinstance(buckets,dict) and all(type(t) is int and t>=0 for t in buckets.values()),
            'invalid worker wait buckets')
    require(abs(sum(buckets.values())-(scene or loading['frames'][-1])['waitUs'])<=(len(buckets)+1)//2,
            'inconsistent worker wait totals')


def check_loading_samples(loading,*,runtime=False):
    previous_end=previous_bytes=previous_at=run=wait=0
    io=loading['io']
    for frame in loading['frames']:
        at,received,cost=(frame.get(k) for k in ('atUs','bytes','readbackUs'))
        require(all(type(x) is int for x in (at,received,cost)) and
                at>=previous_end and cost>=0 and previous_bytes<=received<=io['arrived']['bytes'],
                'invalid loading sample')
        if runtime:
            next_run,next_wait=frame.get('runUs'),frame.get('waitUs')
            require(type(next_run) is int and type(next_wait) is int and
                    run<=next_run and wait<=next_wait and
                    (next_run-run)+(next_wait-wait)<=at-previous_at+3,
                    'invalid worker timing')
            previous_at,run,wait=at,next_run,next_wait
        previous_end,previous_bytes=at+cost,received
    # The worker rounds elapsed time to the nearest millisecond. Some
    # pending reads can finish after the last sampled presentation.
    require(previous_end<=io['elapsedMs']*1000+500,'loading sample beyond capture')


def check_race_name(scene):
    race=scene.get('race',{})
    states=race.get('states',[])
    require(race.get('bound')==[1,2,10,20,21,90] and
            [s['n'] for s in states]==[1,*range(8,25)],'missing RaceSexMenu bindings or samples')
    events=race.get('callbacks',[])
    require(3<=len(events)<=16 and events[0]==dict(pc=0x5b4060,caller=0x575c29,arg=10,nameTile=True)
            and all(e==dict(pc=0x5b4780,caller=0x5767ba,arg=10,nameTile=True) for e in events[1:-2])
            and events[-2:]==[dict(pc=0x5bd760,caller=0x575ac0,arg=10,nameTile=True),
                              dict(pc=0x5b4990,caller=0x576983,arg=114)],
            'wrong name tile or character callback '+str(race))
    require(race.get('playerMatchesKey') is True,'player name assignment missing '+str(race))
    for s in states:
        if s['n']<=12:
            require(not s['focused'] and not s['length'],'name editor already active')
        if 16<=s['n']<=18:
            require(s['focused']==1 and not s['length'],'name editor did not gain focus')
        if s['n']>=21:
            require(s['focused']==1 and s['length']==1 and s.get('matchesKey') is True,
                    'missing typed character')


def check_race_done(scene,*,closed=False,hud_frames=0):
    race=scene.get('race',{})
    events=race.get('callbacks',[])
    split=next((i for i,e in enumerate(events) if e.get('arg')==90),len(events))
    check_race_name(dict(race=dict(race,callbacks=events[:split])))
    hits=events[split:]
    require(2<=len(hits)<=16 and hits[0]['pc']==0x5b4060 and hits[0]['caller']==0x575c29 and
            hits[-1]['pc']==0x5bd760 and hits[-1]['caller']==0x575ac0 and
            all(e['pc']==0x5b4780 and e['caller']==0x5767ba for e in hits[1:-1]) and
            all(e['arg']==90 and e.get('doneTile') is True for e in hits),'wrong race Done control')
    samples={s['n']:s for s in race.get('done',[])}
    for n in [32,42,47]:
        row=samples.get(n,{})
        require(1036 in row.get('menus',[]) and 1001 in row['menus'] and
                row.get('registered')==[1001,1004,1036] and row.get('closeFlag')==0 and
                row.get('callback')==0x5b4730 and row.get('origin')==1 and
                {4,5}<=set(row['bound']),'missing race dialog')
    require(race.get('message')==dict(caller=0x575ac0,id=5,callback=0x5b4730,origin=1,bound=True)
            and race.get('reply')==2 and race.get('confirmed') and race.get('closing'),
            'missing race confirmation or menu close')
    end=race.get('confirmedAt',0)
    last=race.get('closedAt',0) if closed else end
    rows=scene.get('sequence',{}).get('rows',[])
    require((not hud_frames or closed) and 51<=end<=last and last+hud_frames<=70 and last+hud_frames==len(rows),
            'race capture missed the confirmation boundary')
    # Fade length depends on the guest clock. Check dialog removal at
    # the observed transition, never assume a fixed presentation number.
    row=samples.get(end,{})
    menus=row.get('menus',[])
    require(1004 in menus and 1001 not in menus and
            row.get('registered')==([1004,1036] if 1036 in menus else [1004]),
            'unexpected race confirmation state '+str(row))
    require(row.get('closeFlag')==1 and
            all(s.get('closeFlag')==0 for n,s in samples.items() if n<end),
            'race close flag did not transition')
    if closed:
        for n in range(last,last+hud_frames+1):
            final=samples.get(n,{})
            require(final.get('registered')==[1004] and final.get('closeFlag')==1 and
                    1004 in final.get('menus',[]) and not {1001,1036}.intersection(final['menus']),
                    'missing race menu removal at '+str(n))
        if hud_frames:
            require(any(row.get('changed',0)>0 for row in rows[last:]),'static scene after menu removal')


def scene_cost_summary(rows):
    # The row's runUs is cumulative synchronous time. Subtract only disjoint
    # ranges. IO waits and diagnostic readback outside execution stay separate.
    totals={key:0 for key in ('guestUs','programmableUs','fixedUs','hostOtherUs','calls','drawCalls','fixedCalls')}
    samples=measured=control=0
    for i,row in enumerate(rows,1):
        require(('costs' in row)==(i>=3 and i%2==1),'wrong scene cost window')
        if i<3 or i==len(rows) and i%2:  # exclude a last unpaired sample
            continue
        run=row['runUs']-rows[i-2]['runUs']
        if i%2==0:
            control+=run
            continue
        c=row['costs']
        other=run-c['guestUs']-c['drawUs']
        require(c['calls']>0 and c['drawCalls']>0 and 0<=c['fixedCalls']<=c['drawCalls'] and
                c['guestUs']>0 and 0<=c['fixedUs']<=c['drawUs'] and other>=0,'invalid scene cost counters')
        samples+=1
        measured+=run
        for key in ('calls','drawCalls','fixedCalls','guestUs','fixedUs'):
            totals[key]+=c[key]
        totals['programmableUs']+=c['drawUs']-c['fixedUs']
        totals['hostOtherUs']+=other
    require(samples and control>0,'missing scene cost pairs')
    return dict(pairs=samples,measuredRunUs=measured,controlRunUs=control,**totals)


def check_scene_sequence(frame,count,*,timing=False):
    scene=frame['scene']
    seq=scene.get('sequence',{})
    rows=seq.get('rows',[])
    require(seq.get('endpointsOnly',False) is timing and (not timing or count>=3),'scene readback mode')
    require(len(rows)==count and 2<=count<=120 and rows[0]==scene['present'] and
            rows[0]['programs']==scene['programStats'] and seq['drainUs']>=0,'invalid scene run')
    for i,row in enumerate(rows):
        require(row['returnPC']==0x6d22f1 and row['presents']==frame['presents']-count+i+1 and
                row['draws']>0,'invalid scene sample '+str(i))
        if timing and 0<i<count-1:
            require(not {'checked','visible','colorBins','largestBin','changed'}.intersection(row),
                    'unexpected intermediate readback')
        else:
            require(row.get('checked')==640*480 and 0<row['visible']<=row['checked'] and
                    row['colorBins']>1 and row['largestBin']<640*480-1000 and
                    (row['changed'] is None if not i else int(timing)<=row['changed']<=row['checked']),
                    'invalid scene pixels '+str(i))
        require(0<=row['bytes']<=frame['loading']['io']['arrived']['bytes'] and
                0<=row['runUs']<=scene['runUs'] and 0<=row['waitUs']<=scene['waitUs'] and
                row['runUs']+row['waitUs']<=row['atUs']+2,'inconsistent scene timing')
        stats=row['programs']
        if 'submissions' in stats:
            prev_stats=rows[i-1]['programs'] if i else {}
            delta={k:stats[k]-prev_stats.get(k,0) for k in
                   ('draws','writes','bytes','submissions','uploads','uploadBytes')}
            require(0<delta['submissions']<=delta['draws'] and
                    0<=delta['uploads']<=min(delta['writes'],delta['submissions']) and
                    delta['uploadBytes']>=delta['bytes'],'inconsistent batched uploads')
        if i:
            prev=rows[i-1]
            require(row['atUs']>prev['atUs'] and all(row[k]>=prev[k] for k in ('bytes','runUs','waitUs')) and
                    row['programs']['draws']>prev['programs']['draws'] and
                    all(row['programs'][k]>=prev['programs'][k] for k in ('groups','writes','bytes','avoidedBytes')),
                    'inconsistent scene counters')


def check_new_game(result,strips,assets,*,scene=False,lists=False,through_pass=False,draw_count=0,present_scene=False,scene_frames=0,scene_timing=False):
    frame=result['menuFrame']
    count=frame.get('frames',0)
    game=frame.get('newGame',{})
    target_swaps=16 if assets else 4 if strips else 0
    if scene:
        target_swaps=frame['loading']['swaps']
        require(16<=target_swaps<1024,'unexpected scene loading swap count')
        draw=frame.get('scene',{})
        require(draw.get('returnPC')==0x6cbf2a and draw.get('primitives')==109 and
                draw.get('stride')==72 and draw.get('indexSize')==2 and draw.get('fixed')==1 and
                draw.get('retries',0)>=1 and draw.get('alphaChanges')==0 and
                draw.get('clear')==0x121b1b and 0<draw.get('prior',0)<640*480 and
                0<draw.get('changed',0)<640*480 and
                draw.get('textures')==[[0,0x31545844,64,64],[1,22,16,16],[4,22,128,128]],
                'bad scene strip '+str(draw))
        if lists:
            following=draw.get('following',[])
            require(len(following)==4 and draw['strip'] and not draw['alphaTest'] and
                    [row['alphaTest'] for row in following]==[dict(func=5,reference=100)]*2+[None,None] and
                    following[-1]['changed']>0 and any(row['changed'] for row in following[:2]),
                    'incorrect scene alpha sequence')
            previous=draw
            for i,(row,n) in enumerate(zip(following,[24,670,106,1720])):
                require(row['returnPC']==draw['returnPC'] and row['primitives']==n and
                        row['strip']==(i<3) and row['stride']==72 and row['indexSize']==2 and
                        row['fixed']==1 and row['alphaChanges']==0 and row['clear']==draw['clear'] and
                        row['retries']==int(i in (0,3)) and 0<=row['changed']<640*480 and
                        abs(row['prior']-previous['prior'])<=previous['changed'],
                        'bad scene draw '+str(row))
                previous=row
        if through_pass:
            tail=draw.get('tail',{})
            require(tail.get('draws')==38 and tail.get('primitives')==19884 and
                    tail.get('lists')==1 and tail.get('alphaDraws')==3 and
                    tail.get('alphaChanges')==0 and 0<tail.get('changed',0)<640*480 and
                    abs(tail['prior']-previous['prior'])<=previous['changed'],
                    'bad remaining scene draws '+str(tail))
        if draw_count:
            extra=draw.get('extra',{})
            programs=extra.get('programs',[])
            allow_alpha=any(row.get('alphaWrites',0)>0 for row in programs)
            require(extra.get('draws')==min(draw_count,527)-43 and
                    0<=extra.get('alphaChanges',-1)<=(extra['changed'] if allow_alpha else 0) and
                    0<=extra.get('changed',-1)<640*480 and abs(extra['prior']-tail['prior'])<=tail['changed'] and
                    all(sum(row[k] for row in programs)==extra[k] for k in ('draws','primitives')),
                    'bad extended scene draws '+str(extra))
            pair=json.loads((REPORT/'scene-pass-pair.json').read_bytes())['records']
            require(programs and all(programs[0][k]==pair[k]['sha256'] for k in ('vs','ps')),
                    'unexpected second program pair')
            if draw_count>527:
                screen=draw.get('screen',{})
                passes=screen.get('passes',[])
                require(len(passes)==min(530,draw_count)-527 and screen['width']==screen['height']==256 and
                        screen['clear']==0x121b1b and passes[0]['prior']==0 and
                        all(p['depth'] is False and p['returnPC']==0x6cbf2a and p['primitives']==2 and
                            p['stride']==20 and p['mask']==7 and p['alphaChanges']==0 and
                            p['input']==([21,640,480] if i==0 else [21,256,256]) and
                            0<p['changed']<=65536 for i,p in enumerate(passes)) and
                        screen['trailingFixed']==[dict(primitives=2,strip=True)]*2,
                        'bad screen draws '+str(screen))
            if draw_count>=531:
                back=draw.get('back',{})
                require(back.get('clear')==0xff121b1b and back['prior']==0 and back['alphaChanges']==0 and
                        back['depth'] is False and back['primitives']==2 and back['mask']==7 and
                        back['inputs']==[[21,256,256],[21,640,480]] and back['returnPC']==0x6cbf2a and
                        back['stride']==20 and 0<back['changed']<=640*480,'bad scene composite '+str(back))
            stats=draw.get('programStats')
            if draw_count>=527:
                require(isinstance(stats,dict),'missing scene upload counters')
            if stats is not None:
                require(stats['draws']==draw_count and 0<stats['groups']<=draw_count and
                        0<stats['writes']<=draw_count*2 and stats['bytes']>0 and stats['avoidedBytes']>=0,
                        'invalid scene upload counters')
        last=frame['loading']['frames'][-1]
        require(all(type(draw.get(k)) is int and last[k]<=draw[k] for k in ('runUs','waitUs')) and
                draw['runUs']+draw['waitUs']<=frame['loading']['io']['elapsedMs']*1000+502,
                'invalid scene timing')
    scene_swaps=scene_frames or int(present_scene)
    if scene_frames:
        check_scene_sequence(frame,scene_frames,timing=scene_timing)
    if present_scene:
        swap=frame['scene'].get('present',{})
        require(draw_count==531 and swap.get('returnPC')==0x6d22f1 and swap['presents']==frame['presents']-scene_swaps+1 and
                swap['checked']==640*480 and swap['visible']>0 and swap['colorBins']>1 and
                swap['largestBin']<640*480-1000 and swap['draws']>0,'invalid scene presentation')
    before_loading=count-target_swaps-scene_swaps
    require(82<=before_loading<125 and game.get('buttons')==[5,4] and game.get('replies')==[2,1]
            and game.get('cancelled') and game.get('clicks')==2 and
            game.get('entry')==0x51e6e0 and game.get('caller')==0x5a7a1c,
            'missing New Game transition')
    if target_swaps:
        loading=frame.get('loading',{})
        if assets:
            require(0<=game.get('worldFXUnavailable',-1)<=128, 'missing world FX count')
            require(loading['io']['arrived']['bytes']>0, 'no loading asset transfers')
        require(loading.get('swaps')==target_swaps and loading.get('strips',0)>=target_swaps and
                loading.get('start')+target_swaps+scene_swaps==frame['presents'] and
                loading.get('firstStrip')==[2,2,True,2,True,8], 'missing loading strip draws')
        swaps=loading.get('frames',[])
        require(len(swaps)==target_swaps and all(s['draws']>0 and s['visible']>0 and s['strips']==i
                                      for i,s in enumerate(swaps,1)), 'missing per-swap strip')
        require(0<=loading['io']['arrived']['bytes']<=result['io']['arrived']['bytes'],
                'invalid loading transfer totals')
    return count


def menu_reads(src,pages,page_size):
    # Resolve the members from the source archive, independently of the Wasm
    # trace. Each of the observed CRT reads ends on a 512-byte sector.
    from tools.image.resources import _bsa, _File
    fonts=('kingthings_regular','kingthings_shadowed','tahoma_bold_small','daedric_font','handwritten')
    members={
        'Misc':{'menus/loading_menu.xml','menus/strings.xml'} |
               {'fonts/'+name+suffix for name in fonts for suffix in ('.fnt','_0_lod_a.tex')},
        'Textures - Compressed':{'textures/menus50/stats/stat_skill_level_ribbon_'+part+'.dds'
                                 for part in ('empty','full','slider')} |
                                {'textures/menus50/loading/'+name+'.dds'
                                 for name in ('load_in_game_default','loading_background','loading_symbol')}
    }
    warm=[]
    for archive,names in members.items():
        path='Data/Oblivion - '+archive+'.bsa'
        wanted={n.replace('/','\\').encode('ascii') for n in names}
        seen=set()
        touched=set(pages[path])
        def visit(name,offset,size,compressed):
            if name not in wanted:
                return
            require(name not in seen and compressed==(archive!='Misc'),'unexpected menu member')
            seen.add(name)
            length=(size+511)//512*512
            touched.update(range(offset//page_size,(offset+length-1)//page_size+1))
            warm.append([path,length,offset])
        _bsa(_File(src,path),visit=visit)
        require(seen==wanted,'missing menu member')
        pages[path]=sorted(touched)
    return warm


def decoder_routes(routes):
    # Serve exactly the bytes checked, even if the local files change later.
    directory=Path(os.environ.get('REOBLIVION_ZSTD_DIR',ROOT.parent/'retro-gaming-site/remaple/client'))
    for name,digest in {
        'zstd.mjs':'3aa8e8b3dc2f359ba973d02e18f874b1cb647c78aad553a21143ade68bc86138',
        'zstd.wasm':'f0d53cab811262b0bdfef3e3633e5674393a3338440ba75ae846c7e27af6e004'
    }.items():
        payload=(directory/name).read_bytes()
        require(hashlib.sha256(payload).hexdigest()==digest,'unexpected decoder')
        mime='application/wasm' if name.endswith('wasm') else 'text/javascript'
        routes['/vendor/'+name]=(mime,lambda payload=payload:payload)


def packed_check(temp,wasm,image,chrome,report,routes,profile,expected):
    from tools.image.source import open_source
    from tools.pack import assets, engine
    meta=json.loads(profile)
    with open_source(image,image=True) as src:
        lock={'files':{'oblivion_default.ini':meta['file']}}
        if meta.get('archive'):
            files=json.loads((CONFIG/'inputs.lock.json').read_bytes())['files']
            counts=ARCHIVE_PAGES if meta['loadIcon'] else {'Meshes':4}
            pages={f'Data/Oblivion - {k}.bsa':n for k,n in counts.items()}
            pages.update({'Data/Oblivion.esm':1,meta['file']['path']:1})
            pages={path:list(range(n)) for path,n in pages.items()}
            if meta['facegen']:
                path='Data/Oblivion - Misc.bsa'
                member=bsa_entry(src,path,'FaceGen/si.ctl')
                require(not member['compressed'],'expected raw FaceGen data')
                start=member['offset']
                length=(member['size']+4095)//4096*4096
                data=src.read_at(path,start,length)
                require(len(data)==length,'short physical FaceGen read')
                expected.update(stop='FaceGen/si.ctl',archiveOffset=start,archiveReadBytes=length,
                                archiveSha256=hashlib.sha256(data).hexdigest())
                if meta['thread']:
                    expected.update(stop='kernel32.dll!CreateThread',threadEntry='00475D30',
                                    additionalTextures=2,uploadedBytes=8200)
                if meta['runWorker']:
                    expected.update(stop='FaceGen worker named',workerWait='0042E33F',
                                    workerPriority=-1,threadSwitches=2)
                pages[path].extend(range(start//assets.PAGE,(start+length-1)//assets.PAGE+1))
            if meta['loadShaders']:
                from tools.image.resources import sdp_ranges
                packages={k:v for k,v in files.items() if k.endswith('.sdp')}
                require(len(packages)==19,'expected complete shader catalog')
                lock['files'].update(packages)
                item=packages['data/shaders/shaderpackage002.sdp']
                pages[item['path']]=list(range((item['bytes']+assets.PAGE-1)//assets.PAGE))
                expected.update(stop='IOManager shader read',shaderBytes=item['bytes'],
                                shaderCount=sum(1 for _ in sdp_ranges(src,item['path'])),
                                shaderSha256=item['sha256'],shaderReads=3,threadSwitches=8)
            if meta['environment']:
                archive='Data/Oblivion - Textures - Compressed.bsa'
                entry=bsa_entry(src,archive,'textures/effects/windowenvironmentmap01.dds')
                require(entry['compressed'] and entry['size']==19702,'unexpected environment map')
                start=entry['offset']
                raw=src.read_at(archive,start,entry['size'])
                require(int.from_bytes(raw[:4],'little')==43832,'unexpected DDS size')
                d=zlib.decompressobj()
                dds=d.decompress(raw[4:],43833)
                require(d.eof and not d.unused_data and len(dds)==43832,'invalid DDS payload')
                expected.update(stop='d3dx9_27.dll!D3DXCreateTextureFromFileInMemory',ddsOffset=start,
                                ddsSha256=hashlib.sha256(dds).hexdigest(),ddsLevels=9,threadSwitches=14)
                length=(entry['size']+4095)//4096*4096
                pages[archive].extend(range(start//assets.PAGE,(start+length-1)//assets.PAGE+1))
                if meta['effects']:
                    # Build an independent page set from the BSA index. A member may
                    # share a page with the previous read or straddle two pages.
                    touched=set(pages[archive])
                    for name,size in [('windowenvironmentmap02',48),('eyereflection',248),
                                      ('reflection',466),('aniso',35306),('blooddecal',27165)]:
                        item=bsa_entry(src,archive,'textures/effects/'+name+'.dds')
                        require(item['compressed'] and item['size']==size,'unexpected DDS '+name)
                        p=item['offset']
                        if name=='windowenvironmentmap02':
                            require(p==start+entry['size'] and p+size<=start+length,'DDS look-ahead')
                        else:
                            rounded=(size+511)//512*512
                            touched.update(range(p//assets.PAGE,(p+rounded-1)//assets.PAGE+1))
                    pages[archive]=sorted(touched)
                    expected.update(stop='@com!IDirect3DSurface9#2.Release',textureReads=18,
                                    descriptors=30,created=13,uploads=39)
                if meta['programs']:
                    item=packages['data/shaders/shaderpackage002.sdp']
                    codes=set()
                    stages={0xfffe:0,0xffff:0}
                    for offset,size in sdp_ranges(src,item['path']):
                        data=src.read_at(item['path'],offset,size)
                        stages[int.from_bytes(data[2:4],'little')]+=1
                        codes.add(hashlib.sha256(data).digest())
                    expected.update(stop='@com!IDirect3DDevice9#106.CreatePixelShader',
                                    vs=stages[0xfffe],ps=stages[0xffff],live=expected['shaderCount']-2,
                                    released=2,translations=len(codes),modules=len(codes),
                                    hits=expected['shaderCount']-len(codes),
                                    programSha256='9faf605310c249149be8c2a2f7f6009ce0ed695d798e26d7edb68d34aed6ab4f')
                if meta['targets']:
                    expected.update(stop='@com!IDirect3DTexture9#2.Release',created=16,targets=3,targetBytes=3*640*480*4)
                if meta['diagnoseIntro']:
                    # The guest stats each movie before BinkOpen. Include real sizes
                    # in the catalog, but allow no video pages or index requests.
                    for name in ('bethesda softworks hd720p','2k games','game studios','oblivion legal'):
                        key='data/video/'+name+'.bik'
                        lock['files'][key]=files[key]
                    expected.update(stop='thread-exit',unavailableIntros=4,threadSwitches=34)
                if meta['loadingMenu']:
                    meta['menuReads']=menu_reads(src,pages,assets.PAGE)
                    expected.update(stop='@com!IDirect3DDevice9#37.SetRenderTarget',
                                    menuId=1007,created=27,uploads=94)
                if meta['lighting']:
                    expected.update(stop='@com!IDirect3DDevice9#57.SetRenderState',lightType=3)
                if meta['draws']:
                    expected.update(stop='@com!IDirect3DDevice9#82.DrawIndexedPrimitive',draws=2,geometryBytes=184)
                if meta['layers']:
                    expected.update(draws=5,geometryBytes=460)
                if meta['firstFrame']:
                    expected.update(stop='@com!IDirect3DDevice9#17.Present',draws=10,geometryBytes=2452)
                if meta['atmosphere']:
                    mesh='Data/Oblivion - Meshes.bsa'
                    item=bsa_entry(src,mesh,'meshes/sky/atmosphere.nif')
                    start=item['offset']
                    require(item==dict(offset=685478637,size=6767,compressed=True),'atmosphere member')
                    raw=src.read_at(mesh,start,8192)
                    require(hashlib.sha256(raw).hexdigest()=='ffb945c49d3be96b536fd29042ccd1ed731269ec6033322a16e289637d604c62',
                            'unexpected physical mesh reads')
                    model=zlib.decompress(raw[4:item['size']])
                    require(len(model)==int.from_bytes(raw[:4],'little')==15746 and
                            hashlib.sha256(model).hexdigest()=='426944a594733b1c948c8bf4f11fc639e6e976cc8ce4f727d64751ea967af9b0',
                            'atmosphere source')
                    meta['meshFields']=[hashlib.sha256(model[pos:pos+n]).hexdigest()
                                        for pos,n in [(473,4044),(4520,4044),(8581,5392),(13986,1752)]]
                    pages[mesh].extend(range(start//assets.PAGE,(start+8191)//assets.PAGE+1))
                    expected.update(stop='atmosphere.nif',presents=2,meshBytes=8192)
                if meta['clouds']:
                    item=bsa_entry(src,mesh,'meshes/sky/clouds.nif')
                    require(item==dict(offset=start+6767,size=19984,compressed=True),'cloud member')
                    pair=src.read_at(mesh,start,28672)
                    require(hashlib.sha256(pair).hexdigest()=='e55b5bbad389ab988cbb43904f62d3bfde9516cc0a1b9fe431b701459b024127',
                            'unexpected mesh read-ahead')
                    model=zlib.decompress(pair[6771:6767+item['size']])
                    require(len(model)==34780 and hashlib.sha256(model).hexdigest()==
                            'd38a0a2d2fc799b1837f19016fda27e560d111e4e215d9a042ca9bf75de28760','cloud source')
                    pages[mesh]=sorted(set(pages[mesh]) | set(range(start//assets.PAGE,(start+28671)//assets.PAGE+1)))
                    archive='Data/Oblivion - Textures - Compressed.bsa'
                    touched=set(pages[archive])
                    meta['cloudReads']=[]
                    for name,size in [('CloudsClear',1181087),('CloudsCloudy',1132986)]:
                        path='textures/sky/'+name+'.dds'
                        require(path.replace('/','\\').encode() in model,'missing texture reference')
                        item=bsa_entry(src,archive,path)
                        require(item['size']==size and item['compressed'],'unexpected cloud DDS')
                        p=item['offset']
                        n=(size+511)//512*512
                        touched.update(range(p//assets.PAGE,(p+n-1)//assets.PAGE+1))
                        meta['cloudReads'].append([archive,n,p])
                    pages[archive]=sorted(touched)
                    expected.update(stop='clouds.nif',meshBytes=28672,created=29,uploads=116)
                    if meta['havok']:
                        expected.update(stop='havok',registries=[94,76,76],arenaBytes=393216)
                        if meta['world']:
                            expected.update(stop='world',gridEntries=3025,buckets=111)
                            if meta['plugin']:
                                expected.update(stop='Plugins.txt',masterBytes=12288,pluginReads=2,pluginListBytes=25)
                                if meta['motion']:
                                    expected.update(stop='motion',motionKind=6,vectorBytes=32)
                                    if meta['forms']:
                                        expected.update(stop='GLOB',globals=66,inserted=60,masterEnd=40960)
            if meta['override']:
                # Pin the full page set from the separate local image test.
                runs=json.loads((CONFIG/'override-pages.json').read_bytes())
                ids=[i for start,end in runs for i in range(start,end)]
                require(len(ids)==722 and ids==sorted(set(ids)) and ids[0]==0 and ids[-1]==3774,
                        'invalid override page set')
                pages['Data/Oblivion.esm']=ids
                expected.update(stop='Check.esp',pluginReads=1,loadedGlobals=67,hasGrace=7,probeValue=123)
            if meta.get('gate'):
                lock['files'].update({k:v for k,v in files.items() if k.startswith('data/music/') and k.endswith('.mp3')})
            if meta['menuFrame']:
                expected.update(stop='Scene.Present' if meta['scenePresent'] else 'Scene.Strip' if meta['sceneStrip'] else 'Loading.Present' if meta['loadingStrips'] else 'NewGame.Start' if meta['newGame'] else 'MainMenu.Present')
            for path in pages:
                name=path.lower()
                lock['files'][name]=files[name]
        meta['assets']=assets.run(src,lock,temp/'data')
    meta['engine']=engine.build(wasm,temp/'client')
    if meta['programs']:
        pipeline=ROOT.parent/'v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js'
        script=pipeline.read_bytes()
        baseline=json.loads((REPORT/'shaders-v86-offline.json').read_bytes())
        require(hashlib.sha256(script).hexdigest()==baseline['translatorSha256'],'unverified D9WG source')
        routes['/vendor/d9wg.js']=('text/javascript',lambda:script)
        routes['/web/gpu/shaders.mjs']=('text/javascript',(ROOT/'web/gpu/shaders.mjs').read_bytes)
    routes.pop('/template')
    routes['/profile']=('application/json',lambda:json.dumps(meta).encode())
    if meta.get('gate'):
        button=b'<button>Enable audio and start the prison route</button>' if meta.get('listen') else b''
        routes['/']=('text/html',lambda:b'<!doctype html>'+button+b'<script type=module src="/tests/host/gate_audio.mjs"></script>')
    else:
        routes['/']=('text/html',lambda:PAGE.replace(b'host/worker.mjs',b'host/packed-worker.mjs'))
    for path in ['web/r2/'+name+'.mjs' for name in ('assets','client','engine','engine_cache','page_cache','zstd','transport','pacing')]+[
            'web/telemetry.mjs','tools/perf/metrics.mjs','tests/host/packed-worker.mjs']:
        routes['/'+path]=('text/javascript',(ROOT/path).read_bytes)
    for path in ('sha2.js','_md.js','_u64.js','utils.js'):
        dep=ROOT/'tools/pack/worker/node_modules/@noble/hashes'/path
        require(dep.is_file(),'install locked worker dependencies first')
        routes['/vendor/'+path]=('text/javascript',dep.read_bytes)
    decoder_routes(routes)
    ranges={}
    manifest_reads=[]
    def read_manifest(path):
        body=path.read_bytes()
        manifest_reads.append((path,len(body)))
        return body
    for root in [temp/'client',temp/'data']:
        for p in root.rglob('*'):
            if p.is_file():
                path='/'+p.relative_to(root).as_posix()
                if p.suffix=='.pack':
                    ranges[path]=p
                else:
                    routes[path]=('application/octet-stream',lambda p=p:read_manifest(p))
    if meta['restartSave']:
        from tools.accept_save_scene import verify
        result=verify(chrome,routes,ranges,meta,manifest_reads)
        result.update(wasmSha256=meta['engine']['wasmSha256'],translatorSha256=baseline['translatorSha256'])
        if report:
            name=('dialogue-streamed.json' if meta['dialogue'] else
                  'gate-streamed.json' if meta['gate'] else
                  'pickup-streamed.json' if meta['pickup'] else
                  'contact-streamed.json' if meta['contact'] else
                  'perspective-streamed.json' if meta['perspective'] else
                  'inventory-streamed.json' if meta['inventory'] else
                  'quicksave-streamed.json' if meta['quicksave'] else
                  'player-streamed.json' if meta['player'] else 'save-restart-streamed.json')
            (REPORT/name).write_text(json.dumps(result,sort_keys=True,indent=2)+'\n')
        print(json.dumps(result))
        return
    persisted=set()
    persisted_indexes=set()

    def audit(response,sizes,pages):
        result=json.loads(response)
        if meta['environment'] and 'gpu' in result:
            bc=result['gpu']['bc']
            expected['uploadedBytes']=11272+(43704 if bc else 349524)
            if meta['effects']:
                expected['uploadedBytes']+=2*64+65536+(24+2*87408 if bc else 84+2*349524)
            if meta['loadingMenu']:
                # Five font atlases and six complete BGRA menu chains.
                expected['uploadedBytes']+=(4*512*512+256*256)*4
                for w,h in [(128,32),(128,16),(8,16),(512,256),(512,512),(256,256)]:
                    expected['uploadedBytes']+=sum(4*max(1,w>>m)*max(1,h>>m) for m in range(max(w,h).bit_length()))
            if meta['clouds']:
                expected['uploadedBytes']+=2*(1398128 if bc else 5592404)
        if meta.get('raceClosed'):
            expected['created']+=3
            expected['uploads']+=18
            expected['uploadedBytes']+=6*4*(128*128+2*64*64)
            require(result.get('gpu',{}).get('verifiedCubeFaces')==18,'cube readback '+response[:512])
        require(result.get('result')==expected,'packed Worker mismatch: '+response[:512])
        if meta['menuFrame']:
            frame=result.get('menuFrame',{})
            count=frame.get('frames',0) if meta['gameplay'] else 55 if meta['options'] else 120 if meta['menuRun'] else 1
            if meta['newGame']:
                captured=meta['sceneFrames']
                if meta['raceDone']:
                    captured=frame.get('scene',{}).get('race',{}).get('closedAt' if meta['raceClosed'] else 'confirmedAt',0)
                    captured+=meta['hudFrames']
                    require(51<=captured<=meta['sceneFrames'],'race confirmation timed out')
                count=check_new_game(result,meta['loadingStrips'],meta['loadingAssets'],scene=meta['sceneStrip'],lists=meta['sceneList'],through_pass=meta['scenePass'],draw_count=meta['sceneDraws'],present_scene=meta['scenePresent'],scene_frames=captured,scene_timing=meta['sceneTiming'])
                if meta['sceneCosts']:
                    frame['scene']['costSummary']=scene_cost_summary(frame['scene']['sequence']['rows'])
                if meta['raceDone']:
                    check_race_done(frame['scene'],closed=meta['raceClosed'],hud_frames=meta['hudFrames'])
                elif meta['raceName']:
                    check_race_name(frame['scene'])
                if meta['loadingStrips']:
                    check_loading_samples(frame['loading'],runtime=True)
                    check_pending_reads(frame['loading'],frame.get('scene'))
            if meta['options']:
                opt=frame.get('options',{})
                setting=[]
                if meta['gameplay']:
                    require(155<=count<=230,'wrong gameplay frame count')
                    restored=meta['restored']
                    if meta['restartProfile']:
                        require(frame.get('revisions')==([2,3] if restored else [0,2]),'wrong profile revision')
                    require(opt.get('bGeneralSubtitles')==int(not restored) and
                            opt.get('glyphs')==([2,3] if restored else [3,2]) and
                            opt.get('gameplay')==[1,2,3,4,5,6,7,8,10],'missing Gameplay change')
                    setting=[[0x5aefb0,0x575ac0,1015,5],[0x596170,0x575ac0,1020,3],
                             [0x596170,0x575ac0,1020,10]]
                require(opt.get('returned') and opt['bound']==[2,5,6,7,8,9] and opt['openDraws']>19 and
                        opt['calls']==[[0x5af330,0x575bc1,1044,5],[0x5a8050,0x575ac0,1044,5],
                                       [0x5aee00,0x5a80ff],*setting,[0x5aefb0,0x575ac0,1015,2]],
                        'missing Options route')
            require(frame.get('frames')==count and frame['presents']-frame['first']+1==count and
                    frame['checkedTotal']==(count-(meta['sceneFrames']-2 if meta['sceneTiming'] else 0))*640*480 and frame['totalDraws']>=count and
                    frame['minVisible']>0 and frame['minBins']>1 and frame['maxBin']<640*480-1000,
                    'incomplete menu sequence')
            require(frame.get('checked')==640*480 and 0<frame['visible']<=frame['checked'] and
                    frame['bound']==list(range(2,9)) and frame['draws']>0 and frame['scissored']>0 and
                    frame['clears']>0 and frame['colorBins']>1 and frame['largestBin']<frame['checked']-1000,
                    'invalid menu frame: '+str(frame)[:300])
            # The menu picks resources at runtime. Cross-check post-ESP guest
            # read offsets against actual HTTP ranges and the packed index below.
            for path,additional in frame.pop('pages').items():
                require(path in pages and (path.endswith('.bsa') or
                        (meta['loadingStrips'] and path=='Data/Oblivion.esm')), 'unexpected menu path '+path+' '+str(additional[:8]))
                size=lock['files'][path.lower()]['bytes']
                require(additional==sorted(set(additional)) and
                        all(isinstance(i,int) and 0<=i*assets.PAGE<size for i in additional),
                        'invalid menu page')
                pages[path]=sorted(set(pages[path]).union(additional))
            frame['assetPages']={path:len(ids) for path,ids in pages.items()}
        if meta['texture']:
            require(result['gpu'].get('verifiedGuestBytes')==expected['uploadedBytes'],'missing texture readback')
        if meta['targets']:
            require(result['gpu'].get('targetSamples')==6,'missing render target readback')
        if meta['lighting']:
            require(result['gpu'].get('depthSamples')==4,'missing depth and stencil validation')
        if meta['draws']:
            require(result['gpu'].get('visibleDraws')==2 and result['gpu'].get('verifiedGeometry')==expected['geometryBytes'],
                    'missing guest draw queries or geometry readback')
        if meta['layers']:
            require(result['gpu'].get('checkedPixels',0)>=1000 and result['gpu'].get('overlayPixels',0)>=10,
                    'missing textured pixel checks')
        if meta['firstFrame']:
            require(result['gpu'].get('canvasPixels')==640*480 and result['gpu'].get('changedPixels',0)>0,
                    'missing first presentation')
        network=result['io']['arrived']['bytes']
        content=sum(n for _,_,n in sizes)
        requests=[row for row in sizes if row[0].startswith('/assets/')]
        data=[n for _,_,n in requests]
        manifests=sum(n for _,n in manifest_reads)
        archive=meta.get('archive',False)
        if archive:
            # Both the binary indexes and decompressed pages share the asset LRU.
            catalog=temp/'data'/'catalog'/(meta['assets']['catalog']+'.json')
            all_files=json.loads(catalog.read_bytes())['files']
            files=[row for row in all_files if row['path'] in pages]
            require(len(files)==len(pages),'missing requested file')
            received=[p.stem for p,_ in manifest_reads if p.parent.name=='index']
            expected_indexes={row['indexes'][i//assets.PAGES] for row in files for i in pages[row['path']]}
            extra_shards=[(row['path'],i) for row in all_files for i,k in enumerate(row['indexes'])
                          if k in received and k not in expected_indexes]
            missing_indexes=expected_indexes-persisted_indexes
            require(sorted(received)==sorted(missing_indexes),
                    f'unexpected index shards {len(received)=} {len(expected_indexes)=} '
                    f'{extra_shards=} missing={missing_indexes-set(received)} '
                    f'duplicates={len(received)-len(set(received))} report={len(response)}')
            raw=stored=index_bytes=reused=hits=0
            current=set()
            expected_ranges=[]
            indexes={k:(temp/'data'/'index'/(k+'.bin')).read_bytes() for k in expected_indexes}
            index_bytes=sum(map(len,indexes.values()))
            for row in files:
                for i in pages[row['path']]:
                    shard,local=divmod(i,assets.PAGES)
                    index=indexes[row['indexes'][shard]]
                    digest,obj,_,offset,size,decoded,group,codec=assets.RECORD.unpack_from(index,local*assets.RECORD.size)
                    identity=(digest,decoded,size,codec)
                    current.add(identity)
                    if identity in persisted:
                        reused+=size
                        hits+=1
                    else:
                        expected_ranges.append((f'/assets/{assets.GROUPS[group]}/{obj.hex()}.pack',offset,size))
                    stored+=size
                    raw+=decoded
            count=sum(map(len,pages.values()))
            if meta['restartProfile']:
                disk=result['assetDisk']
                restored=expected_indexes & persisted_indexes
                require(disk['restoredIndexes']==len(restored) and
                        disk['restoredIndexBytes']==sum(len(indexes[k]) for k in restored),
                        f'unexpected index cache hits {disk=} {len(restored)=}')
                persisted_indexes.update(expected_indexes)
                require(disk['queued']==disk['dropped']==0 and disk['restoredPages']==hits and
                        disk['restoredBytes']==reused and disk['written']==len(current-persisted)+len(missing_indexes),
                        f'unexpected disk hits or writes {disk=} {hits=} {reused=}')
                require(not meta['restored'] or hits>0,'no asset pages restored')
                persisted.update(current)
            if meta['sceneStrip']:
                disk=result['assetDisk']
                require(0<result['assetStoredBytes']<=stored+index_bytes and
                        result['assetCacheBytes']==result['assetStoredBytes']+result['assetDecodedBytes'],
                        'scene cache accounting mismatch')
                require(disk['queued']==0 and disk['written']+disk['dropped']==len(current)+len(expected_indexes)
                        and 0<=disk['droppedBytes']<=disk['dropped']*assets.PAGE and
                        disk['used']+disk['droppedBytes']==stored+index_bytes<=160*1024*1024 and
                        0<result['warmDiskBytes']<=disk['used'],f'unexpected scene cache {disk=} {stored=} {index_bytes=}')
            require(intervals(requests)==intervals(expected_ranges),'unexpected pack offsets')
            logical=sum(min(assets.PAGE,lock['files'][path.lower()]['bytes']-i*assets.PAGE)
                        for path,indexes in pages.items() for i in indexes)
            require(raw==logical and
                    0<=result['assetDecodedBytes']<=raw and
                    result['assetCacheBytes']<=64*1024*1024 and
                    (result['assetCacheBytes']==stored+index_bytes+result['assetDecodedBytes'] or
                     (meta['sceneStrip'] and stored+index_bytes>64*1024*1024)) and
                    len(data)<=count and sum(data)+reused==stored,
                    f'unexpected asset prefetch {raw=} {index_bytes=} {stored=} received={sum(data)}')
            result.update(assetRanges=len(data),assetIndexBytes=index_bytes,assetRawBytes=raw)
        else:
            require(len(data)==1,'expected one INI range')
        # The fresh Chrome profile must fetch the full engine. Reopening the
        # same origin must verify it from OPFS without a single engine range.
        engine_bytes=0 if meta['restored'] else meta['engine']['encodedBytes']
        require(content==engine_bytes+sum(data) and
                manifests+content==network,'unexpected transport totals')
        result.update(engine=meta['engine'],engineNetworkBytes=engine_bytes,assetEncodedBytes=sum(data),manifestBytes=manifests,
                      ranges=len(sizes),maxRange=max((n for _,_,n in sizes),default=0),profile='balanced')
        if meta['override']:
            result.update(masterPages=len(pages['Data/Oblivion.esm']))
        if meta['programs']:
            result.update(translatorSha256=baseline['translatorSha256'],translatorJsBytes=len(script))
        return result

    runs=[]
    def restart(response,sizes):
        runs.append(audit(response,sizes,pages.copy()))
        manifest_reads.clear()
        meta['restored']=True
        del pages[meta['file']['path']]

    response,sizes=check_browser(None,chrome,routes=routes,ranges=ranges,expected=None,
                                 timeout=720 if meta['sceneStrip'] else 240 if meta['override'] else 90,
                                 max_result_bytes=262144 if meta['sceneStrip'] else 8192 if meta['loadingStrips'] else 4096,
                                 restart=restart if meta['restartProfile'] else None)
    result=audit(response,sizes,pages if meta['archive'] else {})
    if meta['loadingStrips']:
        result['diagnosticBytes']=len(response.encode())
    if meta['restartProfile']:
        result={'first':runs[0],'reopened':result}
    if report:
        name='archive-streamed.json' if meta['archive'] else 'winmain-streamed.json'
        if meta['loadIcon']:
            name='load-icon-streamed.json'
        if meta['throughWindow']:
            name='window-streamed.json'
        if meta['devices']:
            name='devices-streamed.json'
        if meta['graphics']:
            name='graphics-streamed.json'
        if meta['display']:
            name='display-streamed.json'
        if meta['texture']:
            name='texture-streamed.json'
        if meta['renderer']:
            name='renderer-streamed.json'
        if meta['facegen']:
            name='facegen-streamed.json'
        if meta['thread']:
            name='thread-streamed.json'
        if meta['runWorker']:
            name='facegen-worker-streamed.json'
        if meta['loadShaders']:
            name='shader-package-streamed.json'
        if meta['environment']:
            name='environment-streamed.json'
        if meta['effects']:
            name='effects-streamed.json'
        if meta['programs']:
            name='programs-streamed.json'
        if meta['targets']:
            name='targets-streamed.json'
        if meta['diagnoseIntro']:
            name='intro-unavailable-streamed.json'
        if meta['loadingMenu']:
            name='loading-menu-streamed.json'
        if meta['lighting']:
            name='lighting-streamed.json'
        if meta['draws']:
            name='draws-streamed.json'
        if meta['layers']:
            name='layers-streamed.json'
        if meta['firstFrame']:
            name='first-frame-streamed.json'
        if meta['atmosphere']:
            name='atmosphere-streamed.json'
        if meta['clouds']:
            name='clouds-streamed.json'
        if meta['havok']:
            name='havok-streamed.json'
        if meta['world']:
            name='world-streamed.json'
        if meta['plugin']:
            name='plugin-streamed.json'
        if meta['motion']:
            name='motion-streamed.json'
        if meta['forms']:
            name='forms-streamed.json'
        if meta['override']:
            name='override-streamed.json'
        if meta['menuFrame']:
            name='menu-run-streamed.json' if meta['menuRun'] else 'menu-frame-streamed.json'
        if meta['options']:
            name='gameplay-streamed.json' if meta['gameplay'] else 'options-streamed.json'
        if meta['restartProfile']:
            name='profile-restart-streamed.json'
        if meta['newGame']:
            name='loading-strips-streamed.json' if meta['loadingStrips'] else 'new-game-streamed.json'
        if meta['loadingAssets']:
            name='loading-assets-streamed.json'
        if meta['sceneStrip']:
            name='scene-list-streamed.json' if meta['sceneList'] else 'scene-strip-streamed.json'
        if meta['scenePass']:
            name='scene-pass-streamed.json'
        if meta['sceneDraws']:
            name=f"scene-{meta['sceneDraws']}-streamed.json"
        if meta['scenePresent']:
            name='scene-present-streamed.json'
        if meta['sceneFrames']:
            kind='costs' if meta['sceneCosts'] else 'timing' if meta['sceneTiming'] else 'frames' if meta['sceneImmediate'] else 'batched'
            name=f"scene-{kind}-{meta['sceneFrames']}-streamed.json"
            if meta['raceDone']:
                name='race-hud-streamed.json' if meta['hudFrames'] else 'race-closed-streamed.json' if meta['raceClosed'] else 'race-done-streamed.json'
            elif meta['raceName']:
                name='race-name-streamed.json'
        (REPORT/name).write_text(json.dumps(result,sort_keys=True,indent=2)+'\n')
    print(json.dumps(result))


def check(build, image, chrome, report, packed=False, archive=False, load_icon=False, window=False,
          devices=False, graphics=False, display=False, texture=False, renderer=False, facegen=False, thread=False, facegen_worker=False,
          shader_package=False, environment=False, effects=False, programs=False, targets=False, diagnose_intro=False, loading_menu=False, lighting=False, draws=False, layers=False, first_frame=False, atmosphere=False, clouds=False, havok=False, world=False, plugin=False, motion=False, forms=False, override=False, menu_frame=False, menu_run=False, options=False, gameplay=False, restart_profile=False, new_game=False, loading_strips=False, loading_assets=False, scene_strip=False, scene_list=False, scene_pass=False, scene_draws=0, scene_present=False, scene_frames=0, scene_immediate=0, race_name=False, race_done=False, race_closed=False, scene_timing=0, race_hud=False, restart_save=False, player=False, quicksave=False, inventory=False, perspective=False, contact=False, pickup=False, gate=False, listen=False, dialogue=False, scene_costs=False):
    gate=gate or dialogue
    require(not listen or gate,'--listen requires --gate')
    require(sum((quicksave,inventory,perspective,contact,pickup,gate))<=1,'choose one player route')
    player=player or quicksave or inventory or perspective or contact or pickup or gate
    restart_save=restart_save or player
    race_hud=race_hud or restart_save
    race_closed=race_closed or race_hud
    race_done=race_done or race_closed
    require(not scene_costs or scene_timing>=4,'--scene-costs requires --scene-timing of at least 4')
    require(not scene_timing or 3<=scene_timing<=120,'expected 3 to 120 scene timing frames')
    scene_frames=70 if race_done else 24 if race_name else scene_immediate or scene_timing or scene_frames
    if scene_frames:
        require(2<=scene_frames<=120,'expected 2 to 120 scene frames')
        scene_present=True
    if scene_present:
        scene_draws=531
    require(scene_draws==0 or 44<=scene_draws<=531,'expected 44 to 531 draws through the first composite')
    scene_pass=scene_pass or bool(scene_draws)
    scene_list=scene_list or scene_pass
    scene_strip=scene_strip or scene_list
    loading_assets=loading_assets or scene_strip
    loading_strips=loading_strips or loading_assets
    new_game=new_game or loading_strips
    gameplay=gameplay or restart_profile
    options=options or gameplay
    require(not (options and menu_run),'use separate Options and menu runs')
    require(not (new_game and (options or menu_run)),'use a separate New Game run')
    menu_frame=menu_frame or menu_run or options or new_game
    override=override or menu_frame
    forms=forms or override
    motion=motion or forms
    plugin=plugin or motion
    world=world or plugin
    havok=havok or world
    clouds=clouds or havok
    atmosphere=atmosphere or clouds
    first_frame=first_frame or atmosphere
    layers=layers or first_frame
    draws=draws or layers
    lighting=lighting or draws
    loading_menu=loading_menu or lighting
    diagnose_intro=diagnose_intro or loading_menu
    targets=targets or diagnose_intro
    programs=programs or targets
    effects=effects or programs
    environment=environment or effects
    shader_package=shader_package or environment
    facegen_worker=facegen_worker or shader_package
    thread=thread or facegen_worker
    facegen=facegen or thread
    renderer=renderer or facegen
    texture=texture or renderer
    display=display or texture
    graphics=graphics or display
    load_icon=load_icon or window or devices or graphics
    archive=archive or load_icon
    wasm=build/'oblivion.wasm'
    def config(name):
        return json.loads((CONFIG/(name+'.json')).read_bytes())
    file=config('inputs.lock')['files']['oblivion_default.ini']
    layout=config('layout')
    if archive:
        require(packed,'archive checkpoint requires --packed')
        layout=json.loads((ROOT/'generated/post/initializers/initializers.json').read_bytes())['layout']
    profile=json.dumps(dict(layout=layout,imports=config('imports'),file=file,archive=archive,loadIcon=load_icon,
                            throughWindow=window,devices=devices,graphics=graphics,display=display,texture=texture,
                            renderer=renderer,facegen=facegen,thread=thread,runWorker=facegen_worker,
                            loadShaders=shader_package,environment=environment,effects=effects,programs=programs,targets=targets,
                            diagnoseIntro=diagnose_intro,loadingMenu=loading_menu,lighting=lighting,draws=draws,layers=layers,firstFrame=first_frame,atmosphere=atmosphere,clouds=clouds,havok=havok,world=world,plugin=plugin,motion=motion,forms=forms,override=override,menuFrame=menu_frame,menuRun=menu_run,options=options,gameplay=gameplay,restartProfile=restart_profile,restartSave=restart_save,player=player,quicksave=quicksave,inventory=inventory,perspective=perspective,contact=contact,pickup=pickup,gate=gate,dialogue=dialogue,listen=listen,restored=False,newGame=new_game,loadingStrips=loading_strips,loadingAssets=loading_assets,sceneStrip=scene_strip,sceneList=scene_list,scenePass=scene_pass,sceneDraws=scene_draws,scenePresent=scene_present,sceneFrames=scene_frames,sceneTiming=bool(scene_timing),sceneCosts=scene_costs,sceneImmediate=bool(scene_immediate),raceName=race_name,raceDone=race_done,raceClosed=race_closed,hudFrames=4 if race_hud else 0)).encode()
    reads=[]

    def template():
        data=read_template(image)
        reads.append(len(data))
        return data

    routes={'/':('text/html',lambda:PAGE),'/profile':('application/json',lambda:profile),
            '/template':('application/octet-stream',template)}
    paths=['web/host/'+name+'.mjs' for name in (
        'callbacks','com','d3d9','d3dx','d3dx_math','bc3','d3d_device','d3d_declaration','d3d_buffer','d3d_draw','d3d_shader','d3d_state','d3d_texture','dinput','dsound','wave','media_graph','device_state','input_events','codepage','cpu','critical','desktop','file_version','heap','locale','locals','modules','process','runtime',
        'registry','scheduler','semaphore','startup','threads','time','virtual','windows')]
    paths+=['web/vfs/'+name+'.mjs' for name in ('profile','logs','readonly','read_files','search','saves')]
    paths+=['third_party/RecompCore/web/com.mjs','third_party/RecompCore/web/wait.mjs','third_party/RecompCore/web/managed.mjs','web/gpu/texture.mjs']
    paths+=['tests/host/worker.mjs','tests/host/winmain.mjs']
    if archive:
        paths+=['tests/host/archive.mjs','web/vfs/plugins.mjs']
    if load_icon:
        paths+=['tests/host/archives.mjs']
    if devices or graphics:
        paths+=['tests/host/input_boundary.mjs']
    if graphics:
        paths+=['web/gpu/probe.mjs']
    if display:
        paths+=['web/gpu/display.mjs','web/gpu/fixed.mjs','web/gpu/programmable.mjs']
    if texture:
        paths+=['tests/host/guest_texture.mjs']
    if plugin:
        paths+=['tests/host/test_plugin.mjs']
    if forms:
        paths+=['tests/host/form_records.mjs']
    if scene_strip:
        paths+=['tests/host/scene_strip.mjs']
    if scene_frames:
        paths+=['tests/host/scene_sequence.mjs']
    if scene_costs:
        paths+=['tools/perf/scene_costs.mjs']
    if new_game:
        paths+=['tools/new_game_input.mjs']
    if race_name or race_done:
        paths+=['tools/race_input.mjs']
    if contact:
        paths+=['tools/contact_input.mjs']
    if perspective:
        paths+=['tools/perspective_input.mjs']
    if gate:
        # Both routes load gate_input, including its static checkpoint helpers.
        paths+=['tools/player_items.mjs','tools/gate_input.mjs','tools/passage_input.mjs',
                'tools/dungeon_input.mjs','tools/dialogue_input.mjs',
                'web/audio.mjs','web/music.mjs','tests/host/gate_audio.mjs']
    if inventory or pickup or gate:
        paths+=['tools/inventory_input.mjs']
    if pickup:
        paths+=['tools/player_items.mjs','tools/pickup_input.mjs']
    if player:
        paths+=['tools/player_input.mjs']
    if restart_save:
        paths+=['web/vfs/save_store.mjs','tools/save_trace.mjs','tests/host/save_scene.mjs']
    if restart_profile:
        paths+=['web/vfs/profile_store.mjs']
    if menu_frame:
        paths+=['tools/graph_fixture.mjs','tools/hud_snapshot.mjs','tools/menu_input.mjs','tests/host/menu_layers.mjs','tests/host/menu_frame.mjs']
    if diagnose_intro:
        paths+=['tools/bink_fixture.mjs']
    for name in paths:
        path=ROOT/name
        require(not path.is_symlink() and path.resolve()==path,'unexpected module path')
        routes['/'+name]=('text/javascript',path.read_bytes)
    expected=dict(entry='0040DC50',stop='FindWindowA',templateBytes=file['bytes'],waits=1,
                  handled=818569,distinct=50)
    if archive:
        expected=dict(stop='0042D211',pools=24,waits=2,folders=524,archiveBytes=262144,pluginListBytes=14)
    if load_icon:
        expected=dict(stop='LoadIconA',archives=6,archiveBytes=6316032,waits=19,pluginListBytes=14)
    if window:
        expected.update(stop='DirectInput8Create',callbacks=7,client=[320,240])
    if devices or graphics:
        expected=dict(stop='ole32.dll!CoInitialize',callbacks=2,methods=9,audioMethods=7,
                      keyboardBytes=256,keyboardBuffer=32,mouseBytes=20)
    if graphics:
        expected.update(stop='@com!IDirect3D9#16.CreateDevice',modes=6,formats=35,samples=193,flags=84,
                        present=[640,480,22,1,0,0,1,0x65000000,0,1,75,0,0,1])
    if display:
        expected.update(stop='@com!IDirect3DSurface9#12.GetDesc',desc=[22,1,1,0,0,0,640,480])
    if texture:
        expected.update(stop='@com!IDirect3DSurface9#2.Release',formatChecks=80,
                        texture=[2,1,22,1],uploadedBytes=8)
    if renderer:
        expected.update(stop='RendererInfo.txt',logBytes=732,renderPath='BSSM_SV_2_0',shaderPackage=2,
                        renderCalls=[112,56,40],stateChanges=9,transforms=[2,3])
    if packed:
        with TemporaryDirectory() as tmp:
            return packed_check(Path(tmp),wasm,image,chrome,report,routes,profile,expected)
    check_browser(wasm,chrome,routes=routes,expected=json.dumps(expected,separators=(',',':')))
    require(reads==[file['bytes']],'expected one template request')
    result=dict(worker='Chrome',wasmSha256=sha(wasm),wasmBytes=wasm.stat().st_size,
                templateRequests=len(reads),**expected)
    if report:
        (REPORT/'winmain-worker.json').write_text(json.dumps(result,sort_keys=True,indent=2)+'\n')
    print(json.dumps(result))


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path)
    cli.add_argument('--image',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--report',action='store_true')
    cli.add_argument('--listen',action='store_true',help='With --gate, open Chrome and wait for an audio unlock click on each launch')
    cli.add_argument('--packed',action='store_true')
    target=cli.add_mutually_exclusive_group()
    target.add_argument('--archive',action='store_true')
    target.add_argument('--load-icon',action='store_true')
    target.add_argument('--window',action='store_true')
    target.add_argument('--devices',action='store_true')
    target.add_argument('--graphics',action='store_true')
    target.add_argument('--display',action='store_true')
    target.add_argument('--texture',action='store_true')
    target.add_argument('--renderer',action='store_true')
    target.add_argument('--facegen',action='store_true')
    target.add_argument('--thread',action='store_true')
    target.add_argument('--facegen-worker',action='store_true')
    target.add_argument('--shader-package',action='store_true')
    target.add_argument('--environment',action='store_true')
    target.add_argument('--effects',action='store_true')
    target.add_argument('--programs',action='store_true')
    target.add_argument('--targets',action='store_true')
    target.add_argument('--diagnose-intro',action='store_true',help='Return Bink unavailable for the intro thread only in this test')
    target.add_argument('--loading-menu',action='store_true',help='Continue with unavailable Bink through LoadingMenu textures')
    target.add_argument('--lighting',action='store_true',help='Check the first guest depth clear and configured light after --loading-menu')
    target.add_argument('--draws',action='store_true',help='Verify two guest indexed draws and GPU buffer contents')
    target.add_argument('--layers',action='store_true',help='Check the first two textured layers against CPU filtering')
    target.add_argument('--first-frame',action='store_true',help='Verify original indexed geometry through the first guest Present')
    target.add_argument('--atmosphere',action='store_true',help='Load the sky mesh after the second Present')
    cli.add_argument('--scene-costs',action='store_true',help='Time synchronous Wasm and draw calls on alternate scene timing frames')
    target.add_argument('--scene-timing',type=int,default=0,help='Time 3 to 120 scene swaps, verifying pixels only at the endpoints')
    target.add_argument('--scene-immediate',type=int,default=0,help='Compare 2 to 120 scene swaps with one submission per programmable draw')
    target.add_argument('--race-hud',action='store_true',help='Verify four additional swaps with the HUD after character creation closes')
    target.add_argument('--race-closed',action='store_true',help='Enable cube textures and follow the guest until character creation is closed')
    target.add_argument('--race-done',action='store_true',help='Name the character and confirm the original Done dialog')
    target.add_argument('--race-name',action='store_true',help='Click the character name and test typing through guest input')
    target.add_argument('--scene-frames',type=int,default=0,help='Capture 2 to 120 scene swaps with deferred readback')
    target.add_argument('--scene-present',action='store_true',help='Verify the first composed scene through the original Present call')
    target.add_argument('--scene-draws',type=int,default=0,help='Verify programmable scene draws and subsequent screen passes')
    target.add_argument('--scene-pass',action='store_true',help='Verify the first 43 programmable draws before the next scene pass')
    target.add_argument('--scene-list',action='store_true',help='Verify four programmable strips and the following indexed list')
    target.add_argument('--scene-strip',action='store_true',help='Continue loading to the first programmable scene draw and verify its return')
    target.add_argument('--loading-assets',action='store_true',help='Check 16 loading swaps and asset ranges with world FX unavailable')
    target.add_argument('--loading-strips',action='store_true',help='Check four loading swaps after the New Game callback')
    target.add_argument('--new-game',action='store_true',help='Cancel and then confirm the original New Game dialog')
    target.add_argument('--dialogue',action='store_true',help='Play the first emperor conversation and verify its replies and the returning HUD')
    target.add_argument('--gate',action='store_true',help='Approach the cell gate and render the guest dialogue through Web Audio')
    target.add_argument('--pickup',action='store_true',help='Aim at the prison cup, activate it and verify transfer into inventory')
    target.add_argument('--contact',action='store_true',help='Walk into a surface, sustain contact and back away')
    target.add_argument('--perspective',action='store_true',help='Switch perspectives and return using R and then the mouse wheel')
    target.add_argument('--inventory',action='store_true',help='Open the character menu, activate Inventory and return to the HUD')
    target.add_argument('--quicksave',action='store_true',help='Use F5 after moving and verify Continue restores position and quest')
    target.add_argument('--player',action='store_true',help='Verify quest selection, turning and walking before and after restarting Chrome')
    target.add_argument('--restart-save',action='store_true',help='Write an ESS, reopen Chrome and Continue to the HUD')
    target.add_argument('--restart-profile',action='store_true',help='Reopen Chrome on the same origin and verify the saved subtitle value')
    target.add_argument('--gameplay',action='store_true',help='Change general subtitles through Gameplay and return to MainMenu')
    target.add_argument('--options',action='store_true',help='Exercise the original Options and Return handlers')
    target.add_argument('--menu-run',action='store_true',help='Check 120 consecutive menu swaps with live tile ownership')
    target.add_argument('--menu-frame',action='store_true',help='Verify the first menu color clear and swap image with the graph class unavailable')
    target.add_argument('--override',action='store_true',help='Verify an ESP override and new global after the master')
    target.add_argument('--forms',action='store_true',help='Check the complete first GLOB group against the master')
    target.add_argument('--motion',action='store_true',help='Check both rigid body velocity setters after ESP discovery')
    target.add_argument('--plugin',action='store_true',help='Discover a header-only ESP through the original game')
    target.add_argument('--world',action='store_true',help='Check bhkWorld binding, the initial world shift and grid')
    target.add_argument('--havok',action='store_true',help='Check the three Havok registries and main thread arena')
    target.add_argument('--clouds',action='store_true',help='Verify adjacent mesh reuse and both DXT5 cloud chains')
    args=cli.parse_args()
    if not args.build:
        post=any((args.archive,args.load_icon,args.window,args.devices,args.graphics,args.display,
                  args.texture,args.renderer,args.facegen,args.thread,args.facegen_worker,args.shader_package,args.environment,args.effects,args.programs,args.targets,args.diagnose_intro,args.loading_menu,args.lighting,args.draws,args.layers,args.first_frame,args.atmosphere,args.clouds,args.havok,args.world,args.plugin,args.motion,args.forms,args.override,args.menu_frame,args.menu_run,args.options,args.gameplay,args.restart_profile,args.new_game,args.loading_strips,args.loading_assets,args.scene_strip,args.scene_list,args.scene_pass,args.scene_draws,args.scene_present,args.scene_frames,args.scene_immediate,args.race_name,args.race_done,args.race_closed,args.scene_timing,args.race_hud,args.restart_save,args.player,args.quicksave,args.inventory,args.perspective,args.contact,args.pickup,args.gate,args.dialogue))
        args.build=ROOT/('build/post' if post else 'build/refined')
    check(**vars(args))
