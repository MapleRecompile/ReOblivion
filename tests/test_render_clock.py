import unittest
import subprocess

from tests.test_music_wake import modules
from tools.analyze.pe import ROOT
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
