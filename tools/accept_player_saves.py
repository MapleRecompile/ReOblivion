"""Exercise the regular Saves dialog with a disposable browser and a read-only gate fixture."""
import argparse
from pathlib import Path
import subprocess

from tools.accept_exterior import SLOTS, server_routes
from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT
from tools.image.source import open_source


def check(image,chrome):
    gate=ROOT/'build/passage-cache/01c96ad26e05d29ffed0fe21ca528b9a459d8472940339a217a77f5419a03a2b/gate/probe.sqlite'
    slots=subprocess.check_output(['node','--input-type=module','-e',SLOTS,str(gate)])
    with open_source(image,image=True) as source:
        routes=server_routes(source,[],slots,False)
        page=(ROOT/'web/play.html').read_bytes().replace(b'/web/play.mjs',b'/tests/host/player_saves.mjs')
        routes['/']=('text/html; charset=utf-8',lambda:page)
        routes['/game.wasm']=('application/wasm',(ROOT/'build/post/oblivion.wasm').read_bytes)
        routes['/web/mods/manager.css']=('text/css',(ROOT/'web/mods/manager.css').read_bytes)
        for name in ['tests/host/player_saves','tests/host/player_continue','web/play','web/play-saves','web/input',
                     'web/play-worker','web/play-metrics','web/mods/save']:
            routes['/'+name+'.mjs']=('text/javascript',(ROOT/(name+'.mjs')).read_bytes)
        driver='/web/play-worker.mjs'
        code=routes[driver][1]().decode()
        code="import {observeContinue} from '/tests/host/player_continue.mjs';\n"+code
        code=code.replace('const rt=runtime=createRuntime(w,',
            'const trial=observeContinue(w,layout,profile.saves,target); const rt=runtime=createRuntime(trial?.driver??w,')
        code=code.replace("status('Starting the game…');","trial?.attach(rt); status('Starting the game…');")
        code=code.replace('if (polls) i+=','trial?.check(); if (polls) i+=')
        routes[driver]=('text/javascript',code.encode)
        player=routes['/web/play.mjs'][1]()+b"""
worker.addEventListener('message',({data})=>{
  if (data.restoredBytes) document.body.dataset.restored=data.restoredBytes;
});"""
        routes['/web/play.mjs']=('text/javascript',lambda:player)
        check_browser(None,chrome,routes=routes,expected='restored',timeout=200)
    print('Chrome verified backup, cancel, restore, reload, original saves and Continue')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--image',type=Path,default=ROOT.parent/'retro-gaming-site/game/oblivion.img')
    args=parser.parse_args()
    check(args.image,args.chrome)
