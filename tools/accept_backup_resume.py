"""Restore private local ESS copies via the manager, restart Chrome and Continue to Tamriel."""
import argparse
import json
import math
import os
from pathlib import Path
import re
import secrets
import subprocess
from tempfile import TemporaryDirectory

from tools.accept_exterior import SLOTS, server_routes, verify
from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT, REPORT, require
from tools.image.source import open_source
from tools.passage_cache import digest, dungeon_checkpoint
from tools.trace_escape import escape_path
from tools.trace_passage import number


PAGE=b'''<!DOCTYPE html><meta charset="utf-8"><main></main><script type=module>
try {const {prepare}=await import('/tests/host/backup_resume.mjs');await prepare();}
catch(error) {await fetch('/result',{method:'POST',body:JSON.stringify({error:String(error)})});}
</script>'''


def validate_preparation(trial,checkpoint,nonce):
    packet,files=trial['packet'],trial['expected']
    profile=packet['profile']
    require(profile['id']==profile['saveNamespace']=='target-'+nonce and
            profile['packagesLowToHigh']==['mod-check'] and
            profile['pluginsEarlyToLate']==['Oblivion.esm','Check.esp'] and
            re.fullmatch('[a-f0-9]{64}',packet['fingerprint']),'wrong target selection')
    sizes={('quicksave.ess' if s['quick'] else 'autosave.ess'):number(s['bytes']) for s in checkpoint['slots']}
    require(set(files)==set(sizes)=={'quicksave.ess','autosave.ess'} and
            all(f['sha256']==checkpoint['saveDigests'][name] and f['size']==sizes[name] for name,f in files.items())
            and files['quicksave.ess']['modifiedMs']>files['autosave.ess']['modifiedMs'],
            'restored files do not match the private checkpoint')


def restore_state(data,checkpoint):
    # Node records large FormIDs in hexadecimal. Browser telemetry uses integers.
    def normalize(value):
        if isinstance(value,dict):
            return {k:normalize(v) for k,v in value.items()}
        if isinstance(value,list):
            return [normalize(v) for v in value]
        return number(value) if isinstance(value,str) and value.startswith('0x') else value
    expected=normalize(checkpoint['escape']['save']['samples'][0])
    states=data['restoredSamples']
    require([s['n'] for s in states]==[0,25,100] and expected['id']==0x272f2 and expected['back']==0x28f3e and
            expected['cg']==88 and expected['mq']==84 and expected['active']==0x1e724 and
            expected['next']==20 and expected['amulet']['count']==1,'invalid sewer gate evidence')
    fields=('id','back','mq','cg','kills','stages','active','next','completed','items','key','amulet','sign','profession')
    errors=[]
    for state in states:
        errors.append(math.dist(state['player'],expected['player']))
        require(errors[-1]<2 and 1004 in state['menus'] and not {1001,1007,1008,1009,1011}.intersection(state['menus'])
                and all(state[k]==expected[k] for k in fields),'restored player state differs from F5 sample')
    return dict(samples=[s['n'] for s in states],cell=hex(state['id']),maxPositionError=round(max(errors),5),
                kills=state['kills'],mq=state['mq'],cg=state['cg'],next=state['next'],amulet=state['amulet']['count'],
                sign=hex(state['sign']),profession=hex(state['profession']),itemsMatched=len(state['items']))


def check(image,chrome,key):
    wasm=ROOT/'build/post/oblivion.wasm'
    sha=digest(wasm)
    require(sha==json.loads((wasm.parent/'objects.json').read_bytes())['wasm']['sha256'],'stale Wasm')
    with TemporaryDirectory() as tmp:
        info=dungeon_checkpoint(ROOT/'build/passage-cache',tmp,key,gate=True)
        slots=subprocess.check_output(['node','--input-type=module','-e',SLOTS,str(Path(tmp)/'probe.sqlite')])
    checkpoint=info['build']
    nonce=secrets.token_hex(8)
    path=escape_path(image)
    with open_source(image,image=True) as source:
        routes=server_routes(source,path,slots,False)
        game=routes['/']
        config=json.loads(routes['/profile'][1]())
        config['restoreNonce']=nonce
        routes['/profile']=('application/json',lambda:json.dumps(config).encode())
        routes['/']=('text/html',lambda:PAGE)
        for module in [ROOT/'tests/host/backup_resume.mjs',*ROOT.glob('web/mods/*.mjs')]:
            require(module.resolve()==module and module.is_file(),'invalid test module')
            routes['/'+module.relative_to(ROOT).as_posix()]=('text/javascript',module.read_bytes)
        for name in ['sha2.js','_md.js','_u64.js','utils.js']:
            dep=ROOT/'tools/pack/worker/node_modules/@noble/hashes'/name
            routes['/vendor/'+name]=('text/javascript',dep.read_bytes)

        def reboot(raw,_):
            trial=json.loads(raw)
            require('error' not in trial,raw[:600])
            validate_preparation(trial,checkpoint,nonce)
            del routes['/checkpoint']
            del config['restoreNonce']
            config['restoreTrial']=dict(nonce=nonce,**trial)
            routes['/']=game
            print('Verified both restored ESS. Restarting Chrome without checkpoint route.',flush=True)

        raw,_=check_browser(wasm,chrome,routes=routes,expected=None,timeout=480,autoplay=True,
                            restart=reboot,progress=lambda *args:print('scene',*args,flush=True),
                            max_result_bytes=2500000)
    data=json.loads(raw)
    require('error' not in data,raw[:1600])
    require(digest(wasm)==sha and digest(ROOT/'build/passage-cache'/key/'gate/probe.sqlite')==info['database'],
            'build or source checkpoint changed during capture')
    result=verify(data,sha,checkpoint,restored_ess=True)
    state=restore_state(data,checkpoint)
    return dict(mode='Manager ESS restore, Chrome restart with no checkpoint route, original Continue and sewer exit',
                sourceWasm=key,wasmSha256=sha,browser=result['browser'],plugins=['Oblivion.esm','Check.esp'],
                quickBytes=result['quickBytes'],restored=state,entry=hex(result['entry']),
                before=result['before'],after=result['after'],sizes=result['sizes'],
                unchangedQuick=True,restoredAutoBecameBackup=True,sourceDatabaseUnchanged=True,
                exitReview=result['review'],arrived=result['arrived'],exteriorHUD=result['exteriorHUD'],
                movement=result['movement'],images=[{k:r[k] for k in ('frame','checked','programs')} for r in result['images']],
                frames=result['frames'],music=result['music'],clock=result['clock'])


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--from-wasm',required=True)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--report',action='store_true')
    args=parser.parse_args()
    result=check(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm)
    if args.report:
        (REPORT/'mod-backup-continue-local.json').write_text(json.dumps(result,indent=2)+'\n')
    print(json.dumps(result))
