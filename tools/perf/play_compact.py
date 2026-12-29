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
LOOKUP='e498f94dc7f19fadcf580524590ca15c69c878b5b924a77c8ea2a52406c13c11'
SETTERS='3bf9e7ce585665e3156d59610e007e82ce55ac9bfbc80da93fe90417a2ae89fd'
STACK=ROOT/'build/fps-stack-single/candidate'


SIDECAR='e3b3d82ec38f5f4a03d183c5237bad0bb7c29ffb36ce1cc2773cb5ef64f7c0f3'


def add_modes(parser):
    parser.add_argument('--continuous',action='store_true',
                        help='try Wasm scalar batches even during low-hit windows (implies --sidecar)')
    mode=parser.add_mutually_exclusive_group()
    mode.add_argument('--virtual',action='store_true',help='select 59 guarded virtual calls instead of 70 direct calls')
    mode.add_argument('--setters',action='store_true',help='use the lookup engine with guarded setter loops')
    mode.add_argument('--lookup',action='store_true',help='guard whole lookup passes before the virtual calls')


def engine_hash(virtual,lookup,setters=False):
    require(sum(map(bool,(virtual,lookup,setters)))<=1,'select a single player variant')
    if setters:
        return SETTERS
    return LOOKUP if lookup else VIRTUAL if virtual else COMPACT


def continuous_runtime(code):
    marker='sidecarActive:!!candidate,'
    require(code.count(marker)==1,'unknown sidecar activation')
    return code.replace(marker,marker+'continuousBatch:!!candidate,')


def helper_for(*,constants=False,math=False):
    if math:
        from tools.perf.math_batch import prepare, DIGEST as expected
    elif constants:
        from tools.perf.constant_batch import prepare, DIGEST as expected
    else:
        from tools.perf.scalar_sidecar import prepare
        expected=SIDECAR
    return prepare,expected


def private_scripts(session,continuous=False,*,constants=False,math=False):
    prepare,expected=helper_for(constants=constants,math=math)
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        binary=prepare(host)
        require(sha256(binary).hexdigest()==expected,'unverified scalar sidecar')
        scripts={name:(host/'web/host'/(name+'.mjs')).read_text() for name in ('runtime','startup','locals')}
    if continuous or constants or math:
        scripts['runtime']=continuous_runtime(scripts['runtime'])
    data=json.dumps(scripts).encode()
    (session/'scalar-scripts.json').write_bytes(data)
    return session.name+':'+sha256(data).hexdigest()


@contextmanager
def player_env(build=None,sidecar=False,*,virtual=False,lookup=False,setters=False,continuous=False,constants=False,math=False):
    digest=engine_hash(virtual,lookup,setters)
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    original=measured(STACK,pins['stack-single'])
    with TemporaryDirectory(dir=ROOT/'build',prefix='.compact-play-') as folder:
        if build is None:
            build=Path(folder)/'candidate'
            mode='setters' if setters else 'lookup' if lookup else 'virtual' if virtual else 'compact'
            print(f'Building {mode} single-entry Wasm for this session...',flush=True)
            if setters:
                from tools.perf.virtual_setter import rewrite as generate
            elif lookup:
                from tools.perf.virtual_lookup import rewrite as generate
            else:
                options=dict(virtual=True,anchor_indices=True) if virtual else dict(compact=True)
                generate=partial(rewrite,direct=True,inline_shared=True,**options)
            build_trial(build,False,generate)
        trial=measured(build,digest)
        verify_visits(original,trial)
        env=dict(os.environ,REOBLIVION_PLAY_DISPATCH=str(build.resolve()),
                 REOBLIVION_PREVIOUS_DISPATCH=str(STACK),REOBLIVION_PLAY_BATCH='1')
        env.pop('REOBLIVION_PLAY_SIDECAR',None)
        if sidecar or continuous or constants or math:
            try:
                env['REOBLIVION_PLAY_SIDECAR']=private_scripts(Path(folder),continuous,constants=constants,math=math)
            except (OSError,ValueError,subprocess.CalledProcessError) as error:
                print(f'Scalar sidecar unavailable, keeping JS batches ({error})',file=sys.stderr,flush=True)
        yield env


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build',type=Path,help='reuse the matching standalone output directory')
    add_modes(parser)
    parser.add_argument('--math',action='store_true',
                        help='batch eight D3DX math methods too (implies --constants)')
    parser.add_argument('--constants',action='store_true',
                        help='batch validated VS/PS constant writes (implies --continuous)')
    parser.add_argument('--sidecar',action='store_true',help='try the private Wasm scalar loop with JS fallback')
    parser.add_argument('--port',type=int,default=8937)
    parser.add_argument('--budget',choices=['economy','balanced','fast'],help='optional server-wide bandwidth budget')
    args=parser.parse_args()
    require(0<args.port<65536,'invalid loopback port')
    cmd=['node','tools/play.mjs',str(args.port)]
    if args.budget:
        cmd.append(args.budget)
    with player_env(args.build,args.sidecar,virtual=args.virtual,lookup=args.lookup,setters=args.setters,
                    continuous=args.continuous,constants=args.constants,math=args.math) as env:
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
