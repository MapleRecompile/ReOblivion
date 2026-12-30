"""Verify menu changes through the playable Worker and a genuine Chrome restart."""
import argparse
import json
import os
from pathlib import Path

from tools.accept_exterior import server_routes
from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, REPORT, require
from tools.image.source import open_source
from tools.passage_cache import digest


def instrument(routes,batch=False):
    for name in ['web/play','web/play-worker','web/play-metrics','web/input','tests/host/play_settings']:
        routes['/'+name+'.mjs']=('text/javascript',(ROOT/(name+'.mjs')).read_bytes)
    routes['/']=('text/html; charset=utf-8',(ROOT/'web/play.html').read_bytes)
    driver='/web/play-worker.mjs'
    source=routes[driver][1]().decode()
    for before,after in [
        ('  const soundProfile={','  const trial=settingsTrial(w,layout,settings,target);\n  const soundProfile={'),
        ('emit:audio=>postMessage','emit:audio=>{trial.voice(audio);return postMessage'),
        ('[audio.pcm.buffer]:[]),','[audio.pcm.buffer]:[]);},'),
        ('createRuntime(w,{layout','createRuntime(trial.driver,{layout'),
        ('  for (let i=0;;i++) {','  trial.observe(rt);\n  for (let i=0;;i++) {')]:
        require(source.count(before)==1,'player probe hook changed')
        source=source.replace(before,after)
    if batch:
        config=json.loads(routes['/profile'][1]())
        config['batchPoll']=True
        routes['/profile']=('application/json',lambda:json.dumps(config).encode())
        routes['/web/play-poll.mjs']=('text/javascript',(ROOT/'web/play-poll.mjs').read_bytes)
        require(source.count('  trial.observe(rt);')==1,'missing player batch probe')
        source=source.replace('  trial.observe(rt);',"""  if (!polls) throw Error('missing player batch mode');
  let batchCalls=0,batchTurns=0;
  const next=polls.next;
  polls.next=i=>{
    const event=next(i);
    batchCalls++;
    batchTurns+=polls.count;
    return event;
  };
  trial.observe(rt,()=>({batchCalls,batchTurns}));""")
    source="import {settingsTrial} from '/tests/host/play_settings.mjs';\n"+source
    routes[driver]=('text/javascript',source.encode)
    player='/web/play.mjs'
    body=routes[player][1]()+b"""
let finished=false;
function complete(data) {
  if (finished) return;
  finished=true;
  worker.terminate();
  fetch('/result',{method:'POST',body:JSON.stringify(data)});
}
worker.addEventListener('error',e=>complete({error:e.message}));
worker.addEventListener('message',({data})=>{
  if (data.settingsResult) complete(data.settingsResult);
  else if (data.error || data.settingsError) complete(data);
});
"""
    routes[player]=('text/javascript',lambda:body)


def validate(raw,restored):
    row=json.loads(raw)
    require(not (row.get('error') or row.get('settingsError')),raw[:800])
    require(row['restored'] is restored and row['revision']==(2 if restored else 0) and
            row['savedRevision']==(3 if restored else 2) and
            row['bGeneralSubtitles']==int(not restored) and row['plays']>0 and
            row['glyphs']==([2,3] if restored else [3,2]) and
            len(row['calls'])==7 and 155<=row['frames']<=230,'wrong profile after restart')
    return row


def check(image,chrome,batch=False,options=False,build=ROOT/'build/post'):
    wasm=build/'oblivion.wasm'
    sha=digest(wasm)
    require(sha==json.loads((wasm.parent/'objects.json').read_bytes())['wasm']['sha256'],'stale Wasm')
    report=dict(mode='Chrome, playable Worker, temporary local profile, 1024x768, WebGPU',wasmSha256=sha)
    with open_source(image,image=True) as source:
        routes=server_routes(source,[],b'',False)
        del routes['/checkpoint']
        routes['/game.wasm']=('application/wasm',wasm.read_bytes)
        instrument(routes,batch)
        if options:
            routes['/tests/host/play_settings.mjs']=('text/javascript',(ROOT/'tests/host/play_options.mjs').read_bytes)
            report['mode']='Chrome, playable Worker, temporary local profile, 1024x768 to 800x600 and 640x480, WebGPU'
        def result(raw,restored):
            if not options:
                return validate(raw,restored)
            row=json.loads(raw)
            require(row.get('restored') is restored and row['checked']>=40 and row['revision']>0,raw[:800])
            if restored:
                require(row['revision']==report['first']['revision'],'profile changed during restart')
            else:
                require(row['dialogs']>0,'missing Video dialogs')
            return row
        def restart(raw,_):
            report['first']=result(raw,False)
        raw,_=check_browser(None,chrome,routes=routes,expected=None,timeout=240 if options else 180,restart=restart,autoplay=True)
    report['reopened']=result(raw,True)
    require(sha==digest(wasm),'changed settings build')
    if batch:
        for row in (report['first'],report['reopened']):
            require(row['batchTurns']>row['batchCalls']>0,'expected active scalar batching')
    return report


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',required=True,type=Path)
    parser.add_argument('--report',action='store_true')
    parser.add_argument('--batch',action='store_true',help='enable adaptive scalar polling')
    parser.add_argument('--options',action='store_true',help='exercise all four Options pages')
    parser.add_argument('--build',type=Path,default=ROOT/'build/post')
    args=parser.parse_args()
    report=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.batch,args.options,args.build)
    if args.report:
        name='play-settings-batch-restart-local.json' if args.batch else 'play-settings-restart-local.json'
        if args.options: name=name.replace('settings','options')
        (REPORT/name).write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))
