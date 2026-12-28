"""Run the verified compact player locally, discarding its private build on exit."""
import argparse
from contextlib import contextmanager
from functools import partial
import json
import os
from pathlib import Path
import signal
import subprocess
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.perf.stack_trial import build_trial
from tools.perf.zone_calls import rewrite
from tools.perf.zone_dot_single import measured, verify_visits


COMPACT='9064ff8f64550b849b0ccad666967a143da20fa37c622b22341dfb9c507728c0'
STACK=ROOT/'build/fps-stack-single/candidate'


@contextmanager
def player_env(build=None):
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    original=measured(STACK,pins['stack-single'])
    with TemporaryDirectory(dir=ROOT/'build',prefix='.compact-play-') as folder:
        if build is None:
            build=Path(folder)/'candidate'
            print('Building compact single-entry Wasm for this session...',flush=True)
            build_trial(build,False,partial(rewrite,direct=True,compact=True,inline_shared=True))
        trial=measured(build,COMPACT)
        verify_visits(original,trial)
        yield dict(os.environ,REOBLIVION_PLAY_DISPATCH=str(build.resolve()),
                   REOBLIVION_PREVIOUS_DISPATCH=str(STACK),REOBLIVION_PLAY_BATCH='1')


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build',type=Path,help='reuse a matching --compact --inline-shared output directory')
    parser.add_argument('--port',type=int,default=8937)
    parser.add_argument('--budget',choices=['economy','balanced','fast'],help='optional server-wide bandwidth budget')
    args=parser.parse_args()
    require(0<args.port<65536,'invalid loopback port')
    cmd=['node','tools/play.mjs',str(args.port)]
    if args.budget:
        cmd.append(args.budget)
    with player_env(args.build) as env:
        print(f'Compressed engine + three-page I/O: http://127.0.0.1:{args.port}/#balanced-engine-io3',flush=True)
        return subprocess.run(cmd,env=env,cwd=ROOT).returncode


if __name__=='__main__':
    def interrupt(*_):
        raise KeyboardInterrupt
    signal.signal(signal.SIGTERM,interrupt)
    try:
        raise SystemExit(main())
    except KeyboardInterrupt:
        raise SystemExit(130)
