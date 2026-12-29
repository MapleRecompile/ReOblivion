import json
from pathlib import Path
import signal
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tests.test_lock_soak import prepare, routes
from tools.analyze.pe import ROOT
from tools.perf import ini_soak, lock_spikes as spikes, opt_soak


def fixture():
    samples=[dict(frame=0,pollCalls=0,pollTurns=0,idle=0)]
    marks=[]
    wall=cpu=1000000
    for i in range(4):
        begin=i*40
        rows=[]
        demand=[]
        for f in range(begin+1,begin+41):
            elapsed={41:55000,80:60000,82:51000,154:334500,155:50000}.get(f,30000)
            rows.append([elapsed,835,0,100])
            if elapsed>=50000:
                demand.append([f,elapsed,0,100,0,0,65536 if f==41 else 0,0])
            if f==154:
                start=wall
            wall+=elapsed
            cpu+=303000 if f==154 else 28000
            if f>=32:
                marks.append([f,10,20,wall,cpu])
        end=begin+40
        samples.append(dict(frame=end,frameRows=rows,demand=dict(rows=demand),locks=[11000]*40,
                            workRows=[[5500,67000,1] for _ in rows],pollCalls=5500*end,
                            pollTurns=67000*end,idle=end))
    events=[[10,20,start-100,start+500,'gc'],[10,20,start+200,start+400,'gc'],
            [10,20,start+400,start+700,'wasm'],[10,20,start+334490,start+334510,'jit']]
    game=dict(wasmSha256='lean',browser='test',resolution='1920x1080',music=dict(underruns=0),soak=samples)
    data=dict(reload=game,soakSeconds=120,sidecarSha256='locks',lockModes='on',mergeModes='on',
              inlineModes='on',stateModes='on',scanModes='on',asyncMusicStart=True)
    return data,dict(marks=marks[::-1],spans=events)


class LockSpikes(unittest.TestCase):
    def test_all_late_intervals_align_even_without_function_names(self):
        result=spikes.summarize(*fixture())
        self.assertEqual(result['firstMeasuredFrame'],33)
        self.assertEqual([len(w['rows']) for w in result['windows']],[8,40,40,40])
        self.assertEqual([(s['frame'],s['phase']) for s in result['over50ms']],
                         [(154,'ordinary'),(80,'capture'),(41,'checkpoint'),(82,'warmup')])
        slow=result['over50ms'][0]
        self.assertEqual((slow['elapsed'],slow['cpu'],slow['traceMinusCpu']),(334500,303000,31500))
        self.assertEqual((slow['gc'],slow['wasm'],slow['jit'],slow['engineUnion']),(500,300,10,710))
        self.assertEqual((slow['locks'],slow['pollTurns'],slow['idle']),(11000,67000,1))
        self.assertEqual(result['over50ms'][2]['pages'],65536)
        self.assertEqual(result['windows'][-1]['ordinaryMedian']['cpu'],28000)

    def test_clock_only_never_reports_unobserved_compilation_as_zero(self):
        data,trace=fixture()
        del trace['spans']
        result=spikes.summarize(data,trace,v8=False)
        self.assertNotIn('engineUnion',result['fields'])
        self.assertNotIn('gc',result['over50ms'][0])
        self.assertFalse(result['traceV8'])

    def test_reject_lost_marks_and_inconsistent_work_or_clock(self):
        for mutate in (lambda m:m.pop(),lambda m:m.append(m[0]),lambda m:m[0].__setitem__(2,42),
                       lambda m:m[0].__setitem__(4,m[1][4]-1),lambda m:m[0].__setitem__(3,m[0][3]+1200)):
            data,trace=fixture()
            mutate(trace['marks'])
            with self.assertRaises(ValueError):
                spikes.summarize(data,trace)
        for mutate in (lambda r:r['workRows'].pop(),lambda r:r.update(pollCalls=42),
                       lambda r:r['locks'].__setitem__(0,67000)):
            data,trace=fixture()
            mutate(data['reload']['soak'][-1])
            with self.assertRaises(ValueError):
                spikes.summarize(data,trace)

    def test_probes_compose_and_work_deltas_follow_poll_completion(self):
        with TemporaryDirectory() as tmp:
            host=Path(tmp)
            prepare(host)
            files=routes()
            files[ini_soak.PROFILE]=('text/javascript',(ROOT/ini_soak.PROFILE[1:]).read_bytes)
            opt_soak.lock_soak.install(files,host,timing=True,seconds=120)
            opt_soak.instrument(files)
            spikes.instrument(files,'worker-x-')
            ini_soak.install(files,'control',async_music=True)
            code=files[opt_soak.SOAK][1]().decode()
            self.assertLess(code.index('const initialIdle='),code.index('priorIdle=initialIdle'))
            self.assertLess(code.index('pollTurns+=polls.count;'),code.index('workRows.push('))
            self.assertIn('frameRows,workRows:workRows.splice(0),locks:locks.splice(0)',code)
            self.assertIn('if (frame>=32)',code)
            subprocess.run(['node','--input-type=module','--check'],input=code,text=True,check=True)
            with self.assertRaisesRegex(ValueError,'duplicate'):
                spikes.instrument(files,'worker-x-')

    def test_private_launcher_starts_v8_only_at_first_checkpoint_and_cleans_up(self):
        def browser(*,on_launch,progress):
            on_launch(0,12345)
            for frame in range(5):
                progress(1,frame,100,3)

        def launch(image,launcher,key,build,digest,*,seconds):
            self.assertEqual(seconds,120)
            self.assertIn('worker_soak.mjs',launcher.read_text())
            self.directory=launcher.parent
            spikes.quick_soak.exterior.check_browser(on_launch=lambda *_:None,progress=lambda *_:None)
            data,trace=fixture()
            (launcher.parent/'trace').write_text(json.dumps(trace))
            return data

        for v8 in [True,False]:
            with patch.object(spikes.quick_soak.exterior,'check_browser',browser), \
                    patch.object(opt_soak,'run',launch),patch.object(spikes.os,'kill') as kill:
                result=spikes.run(None,Path('chrome'),None,None,None,v8=v8)
                self.assertEqual(result['traceV8'],v8)
                self.assertFalse(self.directory.exists())
                if v8:
                    kill.assert_called_once_with(12345,signal.SIGUSR2)
                else:
                    kill.assert_not_called()
