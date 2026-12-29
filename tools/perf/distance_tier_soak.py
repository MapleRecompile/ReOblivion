"""Run the second-tier A/B under the same settings as the distance CPU recording."""
import argparse
import json
import os
from pathlib import Path

from tools.analyze.pe import require
from tools.perf import approach,ini_soak,lock_cache,lock_soak,plane_soak,tier_soak
from tools.perf.scalar_soak import SOAK


def install(routes,host):
    lock_soak.install(routes,host)
    ini_soak.install(routes,'distance',async_music=True)
    approach.install(routes)
    mime,read=routes[SOAK]
    code=read().decode()
    switch='rt.lockBatch(trial.enabled());'
    for old,new in [
        ('  driver.run=w.run;',"""  driver.run=w.run;
  const counts=()=>[0,1,2].map(i=>w.tier_count(i)>>>0);
  let tier=[counts()];"""),
        ('    enabled:()=>run,','    select:()=>w.tier_select(+run),'),
        ('      run=kernels[pattern[++index%pattern.length]];',
         '      tier.push(counts());\n      run=kernels[pattern[++index%pattern.length]];'),
        ('const result={pattern,rows};','const result={pattern,rows,tier};\n      tier=[tier.at(-1)];'),
        ('if (swapped) '+switch,'if (swapped) trial.select();'),
        (switch,'rt.lockBatch(true);\n  trial.select();')]:
        require(code.count(old)==1,'invalid distance tier hook '+old)
        code=code.replace(old,new)
    routes[SOAK]=(mime,lambda:code.encode())


def verify(data):
    game=data['reload']
    rows=game['soak']
    lock_soak.check_preset(data['ini'],'distance')
    result=lock_soak.verify(rows,timing=True)
    result.update(tier_soak.verify(rows),approach=approach.verify(game))
    return result


def run(image,chrome,key,build,digest):
    data=plane_soak.inline_run(image,chrome,key,build,digest,'distance tier',install,module=lock_cache)
    ini_soak.record(data,'distance',async_music=True)
    data['summary'].update(verify(data))
    data.update(preset='distance',mergeModes='on',lockModes='on',tierModes=dict(A='off',B='on'))
    return data


if __name__=='__main__':
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--build',type=Path,required=True)
    cli.add_argument('--output',type=Path,required=True)
    cli.add_argument('--chrome',type=Path,required=True)
    cli.add_argument('--from-wasm',required=True)
    cli.add_argument('--sha256',required=True)
    args=cli.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'fresh output required')
    data=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.sha256)
    with args.output.open('x') as f:
        f.write(json.dumps(data,separators=(',',':'))+'\n')
    print(data['summary']['tier'])
