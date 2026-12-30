"""Smoke-test the opt-in compact launcher on a fresh, disposable loopback port."""
import argparse
import hashlib
from http.client import HTTPConnection
import json
import os
from pathlib import Path
import shutil
import signal
import socket
import subprocess
import sys
from tempfile import TemporaryDirectory
from time import monotonic

from tools.analyze.pe import ROOT, require
from tools.perf.play_compact import add_modes, engine_hash, helper_for


# Use the served runtime with its own initialization, without calling
# scanBatch(true) from the test. A successful hit proves the opt-in is live.
SCAN_PROBE="""import assert from 'node:assert/strict';
import {fixture} from './tools/perf/scalar_batch.mjs';
const setup=await fixture(process.env.REOBLIVION_SCALAR_BATCH,process.env.REOBLIVION_SCALAR_BUILD);
const {rt,w,regs,put}=await setup(true);
assert.ok(rt.sidecarActive && rt.continuousBatch);
assert.equal(rt.scanCount(),0);
const base=0x20000,array=base+128,a=base+512,b=a+20,sp=base+2048;
w.enter(0x934459);
regs.set([3,0x44,0x29,base,sp,array,a,0]);
put(base+16,array);put(sp+16,0);put(sp+20,2);
put(array,a);put(array+4,b);
for(const p of [a,b]) {put(p+4,3);put(p+8,0);}
const progress={};
assert.equal(rt.pollBatch(3,65536,progress).handled,true);
assert.equal(progress.count,3);
assert.equal(rt.scanCount(),1);
assert.equal(regs[8],0x934463);
assert.equal(rt.view.getUint32(a+4,true),3);
assert.equal(rt.view.getUint32(b+4,true),4);
"""


STATE_PROBE="""import assert from 'node:assert/strict';
import {fixture} from './tools/perf/scalar_batch.mjs';
import {deviceFixture} from './tests/perf/batch_device.mjs';
const setup=await fixture(process.env.REOBLIVION_SCALAR_BATCH,process.env.REOBLIVION_SCALAR_BUILD);
const ctx=await setup(true);
const {dev,stack}=deviceFixture(ctx,{locked:true});
stack([dev(57,7,0),dev(69,2,8,34)]);
const progress={};
ctx.rt.pollBatch(2,65536,progress);
assert.equal(progress.count,2);
assert.equal(ctx.rt.stateCount(),2);
assert.equal(ctx.rt.drawSnapshot().sampler.get(2*64+8),34);
"""


INLINE_PROBE="""import assert from 'node:assert/strict';
import {fixture} from './tools/perf/scalar_batch.mjs';
const setup=await fixture(process.env.REOBLIVION_SCALAR_BATCH,process.env.REOBLIVION_SCALAR_BUILD);
const {rt,prepare,put}=await setup(true);
const src=0x12003,dst=src+128;
put(src+16,0x7fc01234);
prepare([['D3DXMatrixTranspose',dst,src]]);
const progress={};
rt.pollBatch(1,65536,progress);
assert.equal(rt.inlineMathCount(),1);
assert.equal(rt.mathCount(),1);
assert.equal(rt.view.getUint32(dst+4,true),0x7fc01234);
"""


# A fresh lock enters through JS once. Its release and the next pair must
# be Wasm hits without the probe enabling lockBatch itself.
LOCK_PROBE="""import assert from 'node:assert/strict';
import {fixture,lock,ret} from './tools/perf/scalar_batch.mjs';
const setup=await fixture(process.env.REOBLIVION_SCALAR_BATCH,process.env.REOBLIVION_SCALAR_BUILD);
const {rt,call,prepare,regs}=await setup(true);
assert.equal(rt.lockCount(),0);
call('InitializeCriticalSection',lock);
const enter=['EnterCriticalSection',lock],leave=['LeaveCriticalSection',lock];
const {top}=prepare([enter,leave,enter,leave]);
const progress={};
assert.equal(rt.pollBatch(4,65536,progress).handled,true);
assert.equal(progress.count,4);
assert.equal(rt.lockCount(),3);
assert.equal(regs[4],top);
assert.equal(regs[8],ret);
assert.deepEqual([4,8,12].map(i=>rt.view.getUint32(lock+i,true)),[0xffffffff,0,0]);
const {calls}=rt.stats();
for(const [name] of [enter,leave]) assert.equal(calls['kernel32.dll!'+name],2);
"""


# The launcher must enable the engine itself. Do not call plane_select in
# this probe: the same scan also completes on an unmodified, disabled engine.
PLANE_PROBE="""import assert from 'node:assert/strict';
import {fixture} from './tools/perf/scalar_batch.mjs';
import {planeInputs,base,entry,flag,accept} from './tools/perf/plane_inputs.mjs';
const setup=await fixture(process.env.REOBLIVION_SCALAR_BATCH,process.env.REOBLIVION_SCALAR_BUILD);
const {rt,w,cpu}=await setup(true);
const page=rt.guest.subarray(base,base+2048);
const r=new Uint32Array(w.memory.buffer,w.regs(),16);
const fields=new DataView(w.memory.buffer,w.regs(),w.cpu_bytes());
const init=planeInputs(()=>w.enter(entry),cpu,page,r,fields,rt.view);
init({mask:63,mode:'clear'});
const before=w.plane_count()>>>0;
// Six enabled planes clear their bits in five blocks each, then bridge and CMP.
assert.equal(w.run(32),0);
assert.equal(w.last(),0x70895f);
assert.equal(w.pc(),accept);
assert.equal(rt.view.getUint32(base+128+140,true),flag);
assert.equal(w.plane_count()>>>0,(before+1)>>>0);
"""


# Reuse the mock device from the display tests. Pass the actual verified
# worker options to the served implementation without toggling it by hand.
GPU_PROBE="""
test('compact worker submission order',async t=>{
  const {mergePasses}=PROFILE_OPTIONS;
  const {events,target,draw}=await fixture(t,WORKER_OPTIONS);
  await draw();
  assert.equal(target.clear(7,0,1,0),0);
  await draw();
  assert.equal(target.present(),0);
  assert.deepEqual(events,EXPECTED_SUBMISSIONS);
  assert.equal(target.programStats().draws,2);
  target.close();
});
"""


def check_isolation(response,path,shared_music):
    for name,value in (('Cross-Origin-Opener-Policy','same-origin'),
                       ('Cross-Origin-Embedder-Policy','require-corp')):
        require(response.getheader(name)==(value if shared_music else None),
                'unexpected '+name+' on '+path)


def check_graphics(get,host,merge_passes,*,async_music=False,music_resume=False,music_timer=False,shared_music=False,reduced_graphics=False,short_distance=False,
                   background_pathing=False,reduced_lighting=False):
    profile=json.loads(get('/profile'))
    require(profile['batchPoll'] is True,'batch disabled')
    require(profile.get('reducedLighting') is True if reduced_lighting else 'reducedLighting' not in profile,
            'wrong lighting setting')
    require(profile.get('backgroundPathing') is True if background_pathing else 'backgroundPathing' not in profile,
            'wrong background pathing setting')
    require(profile.get('shortDistance') is True if short_distance else 'shortDistance' not in profile,
            'wrong distance preset')
    reduced_graphics=reduced_graphics or short_distance
    require(profile.get('reducedGraphics') is True if reduced_graphics else 'reducedGraphics' not in profile,
            'wrong graphics preset')
    require(profile.get('mergePasses') is True if merge_passes else 'mergePasses' not in profile,
            'wrong render pass policy')
    require(profile.get('asyncMusicStart') is True if async_music else 'asyncMusicStart' not in profile,
            'wrong music start policy')
    require(profile.get('sharedMusic') is True if shared_music else 'sharedMusic' not in profile,
            'wrong shared music policy')
    music_timer=music_timer or shared_music
    require(profile.get('musicTimer') is True if music_timer else 'musicTimer' not in profile,
            'wrong music timer policy')
    music_resume=music_resume or music_timer
    require(profile.get('musicResume') is True if music_resume else 'musicResume' not in profile,
            'wrong music resume policy')
    if music_resume:
        for name in ('media_graph','music_resume'):
            path='web/host/'+name+'.mjs'
            require(get('/'+path)==(ROOT/path).read_bytes(),'changed music helper '+path)
    worker=get('/web/play-worker.mjs')
    require(worker==(ROOT/'web/play-worker.mjs').read_bytes(),'worker changed')
    if shared_music:
        require(b'config.sharedMusic===true' in worker and b'helper.musicFrameTurns()' in worker,
                'missing shared music worker integration')
        for path in ('web/worker-assets.mjs','web/page-worker.mjs'):
            require(get('/'+path)==(ROOT/path).read_bytes(),'changed shared music helper '+path)
    if reduced_graphics or background_pathing or reduced_lighting:
        path='web/vfs/profile.mjs'
        require(get('/'+path)==(ROOT/path).read_bytes(),'changed profile service')
    options='{batch:true,mergePasses:mergePasses===true}'
    require(worker.count(f'display(device,canvas,{options})'.encode())==1,'unexpected worker options')
    for name in ('display','programmable','texture','fixed'):
        path='web/gpu/'+name+'.mjs'
        script=get('/'+path)
        require(script==(ROOT/path).read_bytes(),'GPU script changed '+path)
        (host/path).write_bytes(script)
    expected=[['program','clear','program']] if merge_passes else [['program'],['clear'],['program']]
    flags={k:profile[k] for k in ('mergePasses',) if k in profile}
    code=GPU_PROBE.replace('PROFILE_OPTIONS',json.dumps(flags)).replace('WORKER_OPTIONS',options).replace(
        'EXPECTED_SUBMISSIONS',json.dumps(expected+[['present']]))
    path=Path('tests/host/display.test.mjs')
    (host/path).parent.mkdir(parents=True)
    (host/path).write_text((ROOT/path).read_text()+code)
    startup=Path('tests/perf/play_profile.test.mjs')
    (host/startup).parent.mkdir(parents=True,exist_ok=True)
    (host/startup).write_bytes((ROOT/startup).read_bytes())
    (host/'web/play-worker.mjs').write_bytes(worker)
    subprocess.run(['node','--test','--test-name-pattern=compact worker submission order|Worker startup scopes|Worker only announces background pathing',
                    path,startup],cwd=host,check=True)


def check_scripts(get,host,bundle,lock_cache):
    names=('runtime','startup','locals')+(('critical',) if lock_cache else ())
    require(set(bundle)==set(names),'wrong private script set')
    require(bundle['runtime'].count('lockBatch(true);')==int(lock_cache),'wrong lock cache policy')
    for name in ('runtime','startup','locals','critical'):
        path='web/host/'+name+'.mjs'
        data=get('/'+path)
        original=(ROOT/path).read_bytes()
        if name in names:
            require(data==bundle[name].encode() and data!=original,'missing private script '+path)
            (host/path).write_bytes(data)
        else:
            require(data==original,'default critical section script changed')


def check(*,virtual=False,lookup=False,setters=False,scan=False,continuous=False,constants=False,math=False,
          reuse=None,states=False,inline=False,planes=False,merge_passes=False,async_music=False,lock_cache=False,
          music_resume=False,music_timer=False,shared_music=False,lean_engine=False,cold_spike=False,zero_stos=False,frontier=False,watch_pair=False,bitmap_wrappers=False,combined=False,combined_transform=False,
          store_pair=False,list_miss=False,object_chain=False,reduced_graphics=False,short_distance=False,
          background_pathing=False,reduced_lighting=False,check_stream=False):
    require(not (short_distance and reduced_graphics),'select a single graphics preset')
    require(not (lock_cache and planes),'select a single player variant')
    inline=inline or planes or lock_cache
    states=states or inline
    scan=scan or states
    expected=engine_hash(virtual,lookup,setters,scan,planes=planes,lean_engine=lean_engine,
                         cold_spike=cold_spike,zero_stos=zero_stos,frontier=frontier,watch_pair=watch_pair,
                         bitmap_wrappers=bitmap_wrappers,combined=combined,combined_transform=combined_transform,
                         store_pair=store_pair,list_miss=list_miss,object_chain=object_chain)
    address = '127.0.0.1'
    with socket.socket() as sock:
        sock.bind((address, 0))
        port = sock.getsockname()[1]
    build = ROOT / 'build'
    existing = set(build.glob('.compact-play-*'))
    start = monotonic()
    variant = ('--lock-cache' if lock_cache else '--planes' if planes else '--inline-math' if inline else '--states' if states
               else '--scan' if scan else '--sidecar')
    cmd = [sys.executable, '-B', '-m', 'tools.perf.play_compact', variant, '--port', str(port)]
    if lean_engine:
        cmd.append('--lean-engine')
    if store_pair:
        cmd.append('--store-pair')
    if list_miss:
        cmd.append('--list-miss')
    if object_chain:
        cmd.append('--object-chain')
    if cold_spike:
        cmd.append('--cold-spike')
    if zero_stos:
        cmd.append('--zero-stos')
    if bitmap_wrappers:
        cmd.append('--bitmap-wrappers')
    if combined_transform:
        cmd.append('--combined-transform')
    if combined:
        cmd.append('--combined')
    if watch_pair:
        cmd.append('--watch-pair')
    if frontier:
        cmd.append('--frontier')
    if virtual:
        cmd.append('--virtual')
    if setters:
        cmd.append('--setters')
    if lookup:
        cmd.append('--lookup')
    if math:
        cmd.append('--math')
    if constants:
        cmd.append('--constants')
    if continuous:
        cmd.append('--continuous')
    if merge_passes:
        cmd.append('--merge-passes')
    if async_music:
        cmd.append('--async-music')
    if shared_music:
        cmd.append('--shared-music')
    elif music_timer:
        cmd.append('--music-timer')
    elif music_resume:
        cmd.append('--music-resume')
    if reduced_graphics:
        cmd.append('--reduced-graphics')
    if short_distance:
        cmd.append('--short-distance')
    if background_pathing:
        cmd.append('--background-pathing')
    if reduced_lighting:
        cmd.append('--reduced-lighting')
    if check_stream:
        cmd.extend(['--simulate-budget','balanced-audio'])
    if reuse:
        cmd.extend(['--build',str(reuse.resolve())])
    math=math or scan
    with subprocess.Popen(cmd, cwd=ROOT, stdout=subprocess.PIPE, text=True, start_new_session=True) as proc:
        try:
            audio_url=False
            suffix='-packed' if os.environ.get('REOBLIVION_PACKS') else ''
            for line in proc.stdout:
                if line.rstrip().endswith(f'http://{address}:{port}/#balanced-audio-engine-io3{suffix}'):
                    audio_url=True
                print(line.rstrip(), flush=True)
                if line.rstrip() == f'http://{address}:{port}/':
                    break
            else:
                raise RuntimeError('compact player did not start')
            sessions = set(build.glob('.compact-play-*')) - existing
            require(len(sessions) == 1, 'expected a private compact session')
            session, = sessions
            bundle = json.loads((session / 'scalar-scripts.json').read_bytes())

            def get(path):
                client = HTTPConnection(address, port, timeout=30)
                try:
                    client.request('GET', path)
                    response = client.getresponse()
                    require(response.status == 200, 'unexpected HTTP result on ' + path)
                    check_isolation(response,path,shared_music)
                    if path == '/game.wasm':
                        digest = hashlib.sha256()
                        while chunk := response.read(1048576):
                            digest.update(chunk)
                        require(response.getheader('X-ReOblivion-Wasm') == expected == digest.hexdigest(),
                                'wrong engine')
                        return
                    return response.read()
                finally:
                    client.close()

            require(('continuousBatch:!!candidate,' in bundle['runtime'])==(continuous or constants or math),'wrong cooldown')
            require(('constantCount:()=>constants' in bundle['runtime'])==(constants or math),'wrong constant policy')
            require(('mathCount:()=>mathCalls' in bundle['runtime'])==math,'wrong D3DX math policy')
            require(('scanBatch(true);' in bundle['runtime'])==scan,'wrong reference scan policy')
            require(('stateBatch(true);' in bundle['runtime'])==states,'wrong state policy')
            require(('inlineMathBatch(true);' in bundle['runtime'])==inline,'wrong inline math policy')
            require(('w.plane_select(1);' in bundle['runtime'])==planes,'wrong plane policy')
            get('/')
            require(get('/web/play-poll.mjs') == (ROOT / 'web/play-poll.mjs').read_bytes(), 'poll code changed')
            if check_stream:
                require(audio_url, 'missing matched audio URL')
                # Exercise the player's compressed path without downloading a
                # second, uncompressed copy under the same server budget.
                stream=json.loads(subprocess.check_output(
                    ['node','tools/perf/http_stream.mjs',f'{address}:{port}',expected],cwd=ROOT,text=True))
            else:
                get('/game.wasm')
            with TemporaryDirectory() as tmp:
                host = Path(tmp).resolve()
                for path in ('web', 'third_party/RecompCore/web'):
                    shutil.copytree(ROOT / path, host / path)
                check_graphics(get,host,merge_passes,shared_music=shared_music,async_music=async_music,music_resume=music_resume,music_timer=music_timer,
                               reduced_graphics=reduced_graphics,short_distance=short_distance,
                               background_pathing=background_pathing,reduced_lighting=reduced_lighting)
                check_scripts(get,host,bundle,lock_cache)
                engine = session / 'lean' if lean_engine else reuse.resolve() if reuse else session / 'candidate'
                env = dict(os.environ, REOBLIVION_SCALAR_BATCH=str(host), REOBLIVION_SCALAR_BUILD=str(engine))
                if scan:
                    subprocess.run(['node','--input-type=module','-e',SCAN_PROBE],env=env,cwd=ROOT,check=True)
                if states:
                    subprocess.run(['node','--input-type=module','-e',STATE_PROBE],env=env,cwd=ROOT,check=True)
                if inline:
                    subprocess.run(['node','--input-type=module','-e',INLINE_PROBE],env=env,cwd=ROOT,check=True)
                if lock_cache:
                    subprocess.run(['node','--input-type=module','-e',LOCK_PROBE],env=env,cwd=ROOT,check=True)
                if planes:
                    subprocess.run(['node','--input-type=module','-e',PLANE_PROBE],env=env,cwd=ROOT,check=True)
                tests=['tests/perf/scalar_batch.mjs','tests/perf/scalar_sidecar.mjs']
                if constants or math:
                    tests.append('tests/perf/constant_batch.mjs')
                if math:
                    tests.append('tests/perf/math_batch.mjs')
                subprocess.run(['node','--test',*tests],env=env,cwd=ROOT,check=True)
        finally:
            if proc.poll() is None:
                os.killpg(proc.pid, signal.SIGINT)
            proc.wait(timeout=15)
    require(not session.exists(), 'private session survived shutdown')
    with socket.socket() as sock:
        require(sock.connect_ex((address, port)) != 0, 'server remained open')
    _,helper=helper_for(constants=constants,math=math,scan=scan,states=states,inline=inline,lock_cache=lock_cache)
    result=dict(engine=expected, sidecar=helper, scripts=len(bundle), cleaned=True, seconds=round(monotonic() - start, 3))
    if check_stream:
        result['stream']=stream
    if lock_cache:
        result['lockCache']=True
    if lean_engine:
        result['leanEngine']=True
    if store_pair:
        result['storePair']=True
    if list_miss:
        result['listMiss']=True
    if object_chain:
        result['objectChain']=True
    if watch_pair:
        result['watchPair']=True
    if bitmap_wrappers:
        result['bitmapWrappers']=True
    if combined_transform:
        result['combinedTransform']=True
    if combined:
        result['combined']=True
    if cold_spike or zero_stos or frontier or watch_pair or bitmap_wrappers or combined or combined_transform:
        result['coldSpike']=True
    if frontier:
        result['frontier']=True
    if zero_stos:
        result['zeroStos']=True
    if reduced_graphics or short_distance:
        result['reducedGraphics']=True
    if short_distance:
        result['shortDistance']=True
    if background_pathing:
        result['backgroundPathing']=True
    if reduced_lighting:
        result['reducedLighting']=True
    if merge_passes:
        result['mergePasses']=True
    if async_music:
        result['asyncMusicStart']=True
    if shared_music:
        result['sharedMusic']=True
        music_timer=True
    if music_timer:
        result['musicTimer']=True
    if music_resume or music_timer:
        result['musicResume']=True
    return result


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    add_modes(parser,allow_scan=True)
    parser.add_argument('--math',action='store_true')
    parser.add_argument('--constants',action='store_true')
    parser.add_argument('--build',type=Path)
    parser.add_argument('--check-stream',action='store_true',
                        help='check compressed engine and three audio pages on the balanced-audio server')
    args=parser.parse_args()
    print(json.dumps(check(virtual=args.virtual,lookup=args.lookup,setters=args.setters,scan=args.scan,states=args.states,
                           inline=args.inline_math,planes=args.planes,continuous=args.continuous,
                           constants=args.constants,math=args.math,reuse=args.build,
                           merge_passes=args.merge_passes,async_music=args.async_music,lock_cache=args.lock_cache,
                           music_resume=args.music_resume,music_timer=args.music_timer,shared_music=args.shared_music,
                           lean_engine=args.lean_engine,cold_spike=args.cold_spike,
                           zero_stos=args.zero_stos,frontier=args.frontier,watch_pair=args.watch_pair,
                           bitmap_wrappers=args.bitmap_wrappers,combined=args.combined,combined_transform=args.combined_transform,store_pair=args.store_pair,list_miss=args.list_miss,object_chain=args.object_chain,
                           reduced_graphics=args.reduced_graphics,short_distance=args.short_distance,
                           background_pathing=args.background_pathing,reduced_lighting=args.reduced_lighting,
                           check_stream=args.check_stream)))


if __name__ == '__main__':
    main()
