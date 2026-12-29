import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from tests.test_plane_soak import windows
from tools import perf
from tools.analyze.pe import ROOT
from tools.perf import lock_soak as lock
from tools.perf import reference_tail
from tools.perf.scalar_soak import SAVE,SOAK


def samples(timing=False):
    rows=windows(timing)
    total=2**32-1  # No truncation or rollover of the helper's 64-bit totals.
    for index,row in enumerate(rows):
        del row['planeHits']
        if index:
            row['locks']=[2 if v else 0 for v in row.pop('planes')]
            total+=sum(row['locks'])
        row['lockHits']=total
    return rows


def query_samples(timing=False):
    rows=samples(timing)
    total=2**32-1
    for i,row in enumerate(rows):
        row.update(frame=41*i,elapsedMs=1230*i,switches=0,sideCalls=124*i,lockHits=41*i)
        if i:
            row['threadPairs']=[int(v>0) for v in row['locks']]
            total+=sum(row['threadPairs'])
            row['locks']=[1]*41
            row['timing'].update(longestMs=30,overMs={'50':0,'100':0})
            row['demand']=dict(received=0,rows=[])
        row['threadHits']=total
    return rows


def prepare(host):
    (host/'web/host').mkdir(parents=True)
    (host/lock.RUNTIME[1:]).write_text(
        'memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,\n    mathBatch(true);')
    (host/lock.CRITICAL[1:]).write_text('export function lockProvider(){}')
    for name in ('startup','locals'):
        path=Path('web/host')/(name+'.mjs')
        (host/path).write_bytes((ROOT/path).read_bytes())


def routes():
    paths=[SAVE,SOAK,lock.WORKER,lock.CRITICAL,lock.RUNTIME,'/web/host/startup.mjs','/web/host/locals.mjs']
    result={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
    result['/profile']=('application/json',lambda:b'{"path":null}')
    return result


class LockSoak(unittest.TestCase):
    def test_preset_only_changes_a_standalone_timing_session(self):
        for options in (dict(preset='water'),dict(preset='combined',inline_query=True),
                        dict(preset='objects',timing=True,profile_us=733),dict(preset='unknown',timing=True)):
            with self.subTest(options=options),self.assertRaisesRegex(ValueError,'graphics'):
                lock.run(None,None,None,None,None,**options)
        ini=lock.ini_soak
        def launch(image,chrome,key,build,digest,mode,setup,*,module,seconds):
            with TemporaryDirectory() as folder:
                host=Path(folder)
                prepare(host)
                files=routes()
                files[ini.PROFILE]=('text/javascript',(ROOT/ini.PROFILE[1:]).read_bytes)
                setup(files,host)
                self.assertIn(json.dumps(settings).encode(),files[ini.PROFILE][1]())
                self.assertNotIn(b'asyncMusicStart=true',files[SAVE][1]())
                self.assertEqual(files[lock.WORKER][1]().count(b'mergePasses:true'),1)
            rows=samples(True)
            for i,row in enumerate(rows):
                n=i*41
                row.update(frame=n,programTotals=dict(draws=n*20,submissions=n*4,uploads=n*3,uploadBytes=n*1000))
            readings=ini.settings('water')
            if read:
                readings['water'].update(reads=1,applied=1,effective=0,events=[dict(effective=0)])
            return dict(summary={},reload=dict(soak=rows,iniSettings=readings))

        settings=ini.settings('water')
        with patch.object(lock.plane_soak,'inline_run',side_effect=launch):
            read=False
            with self.assertRaisesRegex(ValueError,'incomplete'):
                lock.run(None,None,None,None,None,timing=True,preset='water')
            read=True
            result=lock.run(None,None,None,None,None,timing=True,preset='water')
            self.assertEqual(result['preset'],'water')
            self.assertEqual(result['ini']['preset'],'water')
            self.assertEqual(result['ini']['windows'][1]['draws'],41*20)

    def test_four_windows_require_standalone_lock_timing(self):
        for options in ({},dict(timing=True,profile_us=733),dict(timing=True,inline_query=True)):
            with self.subTest(options=options),self.assertRaisesRegex(ValueError,'standalone lock timing'):
                lock.run(None,None,None,None,None,seconds=120,**options)
        for seconds in (30,90,120.0,150):
            with self.assertRaisesRegex(ValueError,'standalone lock timing'):
                lock.run(None,None,None,None,None,timing=True,seconds=seconds)
        with self.assertRaisesRegex(ValueError,'30-second windows'):
            lock.verify(samples(True),timing=True,seconds=120)

    def test_two_minutes_reaches_both_browser_timeout_and_worker_profile(self):
        ini=lock.ini_soak
        quick=lock.quick_soak
        module=SimpleNamespace(prepare=prepare,DIGEST='private-lock')
        rows=samples(True)
        for _ in range(2):
            row=dict(rows[-1])
            for key in ('pollTurns','sideCalls','constantHits','mathHits','idle','pairs',
                        'stateHits','inlineHits','lockHits'):
                row[key]+=rows[1][key]-rows[0][key]
            rows.append(row)
        for i,row in enumerate(rows):
            n=i*41
            row.update(frame=n,programTotals=dict(draws=n*20,submissions=n*4,uploads=n*3,uploadBytes=n*1000))

        def launch(*args):
            self.assertEqual(args[-3:],('1920x1080',120,True))
            files=routes()
            files[ini.PROFILE]=('text/javascript',(ROOT/ini.PROFILE[1:]).read_bytes)
            quick.seed(files,120,True)
            self.assertEqual(json.loads(files['/profile'][1]())['soakSeconds'],120)
            return dict(summary={},reload=dict(wasmSha256=digest,soak=rows,iniSettings=ini.settings('control'),
                        music=dict(opened=1,asyncStarts=1,maxStartReadMs=5)))

        with TemporaryDirectory() as folder,patch.object(perf,'lock_cache',module,create=True), \
                patch.object(quick,'check',side_effect=launch):
            build=Path(folder)
            (build/'objects.json').write_text('{"latePrefix":true}')
            (build/'oblivion.wasm').write_bytes(b'fixture')
            digest=quick.digest(build/'oblivion.wasm')
            result=lock.run(None,None,None,build,digest,timing=True,async_music=True,seconds=120)
        self.assertEqual(result['summary']['locks']['window4']['calls'],82)
        self.assertEqual(len(result['ini']['windows']),4)
        with self.assertRaisesRegex(ValueError,'30-second windows'):
            lock.verify(rows,timing=True)
        rows[-1]['lockHits']-=1
        with self.assertRaisesRegex(ValueError,'invalid lock counts'):
            lock.verify(rows,timing=True,seconds=120)

    def test_inline_queries_cover_both_js_and_wasm_enters(self):
        rows=query_samples()
        # Two pairs with only one cached lock means at least one JS Enter.
        rows[2]['threadPairs'][32]=2
        rows[2]['threadHits']+=1
        result=lock.verify(rows,inline_query=True)
        self.assertEqual(result['threadPairs']['BAABABBA']['calls'],5)
        self.assertEqual(result['locks']['BAABABBA']['calls'],8)
        data=dict(reload=dict(soak=rows),mathBatch=True,mergeModes='on',lockModes='on',
                  scanModes='on',stateModes='on',inlineModes='on',queryModes=dict(A='off',B='on'))
        tail=reference_tail.report(data)
        self.assertEqual(tail['toggle'],'queries')
        for order in tail['orders'].values():
            for arm in 'AB':
                self.assertEqual(order[arm]['workload']['lockHits']['median'],1)
                self.assertEqual(order[arm]['workload']['threadHits']['median'],int(arm=='B'))
        with self.assertRaisesRegex(ValueError,'wrong query'):
            reference_tail.report(dict(data,lockModes=data['queryModes']))

    def test_query_counters_and_budget(self):
        for timing in (False,True):
            rows=query_samples(timing)
            last=rows[2]
            last['sideCalls']=rows[1]['sideCalls']+82+sum(last['threadPairs'])
            lock.verify(rows,timing=timing,inline_query=True)
            last['sideCalls']-=1
            with self.assertRaisesRegex(ValueError,'thread pair counts'):
                lock.verify(rows,timing=timing,inline_query=True)
        for field,index,value in [('threadPairs',0,0),('threadPairs',1,1),('threadPairs',40,4),
                                  ('threadPairs',0,True),('locks',1,0)]:
            rows=query_samples()
            last=rows[2]
            last['threadHits' if field=='threadPairs' else 'lockHits']+=value-last[field][index]
            last[field][index]=value
            with self.assertRaisesRegex(ValueError,'mode|budget|counts'):
                lock.verify(rows,inline_query=True)
        with self.assertRaisesRegex(ValueError,'pinned scan'):
            lock.run(None,None,None,None,'bad',inline_query=True)

    def test_query_selects_private_helper_and_switches_only_thread_pairing(self):
        helper=SimpleNamespace(prepare=prepare,DIGEST='query')
        for timing in (False,True):
            def launch(image,chrome,key,build,digest,mode,setup,*,module,seconds):
                self.assertEqual(seconds,60)
                self.assertIs(module,helper)
                with TemporaryDirectory() as folder:
                    host=Path(folder)
                    module.prepare(host)
                    files=routes()
                    setup(files,host)
                    self.assertIn(b'mergePasses:true',files[lock.WORKER][1]())
                    code=files[SOAK][1]().decode()
                    runtime=files[lock.RUNTIME][1]().decode()
                    subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)
                for field in ('inlineMath','lock'):
                    self.assertIn(field+'Batch(true);',runtime if timing else code)
                self.assertIn('threadHits:rt.threadPairCount()',code)
                self.assertIn('threadPairs:threadPairs.splice(0)',code)
                self.assertIn('rt.sidecarCalls()-2*rt.scanCount()-rt.threadPairCount()',code)
                if timing:
                    self.assertIn('threadPairBatch(true);',runtime)
                    self.assertNotIn('trial.enabled()',code)
                else:
                    self.assertNotIn('rt.lockBatch(trial.enabled())',code)
                    self.assertEqual(code.count('rt.threadPairBatch(trial.enabled());'),2)
                    self.assertLess(code.index('threadPairs.splice(0)'),code.index('if (swapped) rt.threadPairBatch'))
                return dict(summary={},reload=dict(soak=query_samples(timing)))

            with patch.object(perf,'lock_query',helper,create=True),patch('tools.perf.play_compact.SCAN','fixture'), \
                    patch.object(lock.plane_soak,'inline_run',side_effect=launch):
                result=lock.run(None,None,None,None,'fixture',timing=timing,inline_query=True)
            self.assertEqual(result['mergeModes'],'on')
            self.assertEqual(result['lockModes'],'on')
            self.assertEqual(result['queryModes'],'on' if timing else dict(A='off',B='on'))
            self.assertIn('threadPairs',result['summary'])

    def test_all_frames_checked_but_only_balanced_groups_reported(self):
        rows=samples()
        result=lock.verify(rows)
        for order in ('ABBABAAB','BAABABBA'):
            self.assertEqual(result['locks'][order],dict(enabledFrames=4,hitFrames=4,calls=8,callsPerFrame=2))
        for n,i,j in [(1,0,1),(1,32,33),(2,40,39)]:
            hits=rows[n]['locks']
            hits[i],hits[j]=hits[j],hits[i]
            with self.assertRaisesRegex(ValueError,'lock mode'):
                lock.verify(rows)
            hits[i],hits[j]=hits[j],hits[i]
        rows[2]['locks'][0]=7
        rows[2]['lockHits']+=5
        with self.assertRaisesRegex(ValueError,'frame budget'):
            lock.verify(rows)

    def test_locks_consume_separate_turns_without_recounting_scans_or_inline_math(self):
        for timing in (False,True):
            rows=samples(timing)
            last=rows[2]
            # Exactly 410 active turns. State, math and constants account
            # for 211. The remaining 199 split between scalars and locks.
            last['sideCalls']=rows[1]['sideCalls']+199-sum(last['locks'])
            lock.verify(rows,timing=timing)
            last['sideCalls']+=1
            with self.assertRaisesRegex(ValueError,'available turns'):
                lock.verify(rows,timing=timing)
            rows=samples(timing)
            rows[1]['lockHits']%=2**32
            with self.assertRaisesRegex(ValueError,'lock counts'):
                lock.verify(rows,timing=timing)

    def test_missing_or_inactive_timing_frame(self):
        rows=samples(True)
        self.assertEqual(lock.verify(rows,timing=True)['locks']['window2']['calls'],82)
        rows[1]['locks'][:2]=[0,4]
        with self.assertRaisesRegex(ValueError,'inactive standalone'):
            lock.verify(rows,timing=True)
        rows[1]['locks'].pop(0)
        with self.assertRaisesRegex(ValueError,'lock counts'):
            lock.verify(rows,timing=True)

    def test_private_helper_and_single_engine_for_both_modes(self):
        quick=lock.quick_soak
        module=SimpleNamespace(prepare=prepare,DIGEST='private-lock')
        for timing in (False,True):
            with TemporaryDirectory() as folder:
                build=Path(folder)
                (build/'objects.json').write_text('{"latePrefix":true}')
                (build/'oblivion.wasm').write_bytes(b'fixture')
                digest=quick.digest(build/'oblivion.wasm')
                def launch(*args):
                    self.assertEqual(args[-3:],('1920x1080',60,True))
                    quick.checked_wasm(build,False)
                    files=routes()
                    quick.seed(files,60,True)
                    self.assertEqual(json.loads(files['/profile'][1]())['soakSeconds'],60)
                    self.assertEqual(files[lock.CRITICAL][1](),b'export function lockProvider(){}')
                    self.assertIn(b'mergePasses:true',files[lock.WORKER][1]())
                    self.assertNotIn(b'asyncMusicStart=true',files[SAVE][1]())
                    code=files[SOAK][1]().decode()
                    runtime=files[lock.RUNTIME][1]().decode()
                    self.assertEqual(runtime.count('sidecarCalls:()=>[0,1,2,3,4]'),1)
                    self.assertIn('lockHits:rt.lockCount()',code)
                    self.assertIn('locks:locks.splice(0)',code)
                    subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)
                    if timing:
                        self.assertIn('inlineMathBatch(true);\n    lockBatch(true);',runtime)
                        self.assertNotIn('trial.enabled()',code)
                        self.assertIn('sideCalls:rt.sidecarCalls()',code)
                    else:
                        self.assertIn('rt.inlineMathBatch(true);',code)
                        self.assertEqual(code.count('rt.lockBatch(trial.enabled());'),2)
                        self.assertLess(code.index('locks.splice(0)'),code.index('if (swapped) rt.lockBatch'))
                        self.assertNotIn('rt.inlineMathBatch(trial.enabled());',code)
                    return dict(summary={},reload=dict(wasmSha256=digest,soak=samples(timing)))

                with patch.object(perf,'lock_cache',module,create=True),patch.object(quick,'checked_wasm') as verify, \
                        patch.object(quick,'check',side_effect=launch):
                    result=lock.run(None,None,None,build,digest,timing=timing)
                    verify.assert_called_once_with(build,True)
                self.assertEqual(result['sidecarSha256'],module.DIGEST)
                for prefix in ('merge','scan','state','inline'):
                    self.assertEqual(result[prefix+'Modes'],'on')
                self.assertEqual(result['lockModes'],'on' if timing else dict(A='off',B='on'))
                self.assertIn('locks',result['summary'])

    def test_async_timing_records_graphics_and_requires_actual_audio(self):
        ini=lock.ini_soak
        with self.assertRaisesRegex(ValueError,'continuous'):
            lock.run(None,None,None,None,None,async_music=True)

        def launch(image,chrome,key,build,digest,mode,setup,*,module,seconds):
            self.assertEqual(seconds,60)
            with TemporaryDirectory() as folder:
                host=Path(folder)
                prepare(host)
                files=routes()
                files[ini.PROFILE]=('text/javascript',(ROOT/ini.PROFILE[1:]).read_bytes)
                setup(files,host)
                worker=files[lock.WORKER][1]()
                self.assertEqual(worker.count(b'mergePasses:true'),1)
                self.assertIn(b'iniSettings',worker)
                self.assertIn(b'asyncMusicStart=true',files[SAVE][1]())
                self.assertIn(b'lockBatch(true)',files[lock.RUNTIME][1]())
            rows=samples(True)
            n=0
            for i,row in enumerate(rows):
                if i:
                    n+=row['timing']['intervals']
                row['frame']=n
                row['programTotals']=dict(draws=n*20,submissions=n*4,uploads=n*3,uploadBytes=n*1000)
            return dict(summary={},reload=dict(music=dict(opened=1,asyncStarts=starts,maxStartReadMs=5),
                                               soak=rows,iniSettings=ini.settings('control')))

        with patch.object(lock.plane_soak,'inline_run',side_effect=launch):
            starts=0
            with self.assertRaisesRegex(ValueError,'async startup'):
                lock.run(None,None,None,None,None,timing=True,async_music=True)
            starts=1
            data=lock.run(None,None,None,None,None,timing=True,async_music=True)
            self.assertTrue(data['asyncMusicStart'])
            self.assertEqual(data['ini']['preset'],'control')
            self.assertEqual(data['ini']['windows'][1]['submissions'],4*41)

    def test_sampled_runs_keep_profile_windows_separate_from_frame_budget(self):
        with self.assertRaisesRegex(ValueError,'profiling'):
            lock.run(None,None,None,None,None,profile_us=500)
        with self.assertRaisesRegex(ValueError,'profiling'):
            lock.run(None,None,None,None,None,timing=True,profile_us=1)
        def launch(image,chrome,key,build,digest,mode,setup,*,module,seconds):
            self.assertEqual(seconds,60)
            with TemporaryDirectory() as folder:
                host=Path(folder)
                prepare(host)
                files=routes()
                setup(files,host)
                code=files[SOAK][1]()
                self.assertIn(b'locks:locks.splice(0),cpu',code)
                self.assertEqual(code.count(b'console.profile('),1)
                subprocess.run(['node','--input-type=module','--check'],input=code,check=True)
            rows=samples(True)
            for i,row in enumerate(rows):
                row.update(frame=i*41,elapsedMs=i*30000,pollCalls=i*100)
                if i:
                    row['cpu']=dict(begin=i*30000-19000,end=i*30000-4000,first=i*41-26,
                                    last=i*41-5,draws=100,waitMs=0,yieldMs=0)
            return dict(summary={},reload=dict(wasmSha256=digest,browser='Chrome',movement={},
                        soak=rows,music=dict(underruns=0)),sidecarSha256='test',continuousBatch=True,
                        mathBatch=True,scanModes='on',stateModes='on',inlineModes='on')

        def capture(chrome,interval,run):
            profile=dict(samples=40,gaps=2,interval=interval,elapsedUs=15000000,
                         rows=[[k,'00401000',5,5] for k in ('router','unit','zone','fn')])
            return run('launcher'),[profile,profile]

        with patch.object(lock.plane_soak,'inline_run',side_effect=launch), \
                patch.object(lock.player_cpu,'capture',side_effect=capture):
            report=lock.run(None,None,None,None,'wasm',timing=True,profile_us=733)
            self.assertNotIn('summary',report)
            self.assertEqual(report['zones'],[[0x401000,10,10]])
            self.assertEqual(report['windows'][1]['counts30s']['lockHits'],82)
