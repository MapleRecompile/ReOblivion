import json
import subprocess
import unittest

from tests.test_music_wake import modules
from tools.analyze.pe import REPORT, ROOT
from tools.perf import music_shared, render_clock as trial, sound_reads, sound_timing


class RenderClock(unittest.TestCase):
    def test_all_hooks_and_syntax(self):
        routes = modules()
        for path in (sound_reads.ASSETS,music_shared.WORKER,
                     *['/web/'+n+'.mjs' for n in sound_timing.ROUTES+('r2/pacing',)],
                     *['/web/gpu/'+n+'.mjs' for n in ('fixed','display','probe','programmable')]):
            routes[path] = 'text/javascript',(ROOT/path[1:]).read_bytes
        music_shared.instrument(routes)
        sound_reads.instrument(routes)
        sound_timing.instrument(routes,pressure=True)
        trial.instrument(routes,'local-test-')
        source = routes[trial.path_resume.SOAK][1]().decode()
        self.assertEqual(source.count('tag(2000000+2*frame)'),1)
        self.assertIn('if (firstDrawFrame!==frame)',source)
        self.assertLess(source.index('firstDrawFrame=frame;'),source.index('drawProgrammable.call(target,packet)'))
        self.assertLess(source.index('tag(2000001+2*frame)'),source.index('const status=present();'))
        self.assertIn('at=tag(frame+1);',source)
        self.assertIn('gpuPasses.finish()',source)
        self.assertEqual(routes['/clock-prefix'][1](),b'local-test-')
        for mime,read in routes.values():
            if mime=='text/javascript':
                subprocess.run(['node','--check','--input-type=module'],input=read(),check=True)

    def test_same_worker_partition_with_music(self):
        p = trial.pump_clock.PARK
        d = trial.DRAW
        samples = [dict(frame=0),dict(frame=2,musicWakes=[[2]])]
        marks = [[i,10,11,t,c] for i,t,c in [
            (0,100,50),(d,140,80),(d+1,180,90),(1,200,95),
            (p,220,105),(p+1,250,110),(d+2,270,115),(d+3,280,119),(2,305,130)]]
        clock,rows = trial.split(samples,list(reversed(marks)))
        self.assertEqual(clock['parks'],[[30,5]])
        self.assertEqual(rows,[[40,30,40,10,20,5],[70,20,10,4,25,11]])
        for bad in (marks[0:1]+marks[2:],marks+[marks[1]]):
            with self.assertRaises(ValueError):
                trial.split(samples,bad)
        for bad in ([d,10,12,140,80],[d,10,11,181,80],[d,10,11,140,91],[d+4,10,11,140,80]):
            with self.assertRaises(ValueError):
                trial.split(samples,[marks[0],bad,*marks[2:]])
        rows[1][1]+=1
        with self.assertRaisesRegex(ValueError,'unbalanced'):
            trial.verify_rows(clock,rows)

    def test_first_crossing_and_query_slots(self):
        rows = [[17000,16666,1,0,1,0] for _ in range(16)]
        rows[0][3] = 1
        rows[1][5] = 1
        rows[7][1] = 16667
        passes = dict(supported=True,stride=7,rows=[
            [1,17002,1,0,18000000,18000000,18000000,18000000,0],
            [15,17002,1,0,100000,100000,100000,100000,0]])
        # Frame 8 has no valid timestamp, 15 is not ordinary.
        value = trial.phase_budget(rows,[1,2,4,8,9,16],passes)
        self.assertEqual(value['firstCpuOver'],dict(before=1,drawWindow=1,present=1,within=3))
        self.assertEqual(value['missing'],1)
        groups = value['groups']
        self.assertEqual(groups['sampled']['coveredMs']['median'],18)
        self.assertEqual(groups['sampled']['gpuOver'],1)
        self.assertEqual(groups['sampled']['cpuOver'],1)
        self.assertEqual(groups['afterSampleSlot']['frames'],3)
        self.assertEqual(groups['other']['frames'],1)
        passes.update(supported=False,rows=[])
        only = trial.phase_budget(rows,[1,2],passes)
        self.assertEqual(list(only['groups']),['other'])
        self.assertEqual(only['groups']['other']['frames'],2)

    def test_percentage_required_uses_whole_denominator(self):
        # Only 95/100 can fit if just the draw window changes.
        rows = ([[10000,10000,10000,10000,0,0]]*95 +
                [[17000,17000,0,0,0,0]]*5 + [[0]*6])
        result = trial.cpu_targets(rows,range(1,101))
        self.assertEqual(result['drawWindow']['unreachable'],5)
        self.assertAlmostEqual(result['drawWindow']['p95Percent'],100/3)
        self.assertIsNone(result['drawWindow']['p99Percent'])
        self.assertEqual(result['present']['unreachable'],100)
        self.assertAlmostEqual(result['beforeAndDraw']['p99Percent'],100/6)
        self.assertEqual(trial.cpu_targets(rows,[101])['present']['p99Percent'],0)

    def test_recorded_turn(self):
        path = REPORT/'outdoor-object-list-rice-render-cpu-io3-120s-1920x1080-f7d07887f563-local.json'
        data = json.loads(path.read_bytes())
        result = trial.summarize(data)
        self.assertEqual(result['timing']['intervals'],5623)
        self.assertEqual(result['ordinary']['frames'],5429)
        self.assertEqual(result['budget']['firstCpuOver'],
                         dict(before=4,drawWindow=5332,present=13,within=80))
        self.assertEqual(result['cpuTargets']['present']['unreachable'],5336)
        self.assertAlmostEqual(result['cpuTargets']['beforeAndDraw']['p95Percent'],29.39042,places=4)
        sampled = result['budget']['groups']['sampled']
        self.assertEqual((sampled['frames'],sampled['cpuOver'],sampled['gpuOver']),(295,292,0))
        self.assertEqual((result['gpu']['valid'],result['busy']),(312,492))
        self.assertEqual(result['peak']['renderUs'][1],176209)
        self.assertEqual(data['reload']['music']['underruns'],0)
        sounds = trial.sound_capacity.analyze(data)
        self.assertEqual(sounds['charges'],dict(charge4096=5545984,charge1024=5313536,newlyFit=[]))
        self.assertEqual([b['frame'] for b in sounds['bursts']],
                         trial.turn_delays.stalls(data['reload']['soak'])['wait'])
        self.assertEqual((sounds['overRaw'],sounds['earlyBytes'],sounds['earlyPages']),(6,591852,15))
