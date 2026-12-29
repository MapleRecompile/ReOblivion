"""Measure named Worker CPU leaves on the paced short-distance exterior route."""
import argparse
import json
import os
from pathlib import Path
from unittest.mock import patch

from tools.analyze.pe import require
from tools.perf import approach,chrome_cpu,cold_spike,lock_soak,soak_cpu


def run(image,chrome,key,build,interval):
    require(type(interval) is int and 100<=interval<=2000,'invalid sampling interval')
    original=lock_soak.install

    def setup(routes,host,**options):
        soak_cpu.instrument(routes)
        original(routes,host,**options)

    def launch(browser):
        with patch.object(lock_soak,'install',setup):
            return approach.run(image,browser,key,build,cold_spike.COLD,seconds=60,preset='distance')

    data,profiles=chrome_cpu.capture(chrome,interval,launch)
    result=lock_soak.profile_report(data,profiles,interval)
    result.update(approach=data['summary']['approach'],ini=data['ini'])
    for window,profile in zip(result['windows'],profiles):
        window['otherMain']=[row[1:] for row in profile['rows'] if row[0]=='wasm'][:10]
    return result


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--chrome',type=Path,required=True)
    parser.add_argument('--from-wasm',required=True)
    parser.add_argument('--output',type=Path,required=True)
    parser.add_argument('--build',type=Path,required=True)
    parser.add_argument('--interval',type=int,default=733)
    args=parser.parse_args()
    require(not args.output.exists() and args.output.parent.is_dir(),'expected a fresh output path')
    result=run(Path(os.environ['REOBLIVION_IMAGE']),args.chrome,args.from_wasm,args.build,args.interval)
    with args.output.open('x') as out:
        out.write(json.dumps(result,separators=(',',':'))+'\n')
    for w in result['windows']:
        print(w['hits'],w['hot']['zone']['top'][:5])
