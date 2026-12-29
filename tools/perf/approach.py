"""Pace only the exterior approach before an unpaced 1080p timing trial."""
import argparse
import json
from pathlib import Path
import os
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import ini_soak, opt_soak
from tools.perf.scalar_soak import SAVE

# Use real time. One absolute deadline per Present, never one extra delay
# per frame. Allow late frames to catch up. Do not patch any guest clock.
PACER="""function approachPacer() {
  const periodMs=50,elapsedUs=[];
  let origin;
  async function wait(n,scene) {
    if (scene===undefined || n<scene || n>scene+36) return;
    const i=n-scene;
    if (i!==elapsedUs.length) throw Error('missing approach frame');
    origin??=performance.now();
    const due=origin+i*periodMs;
    let remaining=due-performance.now();
    while (remaining>0) {
      await new Promise(resolve=>setTimeout(resolve,Math.ceil(remaining)));
      remaining=due-performance.now();
    }
    elapsedUs.push(Math.round((performance.now()-origin)*1000));
  }
  return {wait,record:{periodMs,elapsedUs}};
}
"""


def install(routes):
    def edit(path,items):
        mime,read=routes[path]
        source=read().decode()
        for old,new in items:
            require(source.count(old)==1,'unexpected approach probe '+old)
            source=source.replace(old,new)
        routes[path]=(mime,lambda:source.encode())
    edit(ini_soak.WORKER,[
        ('function gate(',PACER+'\nfunction gate('),
        ('  let waited=0;', '  const approach=approachPacer();\n  let waited=0;'),
        ('    wait(ms) {waited+=ms;}', '''    paceApproach:frame=>approach.wait(frame,firstScene),
    wait(ms) {waited+=ms;}'''),
        ('return {before,after,origin,entry,menus,leg,firstScene,',
         'return {before,after,origin,entry,menus,leg,firstScene,approach:approach.record,')])
    edit(SAVE,[('        lastYield=performance.now();', '''        if (swapped) await exterior.paceApproach(trace.sceneSwaps-player.quest.controlsAt);
        lastYield=performance.now();''')])


def verify(game):
    record=game['approach']
    step=game['movement']
    start=game['firstScene']
    times=record['elapsedUs']
    period=record['periodMs']
    require(period==50 and step['down']==start+8 and step['up']==start+32 and step['polls']==24
            and step['end']==start+52,'unexpected paced movement')
    require(len(times)==37 and all(type(t) is int and t>=i*50000 for i,t in enumerate(times))
            and all(a<=b for a,b in zip(times,times[1:])),'invalid approach timing')
    return dict(first=start,last=start+36,settleFrames=step['end']-start-36,
                keyWindowMs=(times[32]-times[8])/1000,
                maxLateMs=max(t-i*50000 for i,t in enumerate(times))/1000)


def run(image,chrome,key,build,digest,*,seconds,preset):
    base=opt_soak.instrument
    def paced(routes):
        base(routes)
        install(routes)
    with patch.object(opt_soak,'instrument',paced):
        data=opt_soak.run(image,chrome,key,build,digest,seconds=seconds,preset=preset)
    data['summary']['approach']=verify(data['reload'])
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--sha256',required=True)
    cli.add_argument('--seconds',type=int,choices=(60,120),default=120)
    cli.add_argument('--preset',choices=ini_soak.PRESETS,default='control')
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256,
             seconds=args.seconds,preset=args.preset)
    with args.output.open('x') as file:
        file.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['approach'],data['summary']['frames']['all'])
