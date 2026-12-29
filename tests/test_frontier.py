import argparse
from contextlib import redirect_stderr
from io import StringIO
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import frontier,frontier_walk,play_compact as player
from tools.perf.cold_spike import COLD,COLD_DRIVER,COLD_PREFIX


class Frontier(unittest.TestCase):
    def test_configuration_and_pins(self):
        cli=argparse.ArgumentParser()
        player.add_modes(cli,allow_scan=True)
        self.assertFalse(cli.parse_args([]).frontier)
        self.assertTrue(cli.parse_args(['--frontier']).frontier)
        with redirect_stderr(StringIO()),self.assertRaises(SystemExit):
            cli.parse_args(['--frontier','--zero-stos'])
        def choose(**kw):
            return player.engine_hash(False,False,frontier=True,**kw)
        for flags in ({},{'planes':True},{'scan':True,'zero_stos':True}):
            with self.assertRaises(ValueError):
                choose(**flags)
        self.assertEqual(choose(scan=True),frontier.FRONTIER)
        self.assertEqual(choose(scan=True,lean_engine=True),frontier.LEAN_FRONTIER)
        self.assertEqual(choose(scan=True,cold_spike=True),frontier.FRONTIER)
        driver=dict(source='driver.cpp',sha256=COLD_DRIVER)
        prefix=dict(source='prefix.cpp',sha256=frontier.FRONTIER_PREFIX)
        def checked(d,p):
            return player.scan_objects(dict(objects=[d,p],latePrefix=True),frontier=True)
        self.assertEqual(checked(driver,prefix)['objects'],[driver])
        with self.assertRaises(ValueError):
            checked(driver,dict(prefix,sha256=COLD_PREFIX))
        with self.assertRaises(ValueError):
            checked(dict(driver,sha256=player.ZERO_STOS_DRIVER),prefix)

    def test_walk_window_checks_exact_count_and_wrap(self):
        first=dict(frame=10,pathEnd=[0]*8+[2**32-1,2**32-3])
        end=[40,39,38,1,35,33,28,13,2,7]
        row=[11,*end]
        second=dict(frame=12,pathEnd=end[:8]+[1,4],siteRows=[[60,40,45,47],[50,0,0,0]],
                    pathRows=[row],frameRows=[[250000,30,0,0],[20000,10,0,0]])
        self.assertEqual(frontier_walk.window(first,second)['peak']['skipped'],7)
        for i,value in [(0,10),(0,13),(1,41),(2,22),(3,40),(4,5),(6,37),(7,34),(8,28),(9,8),(10,0)]:
            bad=row.copy()
            bad[i]=value
            with self.subTest(index=i),self.assertRaises(ValueError):
                frontier_walk.window(first,dict(second,pathRows=[bad]))
        for rows in ([],[row,row]):
            with self.assertRaises(ValueError):
                frontier_walk.window(first,dict(second,pathRows=rows))

    def test_differential_records(self):
        checks=json.loads((REPORT/'frontier-checks-local.json').read_bytes())
        self.assertEqual(checks['changed'],['prefix.cpp'])
        for run in [*checks['runs'],checks['instrumented']]:
            self.assertEqual(run['baseline'],COLD)
            self.assertEqual((run['cases'],run['checks'],run['traps']),(1885,2564,50))
        self.assertEqual(checks['instrumented']['candidate'],frontier_walk.WASM)
        self.assertEqual(checks['instrumented']['active'],dict(groups=2217,skipped=33377))
        self.assertEqual(len(checks['runs']),3)
        for run in checks['runs']:
            self.assertEqual(run['candidate'],frontier.FRONTIER)
            self.assertEqual([b['n'] for b in run['bench']],[4,32,256])
        for k in ['hot','cold','spike','traps']:
            self.assertEqual(checks[k]['candidate'],frontier.FRONTIER)
            self.assertEqual(checks[k]['baseline'],player.SCAN)
        hot,cold=checks['hot'],checks['cold']
        self.assertEqual(hot['layout'],hot['candidateLayout'])
        self.assertEqual(sum(r['checks'] for r in hot['results']),100360)
        self.assertTrue(all(r['complete'] and not r['mismatches'] for r in hot['results']))
        self.assertEqual((cold['checks'],cold['mismatches']),(18681,[]))
        for trial in [cold,hot]:
            self.assertEqual(trial['finalGuestFirstDiffPerPage'],[])
        self.assertEqual(checks['spike']['two']['totalCovered'],214)
        self.assertEqual(checks['spike']['two']['missing'],[])
        self.assertEqual(checks['traps']['checks'],128)

    def test_checked_walk_origin_and_skipped_nodes(self):
        from tools import accept_exterior as exterior
        path=REPORT/f'frontier-walk-distance-120s-1920x1080-{frontier_walk.WASM[:12]}-local.json'
        data=json.loads(path.read_bytes())
        result=frontier_walk.analyze(data)
        game=data['reload']
        exterior.check_audio(game,restart=True)
        exterior.check_batches(game['soak'])
        exterior.frame_io_summary(game['soak'])
        self.assertEqual([w['active'] for w in result['walk']],[0,0,0,1])
        peak=result['walk'][-1]['peak']
        self.assertEqual(peak,dict(frame=5065,ms=266.101,parent=24634,cost=24634,distance=24634,
                          initial=1565,expand=23069,root=24634,checked=24634,repeat=2,
                          groups=5088,skipped=256190))
        window=result['locks']['windows'][-1]
        self.assertEqual(window['slowest'],window['busiest'])
        self.assertEqual(peak['frame'],window['busiest']['frame'])
        self.assertEqual(window['busiest']['counts'][1],70381)

    def test_release_walk_record(self):
        from tools import accept_exterior as exterior
        from tools.perf import camera_match,frame_budget,lock_cache,stability
        path=REPORT/f'frontier-distance-120s-1920x1080-{frontier.LEAN_FRONTIER[:12]}-local.json'
        trial=json.loads(path.read_bytes())
        ref=json.loads((REPORT/'resident-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        game=trial['reload']
        self.assertEqual(game['wasmSha256'],frontier.LEAN_FRONTIER)
        self.assertEqual(trial['sidecarSha256'],lock_cache.DIGEST)
        exterior.check_audio(game,restart=True)
        rows=game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        self.assertFalse(any('pathRows' in w or 'siteRows' in w for w in rows))
        self.assertTrue(camera_match.compare(ref,trial)['comparable'])
        metrics=stability.analyze(trial)['metrics']
        self.assertEqual(metrics['worst10sFps'],[50.3,50.3])
        self.assertAlmostEqual(metrics['fps'][0],52.55,places=2)
        budget=frame_budget.budget(rows)
        self.assertEqual((budget['intervals'],budget['received']),(6308,15925248))
        peak=max((r for w in rows[1:] for r in w['demand']['rows']),key=lambda r:r[1])
        self.assertEqual(peak,[5390,248400,100,300,0,0,0,0])
