"""Drive a private sewer Continue through the original exit menu in Chrome."""
import argparse
import base64
import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from tools.accept_probe import check_browser
from tools.accept_save_scene import check_reads
from tools.analyze.pe import CONFIG, ROOT, REPORT, require
from tools.image.source import open_source
from tools.pack.assets import selected, PAGE
from tools.passage_cache import dungeon_checkpoint, digest
from tools.trace_escape import escape_path
from tools.trace_exterior import transition, movement

PAGE_HTML=b'<!DOCTYPE html><script type=module src="/tests/host/exterior_audio.mjs"></script>'
SLOTS="""import {DatabaseSync} from 'node:sqlite';
import {deserialize} from 'node:v8';
const db=new DatabaseSync(process.argv[1],{readOnly:true});
const rows=db.prepare('SELECT data FROM slots ORDER BY revision').all().map(({data})=>deserialize(data));
for (const row of rows) for (const part of [row.latest,row.previous])
  if (part) part.bytes=Buffer.from(part.bytes).toString('base64');
db.close();
process.stdout.write(JSON.stringify(rows));"""


def server_routes(source,path,checkpoint,preview):
    lock=json.loads((CONFIG/'inputs.lock.json').read_bytes())
    files=list(selected(source,lock))
    layout=json.loads((ROOT/'generated/post/initializers/initializers.json').read_bytes())['layout']
    profile=json.dumps(dict(layout=layout,imports=json.loads((CONFIG/'imports.json').read_bytes()),
                            files=[item for _,item in files],path=path,preview=preview)).encode()
    routes={'/':('text/html',lambda:PAGE_HTML),'/profile':('application/json',lambda:profile),
            '/checkpoint':('application/json',lambda:checkpoint),
            '/vendor/d9wg.js':('text/javascript',(ROOT.parent/'v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js').read_bytes)}
    modules=[*ROOT.glob('web/host/*.mjs'),*ROOT.glob('web/vfs/*.mjs'),*ROOT.glob('web/gpu/*.mjs')]
    for folder,names in [('web','audio music play-assets telemetry'),('third_party/RecompCore/web','managed com wait'),
                         ('tests/host','save_scene scene_sequence test_plugin exterior_worker exterior_audio'),
                         ('tools','graph_fixture bink_fixture hud_snapshot new_game_input race_input menu_input save_trace '
                                  'player_input gate_input escape_input passage_input player_items dungeon_input '
                                  'inventory_input dialogue_input perf/metrics')]:
        modules.extend(ROOT/folder/(name+'.mjs') for name in names.split())
    for module in modules:
        require(module.resolve()==module and module.is_file(),'invalid module '+str(module))
        routes['/'+module.relative_to(ROOT).as_posix()]=('text/javascript',module.read_bytes)
    for i,(name,item) in enumerate(files):
        for offset in range(0,item['bytes'],PAGE):
            routes[f'/asset/{i}/{offset//PAGE}']=('application/octet-stream',
                lambda n=name,p=offset:source.read_at(n,p,PAGE))
    return routes


def check(image,chrome,key,preview=False):
    wasm=ROOT/'build/post/oblivion.wasm'
    sha=digest(wasm)
    require(sha==json.loads((wasm.parent/'objects.json').read_bytes())['wasm']['sha256'],'stale Wasm')
    with TemporaryDirectory() as tmp:
        info=dungeon_checkpoint(ROOT/'build/passage-cache',tmp,key,gate=True)
        checkpoint=subprocess.check_output(['node','--input-type=module','-e',SLOTS,str(Path(tmp)/'probe.sqlite')])
    path=escape_path(image)
    with open_source(image,image=True) as source:
        routes=server_routes(source,path,checkpoint,preview)
        raw,_=check_browser(wasm,chrome,routes=routes,expected=None,timeout=600,autoplay=True,
                            progress=lambda *a:print('scene',*a,flush=True),max_result_bytes=2500000)
    data=json.loads(raw)
    require('error' not in data,raw[:1700])
    if preview:
        (ROOT/'build/exterior-preview.png').write_bytes(base64.b64decode(data.pop('preview'),validate=True))
    require(digest(wasm)==sha,'build changed during capture')
    return verify(data,sha,info['build'])


def check_images(data,step):
    origin=data['origin']
    ticks=[1,origin+100,origin+step['down'],origin+step['up'],origin+step['end']]
    images=data['images']
    require(data['frames']==ticks[-1] and [r['frame'] for r in images]==ticks and
            all(r['checked']==640*480 and r['visible'] and r['colorBins']>1 and r['largestBin']<640*480-1000 and r['programs']>0 and
                r['returnPC']==0x6d22f1 for r in images) and
            all(r['changed']>0 for r in images[2:]),'missing or unchanged exterior WebGPU image')
    intervals=data['intervals']
    require(len(intervals)==step['end']-step['down']==44 and all(type(t) is int and t>0 for t in intervals),
            'missing exterior Present intervals')
    return dict(intervals=len(intervals),meanMs=round(sum(intervals)/len(intervals)/1000,3),
                fps=round(1e6*len(intervals)/sum(intervals),2),within60=sum(t<=1e6/60 for t in intervals))


def check_audio(data):
    clock,music=data['clock'],data['music']
    require(clock['state']=='running' and clock['seconds']>0 and clock['rate']>0 and
            music['packets']>1 and music['runs'] and music['decoded']>0 and music['nonzero']>0 and
            music['peak']>0 and music['underruns']==0,'missing or starved real-time music')
    require(any(e['frames']==119906 and e['rate']==44100 and e['channels']==2
                for e in data['plays']),'missing gate review sound')


def check_rotation(data,checkpoint):
    old,new=checkpoint['saveDigests'],data['digests']
    require(all(old[s]==new[s] for s in ('quicksave.ess','quicksave.bak')) and
            new['autosave.bak']==old['autosave.ess'] and new['autosave.ess'] not in old.values(),
            'wrong autosave rotation on IndexedDB reopen')
    events=data['saveIO']['events']
    writes=[e for e in events if e['op']=='WriteFile']
    require(writes and len(writes)==data['saveIO']['writes'] and writes[0].get('tes4Signature') and
            all(not e['quick'] and e['result']==1 and e['bytes']==e['requested'] and
                e['handle']==writes[0]['handle'] for e in writes) and
            max(e['at']+e['bytes'] for e in writes)==data['sizes']['autosave.ess'] and
            any(e['op']=='CloseHandle' and e['handle']==writes[0]['handle'] and e['result']==1
                for e in events[events.index(writes[-1])+1:]),'incomplete exit autosave')


def check_phases(phases,ticks,intervals,received):
    total=0
    for name,first,last in zip(('loading','scene','settle','walk'),ticks,ticks[1:]):
        p=phases[name]
        require(first==p['first']<p['last']==last and p['ms']>0 and
                0<=p['waitMs']<=p['ms']+1 and p['bytes']>=0,'invalid exterior phase '+name)
        total+=p['bytes']
    require(total<=received and abs(phases['walk']['ms']-sum(intervals)/1000)<1,'inconsistent exterior samples')


def verify(data,sha,checkpoint):
    route=transition(data['leg'])
    hud=route.get('exteriorHUD')
    require(hud and hud==data['leg']['hud'] and data['entry']==0x45ea00 and
            data['before']==[4,13] and data['after']==[5,13] and 1004 in data['menus'] and 1007 not in data['menus'],
            'missing sewer checkpoint or exterior HUD')
    step=movement(data['leg']['exterior'],hud)
    timing=check_images(data,step)
    check_audio(data)
    size=next(int(r['bytes'],0) for r in checkpoint['slots'] if r['quick'])
    quick=[e for e in data['saveIO']['events'] if e['quick']]
    read=check_reads(dict(events=quick,writes=sum(e['op']=='WriteFile' for e in quick)),data['opens'],size,True)
    require(hud<data['firstScene']==step['down']-8,'movement before exterior rendering')
    check_rotation(data,checkpoint)
    check_phases(data['phases'],[route['review']['click'],hud,data['firstScene'],step['down'],step['end']],
                 data['intervals'],data['assets']['received'])
    return dict(mode='Chrome WebGPU, private ESS, muted real-time Web Audio, local image, 1.0.228',
                wasmSha256=sha,sourceWasm=checkpoint['wasmSha256'],**route,movement=step,quickBytes=read,
                timing=timing,
                **{k:v for k,v in data.items() if k not in ('leg','saveIO','opens')})


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',required=True)
    parser.add_argument('--chrome',required=True)
    parser.add_argument('--preview',action='store_true')
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    result=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.preview)
    if args.report:
        (REPORT/'exterior-chrome-local.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps({k:result[k] for k in ('timing','phases','music','movement')}))
