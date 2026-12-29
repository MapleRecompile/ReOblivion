import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, outdoor_io, path_phases, path_resume


class PathResume(unittest.TestCase):
    def test_integrated_hooks(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp)
            path_phases.prepare(host)
            modules = routes()
            media = '/web/host/media_graph.mjs'
            modules['/profile'] = 'application/json', lambda: b'{"path":""}'
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs',
                        '/web/host/locals.mjs', media):
                modules[key] = 'text/javascript', (ROOT/key[1:]).read_bytes
            lock_soak.install(modules, host, timing=True, seconds=120)
            opt_soak.instrument(modules)
            timed = modules.copy()
            outdoor_io.instrument_timer(timed)
            for name in (media, path_resume.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=timed[name][1](), check=True)
            self.assertIn(b'resume.park(service.buffered()?globalThis:undefined)', timed[media][1]())
            self.assertIn(b'timedPromotions:rt.serviceMusic.takeTimers()', timed[path_resume.SOAK][1]())
            path_resume.instrument(modules)
            path_phases.instrument(modules)
            for name in (media, path_resume.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=modules[name][1](), check=True)
            self.assertIn(b'service.boosts=resume.boosts', modules[media][1]())
            self.assertIn(b'rt.serviceMusic.boosts()-priorBoosts', modules[path_resume.SOAK][1]())

    def test_pooled_events_and_time_bounds(self):
        samples = [dict(frame=0),
                   dict(frame=2, parks=[[1, 10, 1], [1, 2, 0]], frameRows=[[500, 1, 0, 11], [200, 1, 0, 0]]),
                   dict(frame=3, parks=[[3, 20001, 1]], frameRows=[[25000, 2, 0, 20003]])]
        self.assertEqual(path_resume.summarize(samples),
                         dict(parks=3, boosts=2, over20ms=1, totalUs=20013, longestUs=20001))
        with self.assertRaises(ValueError):
            path_resume.summarize([dict(frame=0, parks=[[0, 1, 1]]), *samples[1:]])
        for rows in ([[3, 1, 2]], [[2, 1, 0]], [[3, -1, 0]], [[3, 20000, 0], [3, 100, 0]],
                     [[3, 1, True]], [[4, 0, 1]]):
            with self.assertRaises(ValueError):
                path_resume.summarize([*samples[:2], dict(samples[-1], parks=rows)])

    def test_music_pages_in_two_full_runs(self):
        suffix = '-1-distance-120s-1920x1080-76eefdad55d6-local.json'
        a, b = (json.loads((REPORT/('path-'+name+suffix)).read_bytes()) for name in ('phases','resume'))
        result = path_resume.compare(a, b)
        self.assertTrue(result['camera']['comparable'])
        self.assertEqual(result['counters'], dict(parks=50, boosts=44, over20ms=1,
                                                  totalUs=404400, longestUs=21800))
        for name, count in (('before', 6), ('after', 1)):
            self.assertEqual(result[name]['music']['frames'], 44)
            self.assertEqual(result[name]['music']['musicBytes'], 44*65536)
            self.assertEqual(result[name]['music']['over20'], count)
            self.assertEqual(result[name]['other']['over20'], 0)
        b['musicResume']['boosts'] -= 1
        with self.assertRaisesRegex(ValueError, 'boost counters'):
            path_resume.compare(a, b)

    def test_require_consistent_lighting_in_both_runs(self):
        from tools.perf import ini_soak, view_trial
        lit = json.loads((REPORT/'path-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        stored = dict(ini_soak.DISTANCE)
        with path_resume.lighting(True):
            view_trial.verify(lit, True)
            view_trial.check_effects(lit, view_trial.LIGHTING)
        self.assertEqual(stored, ini_soak.DISTANCE)
        regular = json.loads((REPORT/'path-resume-1-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        for reduced in (True, False):
            with self.assertRaises(ValueError):
                path_resume.compare(lit, regular, reduced_lighting=reduced)
            self.assertEqual(stored, ini_soak.DISTANCE)
        lit['ini']['settings']['canopy']['events'].clear()
        with self.assertRaisesRegex(ValueError, 'ambiguous override'):
            view_trial.check_effects(lit, view_trial.LIGHTING)

    def test_combined_exterior_timing_and_page_wait(self):
        from tools.perf import path_trial, stability
        a, b = (json.loads((REPORT/name).read_bytes()) for name in
                ('path-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json',
                 'path-resume-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json'))
        result = path_resume.compare(a, b, reduced_lighting=True)
        self.assertTrue(result['camera']['comparable'])
        self.assertEqual(result['counters']['boosts'], 44)
        self.assertEqual(result['after']['music']['over20'], 2)
        with path_resume.lighting(True), path_trial.configuration('1'):
            stats = stability.analyze(b)
        self.assertEqual(stats['intervals'], 6964)
        self.assertEqual(stats['metrics']['worst10sFps'], [54.9, 54.9])
        self.assertEqual(set(stats['status'].values()), {'fail'})
        self.assertEqual(b['summary']['frames']['all']['overMs']['16.67'], 3788)
        slow = [row for s in b['reload']['soak'][1:] for row in s['demand']['rows'] if row[1]>100000]
        self.assertEqual(slow, [[5010, 101300, 81400, 100, 393216, 0, 0, 0],
                                [5932, 134200, 0, 500, 0, 0, 0, 0]])
