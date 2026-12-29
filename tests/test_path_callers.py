import json
import subprocess
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, path_callers


class PathCallers(unittest.TestCase):
    def test_helper(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp)
            path_callers.prepare(host)
            modules = routes()
            modules['/profile'] = 'application/json', lambda: b'{"path":""}'
            for name in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs', '/web/host/locals.mjs'):
                modules[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
            lock_soak.install(modules, host, timing=True, seconds=120)
            opt_soak.instrument(modules)
            path_callers.instrument(modules)
            for name in (lock_soak.RUNTIME, path_callers.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=modules[name][1](), check=True)
            source = modules[lock_soak.RUNTIME][1]().decode()
            begin = source.index('  const pathClock=')
            end = source.index('  function advance(thread,pc)', begin)
            harness = (ROOT/'tests/perf/path_callers.mjs').read_text()
            subprocess.run(['node', '--input-type=module', '-', str(host/'lock.wasm')],
                           input=source[begin:end]+harness, text=True, check=True)

    def test_intervals(self):
        marks = [[100, 5, 1, 1, 0], [200, 6, 1, 10, 1], [1700, 1, 1, 50, 4]]
        rows = [[240, 1, 0x4d0ffb], [490, 2, 0x63474d], [720, 3, 0x63474d], [900, 1, 0x4d0ffb]]
        points = [[0x631e04, 0], [0x631e04, 0], [0x631dee, 4]]
        trace = dict(frame=2, points=points, rows=rows)
        result = path_callers.profile(marks, trace)
        self.assertEqual(result['totals'], dict(us=1500, gaps=1, locks=40, lookups=3, checkUs=230, queueChecks=1))
        self.assertEqual(result['sites'][0], dict(site='thread@0x4d0ffb', hits=2, gaps=1, coverageUs=1500, slow=1))
        self.assertEqual(result['intervals'][0]['us'], 800)
        for bad in [dict(rows=rows[:-1]), dict(rows=rows[::-1]), dict(points=points[:-1]),
                    dict(points=[points[0], [0x637779, 0], points[2]])]:
            with self.assertRaises(ValueError):
                path_callers.profile(marks, dict(trace, **bad))

    def test_first_search_routes_and_adjacent_calls(self):
        data = json.loads((REPORT/'path-callers-1-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        result = path_callers.evidence(data)
        self.assertEqual(result['submissions'], {'0x631dee':164, '0x631160':1})
        totals = result['totals']
        self.assertEqual((totals['queueChecks'], totals['queueRemovals']), (1181, 1177))
        work = result['workloads']
        for name in ('us', 'locks', 'gaps'):
            self.assertEqual(sum(w[name] for w in work.values()), totals[name])
        self.assertEqual((totals['us'], totals['gaps']), (102000, 163))
        self.assertEqual(sum(w['visits'] for w in work.values()), totals['listPairs'])
        self.assertEqual(totals['listPairs'], 1248)
        self.assertEqual(work['15+'], dict(gaps=24, visits=672, locks=10333, us=35500, maxUs=4700))
        self.assertEqual(work['inventory']['us'], 14800)
        self.assertFalse(any(row['site'].startswith(('listAlloc@', 'listFree@'))
                             and not row['site'].endswith('@0x0') for row in result['sites']))

    def test_split_calls_are_not_pairs(self):
        marks = [[100, 5, 1, 0, 0], [200, 6, 1, 1, 0], [600, 1, 1, 8, 0]]
        rows = [[210, 1, 0x5f614e], [220, 6, 0], [230, 1, 0x5f614e], [250, 7, 0],
                [260, 2, 0x63474d], [270, 3, 0x63474d], [280, 4, 0x642af3], [290, 5, 0x642af3]]
        trace = dict(frame=2, points=[[0x631e04, 0], [0x631e04, 0], [0x631dee, len(rows)]], rows=rows)
        result = path_callers.profile(marks, trace)
        self.assertNotIn('queueRemovals', result['totals'])
        self.assertNotIn('listPairs', result['totals'])
        self.assertEqual(result['workloads']['0-4']['visits'], 2)
        rows[3][1] = 9
        with self.assertRaisesRegex(ValueError, 'inventory cutoff'):
            path_callers.profile(marks, trace)

    def test_identity_overlap_and_missing_values(self):
        marks = [[0, k] for k in [1, 2, 5, 7, 1, 2, 5, 6]]
        trace = dict(marks=[1, 0, 1, 0, 2, 0, 2, 0],
                     rows=[[0, 1, 0x5f614e], [0, 2, 0x63474d], [0, 4, 0x63475d],
                           [0, 1, 0x5f614e], [0, 1, 0x4d0ffb]], activityIds=[3, 3, 3, 3, 0])
        stats = path_callers.object_profile(marks, trace)
        self.assertEqual(stats['submit'], dict(calls=2, distinct=2, peak=1, inSubmissions=2))
        self.assertEqual(stats['callerESI'], dict(calls=2, distinct=1, peak=2, inSubmissions=0))
        self.assertEqual(stats['checkedVisits'], 1)
        self.assertTrue(stats['sameOrder'])
        for values in [[3, 0, 3, 3, 0], [3, 3, 3, 3, 1], [4, 4, 4, 4, 0], [3, 3]]:
            with self.assertRaises(ValueError):
                path_callers.object_profile(marks, dict(trace, activityIds=values))

    def test_combined_identity_record(self):
        from tools.perf import path_resume, path_trial, stability
        data = json.loads((REPORT/'path-identities-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        result = path_callers.evidence(data)
        ids = result['identities']
        self.assertEqual(result['totals']['gaps'], 166)
        self.assertEqual(result['totals']['us'], 91000)
        for key, n, shared in [('submit', 168, 168), ('collect', 168, 168), ('callerESI', 1277, 168),
                               ('checks', 1208, 99), ('removals', 1202, 93)]:
            self.assertEqual(ids[key], dict(calls=n, distinct=n, peak=1, inSubmissions=shared))
        self.assertTrue(ids['sameOrder'] and ids['submittedInVisitOrder'])
        self.assertEqual(ids['nextVisitAfterCheck'], 1208)
        self.assertEqual(ids['nextVisitAfterRemoval'], 1202)
        with path_resume.lighting(True), path_trial.configuration('1'):
            self.assertEqual(stability.analyze(data)['metrics']['worst10sFps'], [54.2, 54.2])
        data['musicResume']['boosts'] += 1
        with self.assertRaisesRegex(ValueError, 'changed music parks'):
            path_callers.evidence(data)
