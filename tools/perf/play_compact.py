"""Run the verified compact player locally, discarding its private build on exit."""
import argparse
from contextlib import contextmanager
from functools import partial
from hashlib import sha256
import json
import os
from pathlib import Path
import signal
import subprocess
import sys
from tempfile import TemporaryDirectory

from tools.analyze.pe import ROOT, require
from tools.perf.stack_trial import build_trial
from tools.perf.zone_calls import rewrite
from tools.perf.zone_dot_single import measured, verify_visits


COMPACT='9064ff8f64550b849b0ccad666967a143da20fa37c622b22341dfb9c507728c0'
VIRTUAL='a7ac99989bec994f1d688950d1a3bceeb54474018b73bf942d6ec3dd3ff7e3fc'
STACK=ROOT/'build/fps-stack-single/candidate'


SIDECAR='e3b3d82ec38f5f4a03d183c5237bad0bb7c29ffb36ce1cc2773cb5ef64f7c0f3'


def private_scripts(session):
    from tools.perf.scalar_sidecar import prepare
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        binary=prepare(host)
        require(sha256(binary).hexdigest()==SIDECAR,'unverified scalar sidecar')
        scripts={name:(host/'web/host'/(name+'.mjs')).read_text() for name in ('runtime','startup','locals')}
    data=json.dumps(scripts).encode()
    (session/'scalar-scripts.json').write_bytes(data)
    return session.name+':'+sha256(data).hexdigest()


@contextmanager
def player_env(build=None,sidecar=False,*,virtual=False):
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    original=measured(STACK,pins['stack-single'])
    with TemporaryDirectory(dir=ROOT/'build',prefix='.compact-play-') as folder:
        if build is None:
            build=Path(folder)/'candidate'
            mode='virtual' if virtual else 'compact'
            print(f'Building {mode} single-entry Wasm for this session...',flush=True)
            options=dict(virtual=True,anchor_indices=True) if virtual else dict(compact=True)
            build_trial(build,False,partial(rewrite,direct=True,inline_shared=True,**options))
        trial=measured(build,VIRTUAL if virtual else COMPACT)
        verify_visits(original,trial)
        env=dict(os.environ,REOBLIVION_PLAY_DISPATCH=str(build.resolve()),
                 REOBLIVION_PREVIOUS_DISPATCH=str(STACK),REOBLIVION_PLAY_BATCH='1')
        env.pop('REOBLIVION_PLAY_SIDECAR',None)
        if sidecar:
            try:
                env['REOBLIVION_PLAY_SIDECAR']=private_scripts(Path(folder))
            except (OSError,ValueError,subprocess.CalledProcessError) as error:
                print(f'Scalar sidecar unavailable, keeping JS batches ({error})',file=sys.stderr,flush=True)
        yield env


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build',type=Path,help='reuse the matching standalone output directory')
    parser.add_argument('--virtual',action='store_true',help='select 59 guarded virtual calls instead of 70 direct calls')
    parser.add_argument('--sidecar',action='store_true',help='try the private Wasm scalar loop with JS fallback')
    parser.add_argument('--port',type=int,default=8937)
    parser.add_argument('--budget',choices=['economy','balanced','fast'],help='optional server-wide bandwidth budget')
    args=parser.parse_args()
    require(0<args.port<65536,'invalid loopback port')
    cmd=['node','tools/play.mjs',str(args.port)]
    if args.budget:
        cmd.append(args.budget)
    with player_env(args.build,args.sidecar,virtual=args.virtual) as env:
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
