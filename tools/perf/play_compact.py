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
SCAN='ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d'
SCAN_PREFIX='0231a680462f0bbc417694362e892c68c2d6613a8da39eca7841d386b84e5afe'
WATCH_PAIR='efd842b8df80b46d48d4c710383620fca9d4e2e85332bb7f848f69acfa4b8200'
LEAN_WATCH_PAIR='94a192e9c511c2139fdfeaf47571a40af97da519c71db7e13f61183268a04a80'
ZERO_STOS='1956dce27cc8f7e9f6bf803548cf185cc021a1c2b848c2c6dbe2daa6b30fe842'
ZERO_STOS_DRIVER='b499669b28b13782e21b1e9221f9625299a07a08cc90f198dae3fc1fc74ae0c2'
PLANES='3f73b7b18a8fae92ed0e44f93c4fb5559bbc0a6626249050164ee667733aaaf5'
PLANE_PREFIX='fe65b777d3b1ffdcfe45ceb500eebac6c5385af9f54ec9a14bf6a9473c5a92b4'
STACK=ROOT/'build/fps-stack-single/candidate'


SIDECAR='e3b3d82ec38f5f4a03d183c5237bad0bb7c29ffb36ce1cc2773cb5ef64f7c0f3'


def add_modes(parser,*,allow_scan=False):
    parser.add_argument('--continuous',action='store_true',
                        help='try Wasm scalar batches even during low-hit windows (implies --sidecar)')
    mode=parser.add_mutually_exclusive_group()
    if allow_scan:
        parser.add_argument('--reduced-lighting',action='store_true',
                            help='disable canopy shadows, specular and water depth for this session')
        parser.add_argument('--background-pathing',action='store_true',
                            help='try native background path searches for this session (may affect NPC timing)')
        graphics=parser.add_mutually_exclusive_group()
        graphics.add_argument('--reduced-graphics',action='store_true',
                              help='disable tall grass and water reflections, cap object fade at 3 for this session')
        graphics.add_argument('--short-distance',action='store_true',
                              help='disable tall grass, water reflections, distant buildings and trees, '
                                   'cap object fade at 1 for this session')
        parser.add_argument('--cold-spike',action='store_true',
                            help='add cold paths to --scan, --states, --inline-math or --lock-cache')
        fills=parser.add_mutually_exclusive_group()
        fills.add_argument('--combined-transform',action='store_true',
                           help='add guarded geometry composition to the six combined paths')
        fills.add_argument('--combined',action='store_true',
                           help='use the six guarded fast paths together (implies --cold-spike)')
        fills.add_argument('--bitmap-wrappers',action='store_true',
                           help='combine two constant-key bitmap lookups on absent bits (implies --cold-spike)')
        fills.add_argument('--watch-pair',action='store_true',
                           help='load adjacent watch and dirty controls together (implies --cold-spike)')
        fills.add_argument('--frontier',action='store_true',
                           help='batch bounded ordered-list scans (implies --cold-spike)')
        fills.add_argument('--zero-stos',action='store_true',
                            help='use guarded REP STOSD zero fills (implies --cold-spike)')
        parser.add_argument('--lean-engine',action='store_true',
                            help='strip a private copy of the --scan, --states, --inline-math or --lock-cache engine')
        parser.add_argument('--list-miss',action='store_true',
                            help='fold failed list comparisons in the --store-pair build')
        parser.add_argument('--object-chain',action='store_true',
                            help='batch guarded object queries in the --list-miss build')
        parser.add_argument('--store-pair',action='store_true',
                            help='pair adjacent store guard checks in the private --combined-transform --lean-engine build')
        parser.add_argument('--merge-passes',action='store_true',
                            help='submit compatible WebGPU render passes together')
        parser.add_argument('--async-music',action='store_true',
                            help='start music asynchronously during play')
        parser.add_argument('--shared-music',action='store_true',
                            help='enable isolated shared music pages (implies --music-timer and --music-resume)')
        parser.add_argument('--music-timer',action='store_true',
                            help='allow early wakeups on buffered refills (implies --music-resume)')
        parser.add_argument('--music-resume',action='store_true',
                            help='restore normal task priority once a music page completes')
        mode.add_argument('--lock-cache',action='store_true',
                          help='cache four critical sections in the Wasm helper (implies --inline-math)')
        mode.add_argument('--planes',action='store_true',
                          help='merge bounded frustum plane loops (implies --inline-math)')
        mode.add_argument('--inline-math',action='store_true',
                          help='perform six D3DX transforms in the state sidecar (implies --states)')
        mode.add_argument('--states',action='store_true',
                          help='also batch five synchronous D3D9 setters (implies --scan)')
        mode.add_argument('--scan',action='store_true',
                          help='select the lookup engine with paired reference scans (implies --math)')
    mode.add_argument('--virtual',action='store_true',help='select 59 guarded virtual calls instead of 70 direct calls')
    mode.add_argument('--setters',action='store_true',help='use the lookup engine with guarded setter loops')
    mode.add_argument('--lookup',action='store_true',help='guard whole lookup passes before the virtual calls')


def engine_hash(virtual,lookup,setters=False,scan=False,*,planes=False,lean_engine=False,cold_spike=False,
                zero_stos=False,frontier=False,watch_pair=False,bitmap_wrappers=False,combined=False,combined_transform=False,
                store_pair=False,list_miss=False,object_chain=False):
    require(not object_chain or list_miss,'--object-chain requires --list-miss')
    require(not list_miss or store_pair,'--list-miss requires --store-pair')
    require(not store_pair or (combined_transform and lean_engine),
            '--store-pair requires --combined-transform and --lean-engine')
    scan=scan or planes
    require(sum(map(bool,(virtual,lookup,setters,scan)))<=1,'select a single player variant')
    if combined_transform:
        from tools.perf.compose_cold import COMBINED_TRANSFORM,LEAN_COMBINED_TRANSFORM
        require(scan and not (planes or zero_stos or frontier or watch_pair or bitmap_wrappers or combined),
                '--combined-transform requires a compatible scan engine')
        if object_chain:
            from tools.perf.object_list import LEAN
            return LEAN
        if list_miss:
            from tools.perf.list_miss import LEAN
            return LEAN
        if store_pair:
            from tools.perf.store_release import LEAN
            return LEAN
        return LEAN_COMBINED_TRANSFORM if lean_engine else COMBINED_TRANSFORM
    if combined:
        from tools.perf.combined import INLINE,LEAN_INLINE
        require(scan and not (planes or zero_stos or frontier or watch_pair or bitmap_wrappers),
                '--combined requires a compatible scan engine')
        return LEAN_INLINE if lean_engine else INLINE
    if bitmap_wrappers:
        from tools.perf.bitmap_wrappers import BITMAP,LEAN_BITMAP
        require(scan and not (planes or zero_stos or frontier or watch_pair),
                '--bitmap-wrappers requires a compatible scan engine')
        return LEAN_BITMAP if lean_engine else BITMAP
    if watch_pair:
        require(scan and not (planes or zero_stos or frontier),'--watch-pair requires a compatible scan engine')
        return LEAN_WATCH_PAIR if lean_engine else WATCH_PAIR
    if frontier:
        from tools.perf.frontier import FRONTIER,LEAN_FRONTIER
        require(scan and not (planes or zero_stos),'--frontier requires a compatible scan engine')
        return LEAN_FRONTIER if lean_engine else FRONTIER
    if cold_spike or zero_stos:
        option='--zero-stos' if zero_stos else '--cold-spike'
        require(scan and not planes,f'{option} requires --scan, --states, --inline-math or --lock-cache')
        if lean_engine:
            from tools.perf.lean_engine import LEAN_COLD,LEAN_ZERO_STOS
            return LEAN_ZERO_STOS if zero_stos else LEAN_COLD
        from tools.perf.cold_spike import COLD
        return ZERO_STOS if zero_stos else COLD
    if lean_engine:
        require(scan and not planes,'--lean-engine requires --scan, --states, --inline-math or --lock-cache')
        from tools.perf.lean_engine import LEAN
        return LEAN
    if scan:
        return PLANES if planes else SCAN
    if setters:
        return SETTERS
    return LOOKUP if lookup else VIRTUAL if virtual else COMPACT


def continuous_runtime(code):
    marker='sidecarActive:!!candidate,'
    require(code.count(marker)==1,'unknown sidecar activation')
    return code.replace(marker,marker+'continuousBatch:!!candidate,')


def helper_for(*,constants=False,math=False,scan=False,states=False,inline=False,lock_cache=False):
    if lock_cache:
        from tools.perf.lock_cache import prepare, DIGEST as expected
    elif inline:
        from tools.perf.inline_math import prepare, DIGEST as expected
    elif states:
        from tools.perf.state_batch import prepare, DIGEST as expected
    elif scan:
        from tools.perf.reference_batch import prepare, DIGEST as expected
    elif math:
        from tools.perf.math_batch import prepare, DIGEST as expected
    elif constants:
        from tools.perf.constant_batch import prepare, DIGEST as expected
    else:
        from tools.perf.scalar_sidecar import prepare
        expected=SIDECAR
    return prepare,expected


def private_scripts(session,continuous=False,*,constants=False,math=False,scan=False,states=False,
                    inline=False,planes=False,lock_cache=False):
    require(not (planes and lock_cache),'select a single player variant')
    inline=inline or planes or lock_cache
    states=states or inline
    scan=scan or states
    prepare,expected=helper_for(constants=constants,math=math,scan=scan,states=states,inline=inline,lock_cache=lock_cache)
    with TemporaryDirectory() as folder:
        host=Path(folder).resolve()
        binary=prepare(host)
        require(sha256(binary).hexdigest()==expected,'unverified scalar sidecar')
        scripts={name:(host/'web/host'/(name+'.mjs')).read_text() for name in ('runtime','startup','locals')}
        if lock_cache:
            scripts['critical']=(host/'web/host/critical.mjs').read_text()
            require(scripts['critical'].count('function lockProvider(module)')==1,'unknown lock provider')
    if scan:
        marker='mathBatch(true);'
        require(scripts['runtime'].count(marker)==1,'unknown math activation')
        activate='\n    scanBatch(true);'
        if states:
            require(scripts['runtime'].count('function stateBatch(on)')==1,'unknown state activation')
            activate+='\n    stateBatch(true);'
        if inline:
            require(scripts['runtime'].count('function inlineMathBatch(on)')==1,'unknown inline activation')
            activate+='\n    inlineMathBatch(true);'
        if lock_cache:
            require(scripts['runtime'].count('function lockBatch(on)')==1,'unknown lock activation')
            activate+='\n    lockBatch(true);'
        if planes:
            activate+='\n    w.plane_select(1);'
        scripts['runtime']=scripts['runtime'].replace(marker,marker+activate)
    if continuous or constants or math or scan:
        scripts['runtime']=continuous_runtime(scripts['runtime'])
    data=json.dumps(scripts).encode()
    (session/'scalar-scripts.json').write_bytes(data)
    return session.name+':'+sha256(data).hexdigest()


def scan_objects(trial,*,planes=False,cold_spike=False,zero_stos=False,frontier=False,watch_pair=False,bitmap_wrappers=False,combined=False,combined_transform=False,list_miss=False,object_chain=False):
    require(not object_chain or list_miss,'--object-chain requires --list-miss')
    require(not list_miss or combined_transform,'list prefix requires seven paths')
    # The scan helper is the single object linked after libc. Keep the
    # ordinary stack-single checks on every other translation unit.
    require(sum(map(bool,(frontier,zero_stos,watch_pair,bitmap_wrappers,combined,combined_transform)))<=1,'select a single player variant')
    require(('watchPair' in trial)==watch_pair,'unexpected watch pair record')
    if watch_pair:
        from tools.perf.cold_spike import COLD
        info=trial['watchPair']
        require(isinstance(info,dict) and info.get('baseline')==COLD and info.get('sites')==606063 and
                info.get('functions')==240460 and info.get('savedBytes')==6099604,'unexpected watch pair layout')
    cold_spike=cold_spike or zero_stos or frontier or watch_pair or bitmap_wrappers or combined or combined_transform
    objects=trial.get('objects')
    prefix=PLANE_PREFIX if planes else SCAN_PREFIX
    if cold_spike:
        from tools.perf.cold_spike import COLD_DRIVER,COLD_PREFIX
        require(not planes,'select a single player variant')
        prefix=COLD_PREFIX
        if list_miss:
            from tools.perf.list_miss import PREFIX
            prefix=PREFIX
        if frontier:
            from tools.perf.frontier import FRONTIER_PREFIX
            prefix=FRONTIER_PREFIX
    require(trial.get('latePrefix') is True and isinstance(objects,list) and objects
            and all(isinstance(obj,dict) for obj in objects)
            and objects[-1].get('source')=='prefix.cpp' and objects[-1].get('sha256')==prefix
            and not any(obj.get('source')=='prefix.cpp' for obj in objects[:-1]),'unexpected scan prefix')
    if cold_spike:
        drivers=[obj.get('sha256') for obj in objects if obj.get('source')=='driver.cpp']
        expected=ZERO_STOS_DRIVER if zero_stos else COLD_DRIVER
        if bitmap_wrappers:
            from tools.perf.bitmap_wrappers import BITMAP_DRIVER
            expected=BITMAP_DRIVER
        if combined:
            from tools.perf.combined import COMBINED,COMBINED_DRIVER,INLINE_DRIVER
            # The earlier full build is retained for offline stream comparisons.
            expected=COMBINED_DRIVER if trial.get('wasm',{}).get('sha256')==COMBINED else INLINE_DRIVER
        if object_chain:
            from tools.perf.object_list import DRIVER
            expected=DRIVER
        elif combined_transform:
            from tools.perf.compose_cold import COMBINED_TRANSFORM_DRIVER
            expected=COMBINED_TRANSFORM_DRIVER
        require(drivers==[expected],'unexpected cold spike driver')
    return dict(trial,objects=objects[:-1])


@contextmanager
def player_env(build=None,sidecar=False,*,virtual=False,lookup=False,setters=False,scan=False,
               continuous=False,constants=False,math=False,states=False,inline=False,planes=False,
               lock_cache=False,merge_passes=False,async_music=False,music_resume=False,music_timer=False,shared_music=False,lean_engine=False,cold_spike=False,
               zero_stos=False,frontier=False,watch_pair=False,bitmap_wrappers=False,combined=False,combined_transform=False,
               store_pair=False,list_miss=False,object_chain=False,reduced_graphics=False,short_distance=False,
               background_pathing=False,reduced_lighting=False):
    require(not (reduced_graphics and short_distance),'select a single graphics preset')
    require(not (planes and lock_cache),'select a single player variant')
    inline=inline or planes or lock_cache
    scan=scan or states or inline
    cold_spike=cold_spike or zero_stos or frontier or watch_pair or bitmap_wrappers or combined or combined_transform
    variant=dict(planes=planes,cold_spike=cold_spike,zero_stos=zero_stos,frontier=frontier,watch_pair=watch_pair,
                 bitmap_wrappers=bitmap_wrappers,combined=combined,combined_transform=combined_transform)
    expected=engine_hash(virtual,lookup,setters,scan,lean_engine=lean_engine,store_pair=store_pair,list_miss=list_miss,object_chain=object_chain,**variant)
    # Reused builds must be the original full engine before any private post-link step.
    digest=engine_hash(virtual,lookup,setters,scan,**variant) if lean_engine else expected
    if list_miss:
        if object_chain:
            from tools.perf.object_list import FULL
            variant['object_chain']=True
        else:
            from tools.perf.list_miss import FULL
        digest=FULL
        variant['list_miss']=True
    pins=json.loads(Path(__file__).with_name('dispatch_builds.json').read_bytes())
    original=measured(STACK,pins['stack-single'])
    with TemporaryDirectory(dir=ROOT/'build',prefix='.compact-play-') as folder:
        if build is None:
            build=Path(folder)/'candidate'
            mode=('object-chain' if object_chain else 'list-miss' if list_miss else 'combined-transform' if combined_transform else 'combined' if combined else 'bitmap-wrappers' if bitmap_wrappers else 'frontier' if frontier else 'zero-stos' if zero_stos else 'cold-spike' if cold_spike else 'planes' if planes else 'scan' if scan else
                  'setters' if setters else 'lookup' if lookup else 'virtual' if virtual else 'compact')
            print(f'Building {mode} single-entry Wasm for this session...',flush=True)
            if planes:
                from tools.perf.plane_engine import rewrite as clip
                generate=partial(clip,late=True)
            elif object_chain:
                from tools.perf.object_list import rewrite as generate
            elif list_miss:
                from tools.perf.list_miss import rewrite as generate
            elif combined_transform:
                from tools.perf.compose_cold import rewrite as compose
                generate=partial(compose,combined_transform=True)
            elif combined:
                from tools.perf.combined import rewrite as combine_paths
                generate=partial(combine_paths,inline=True)
            elif bitmap_wrappers:
                from tools.perf.bitmap_wrappers import rewrite as generate
            elif frontier:
                from tools.perf.frontier import rewrite as generate
            elif zero_stos:
                from tools.perf.zero_stos import rewrite as generate
            elif cold_spike:
                from tools.perf.cold_spike import rewrite as generate
            elif scan:
                from tools.perf.reference_engine import rewrite as generate
            elif setters:
                from tools.perf.virtual_setter import rewrite as generate
            elif lookup:
                from tools.perf.virtual_lookup import rewrite as generate
            else:
                options=dict(virtual=True,anchor_indices=True) if virtual else dict(compact=True)
                generate=partial(rewrite,direct=True,inline_shared=True,**options)
            if scan:
                build_trial(build,True,generate,late_prefix=True)
            else:
                build_trial(build,False,generate)
        if watch_pair:
            from tools.perf.cold_spike import COLD
            base=measured(build,COLD)
            verify_visits(original,scan_objects(base,cold_spike=True))
            output=Path(folder)/'watch'
            subprocess.run(['node',str(Path(__file__).with_name('watch_pair.mjs')),str(build),str(output)],
                           stdout=subprocess.DEVNULL,check=True)
            build=output
        trial=measured(build,digest)
        if cold_spike:
            require('postLink' not in trial and trial.get('wasm')==dict(path='oblivion.wasm',sha256=digest),
                    'expected original cold spike build')
        verify_visits(original,scan_objects(trial,**variant) if scan else trial)
        parent=build if store_pair else None
        if lean_engine:
            output=Path(folder)/'lean'
            if store_pair:
                from tools.perf.store_release import release
                if object_chain:
                    release(build,output,list_miss=True,object_chain=True)
                elif list_miss:
                    release(build,output,list_miss=True)
                else:
                    release(build,output)
            else:
                from tools.perf.lean_engine import strip_build
                strip_build(build,output)
            measured(output,expected)
            build=output
        env=dict(os.environ,REOBLIVION_PLAY_DISPATCH=str(build.resolve()),
                 REOBLIVION_PREVIOUS_DISPATCH=str(STACK),REOBLIVION_PLAY_BATCH='1')
        env.pop('REOBLIVION_ENGINE_PARENT',None)
        if parent is not None:
            env['REOBLIVION_ENGINE_PARENT']=str(parent.resolve())
        env.pop('REOBLIVION_PLAY_REDUCED_GRAPHICS',None)
        env.pop('REOBLIVION_PLAY_SHORT_DISTANCE',None)
        env.pop('REOBLIVION_PLAY_BACKGROUND_PATHING',None)
        env.pop('REOBLIVION_PLAY_REDUCED_LIGHTING',None)
        if reduced_lighting:
            env['REOBLIVION_PLAY_REDUCED_LIGHTING']='1'
        if background_pathing:
            env['REOBLIVION_PLAY_BACKGROUND_PATHING']='1'
        if reduced_graphics or short_distance:
            env['REOBLIVION_PLAY_REDUCED_GRAPHICS']='1'
        if short_distance:
            env['REOBLIVION_PLAY_SHORT_DISTANCE']='1'
        env.pop('REOBLIVION_PLAY_MERGE_PASSES',None)
        if merge_passes:
            env['REOBLIVION_PLAY_MERGE_PASSES']='1'
        env.pop('REOBLIVION_PLAY_SHARED_MUSIC',None)
        if shared_music:
            env['REOBLIVION_PLAY_SHARED_MUSIC']='1'
            music_timer=True
        env.pop('REOBLIVION_PLAY_MUSIC_RESUME',None)
        env.pop('REOBLIVION_PLAY_MUSIC_TIMER',None)
        if music_timer:
            env['REOBLIVION_PLAY_MUSIC_TIMER']='1'
        if music_resume or music_timer:
            env['REOBLIVION_PLAY_MUSIC_RESUME']='1'
        env.pop('REOBLIVION_PLAY_ASYNC_MUSIC',None)
        if async_music:
            env['REOBLIVION_PLAY_ASYNC_MUSIC']='1'
        env.pop('REOBLIVION_PLAY_SIDECAR',None)
        env.pop('REOBLIVION_PLAY_LOCK_CACHE',None)
        if sidecar or continuous or constants or math or scan:
            try:
                env['REOBLIVION_PLAY_SIDECAR']=private_scripts(
                    Path(folder),continuous,constants=constants,math=math,scan=scan,states=states,
                    inline=inline,planes=planes,lock_cache=lock_cache)
                if lock_cache:
                    env['REOBLIVION_PLAY_LOCK_CACHE']='1'
            except (OSError,ValueError,subprocess.CalledProcessError) as error:
                print(f'Scalar sidecar unavailable, keeping JS batches ({error})',file=sys.stderr,flush=True)
        yield env


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build',type=Path,help='reuse the matching standalone output directory')
    add_modes(parser,allow_scan=True)
    parser.add_argument('--math',action='store_true',
                        help='batch eight D3DX math methods too (implies --constants)')
    parser.add_argument('--constants',action='store_true',
                        help='batch validated VS/PS constant writes (implies --continuous)')
    parser.add_argument('--sidecar',action='store_true',help='try the private Wasm scalar loop with JS fallback')
    parser.add_argument('--port',type=int,default=8937)
    # Keep existing launch commands valid without re-enabling their bandwidth cap.
    profiles=['economy','balanced','balanced-audio','fast']
    parser.add_argument('--budget',choices=profiles,help=argparse.SUPPRESS)
    parser.add_argument('--simulate-budget',choices=profiles,help='bandwidth simulation for transport tests only')
    args=parser.parse_args()
    require(0<args.port<65536,'invalid loopback port')
    cmd=['node','tools/play.mjs',str(args.port)]
    if args.simulate_budget:
        cmd.extend(['--simulate-budget',args.simulate_budget])
    elif args.budget:
        print('Ignoring legacy --budget. Player downloads are unrestricted.',file=sys.stderr)
    with player_env(args.build,args.sidecar,virtual=args.virtual,lookup=args.lookup,setters=args.setters,scan=args.scan,states=args.states,
                    inline=args.inline_math,planes=args.planes,continuous=args.continuous,constants=args.constants,
                    math=args.math,lock_cache=args.lock_cache,merge_passes=args.merge_passes,async_music=args.async_music,
                    music_resume=args.music_resume,music_timer=args.music_timer,shared_music=args.shared_music,
                    lean_engine=args.lean_engine,cold_spike=args.cold_spike,
                    zero_stos=args.zero_stos,frontier=args.frontier,watch_pair=args.watch_pair,
                    bitmap_wrappers=args.bitmap_wrappers,combined=args.combined,combined_transform=args.combined_transform,store_pair=args.store_pair,list_miss=args.list_miss,object_chain=args.object_chain,
                    reduced_graphics=args.reduced_graphics,short_distance=args.short_distance,
                    background_pathing=args.background_pathing,reduced_lighting=args.reduced_lighting) as env:
        profile=args.simulate_budget or 'unlimited'
        suffix='-packed' if env.get('REOBLIVION_PACKS') else ''
        print(f'Compressed engine + three-page I/O: http://127.0.0.1:{args.port}/#{profile}-engine-io3{suffix}',flush=True)
        return subprocess.run(cmd,env=env,cwd=ROOT).returncode


if __name__=='__main__':
    def interrupt(*_):
        raise KeyboardInterrupt
    signal.signal(signal.SIGTERM,interrupt)
    try:
        raise SystemExit(main())
    except KeyboardInterrupt:
        raise SystemExit(130)
