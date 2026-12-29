import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, outdoor_io, path_lists, path_resume, quick_soak


class PathLists(unittest.TestCase):
    def test_helper(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp).resolve()
            path_lists.prepare(host)
            files = routes()
            files['/profile'] = 'application/json', lambda: b'{"path":""}'
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs',
                        '/web/host/locals.mjs', '/web/host/media_graph.mjs'):
                files[key] = 'text/javascript', (ROOT/key[1:]).read_bytes
            lock_soak.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            io3 = files.copy()
            outdoor_io.instrument_timer(io3)
            path_lists.instrument(io3, True)
            io3['/profile'] = 'application/json', lambda: b'{"files":[{"bytes":68192}],"frameIO":true}'
            quick_soak.audio_routes(io3)
            profile = json.loads(io3['/profile'][1]())
            self.assertEqual((profile['ioWindow'], profile['pace']), (3, 'balanced-audio'))
            code = io3[path_lists.SOAK][1]()
            for item in (b'rt.listsMode(true)', b'timedPromotions:', b'pageIO:', b'parks:parks.splice(0)'):
                self.assertEqual(code.count(item), 1)
            for key in (path_lists.SOAK, '/web/host/media_graph.mjs'):
                subprocess.run(['node', '--input-type=module', '--check'], input=io3[key][1](), check=True)
            path_resume.instrument(files)
            path_lists.instrument(files, True)
            for key in (lock_soak.RUNTIME, path_lists.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=files[key][1](), check=True)
            build = Path(os.getenv('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-stack-single/candidate'))
            if not (build/'oblivion.wasm').is_file():
                self.skipTest('requires the local guest build')
            env = dict(os.environ, REOBLIVION_LIST_HOST=str(host), REOBLIVION_SCALAR_BUILD=str(build))
            subprocess.run(['node', '--test', 'tests/perf/path_lists.test.mjs'], cwd=ROOT, env=env, check=True)

    def test_rows(self):
        first = dict(frame=0, lists=[0, 0, 0], listRows=[])
        last = dict(frame=1, lists=[3, 4, 10], listRows=[[1, 3, 4, 10]], locks=[14], frameRows=[[31000]])
        self.assertEqual(path_lists.summarize([first, last], True)['peak']['ms'], 31)
        for changed in (dict(locks=[13]), dict(lists=[1, 4, 10]), dict(listRows=[[1, 3, 4, 449]])):
            with self.assertRaises(ValueError):
                path_lists.summarize([first, last | changed], True)

    def test_io3_replay(self):
        # Use a previously verified timing report as the shape of a disabled
        # run. Add synthetic list counters only to this private in-memory copy.
        data = json.loads((REPORT/'outdoor-cold-timer-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        rows = data['reload']['soak']
        for sample in rows:
            sample.update(lists=[0, 0, 0], listRows=[])
        data.update(listsEnabled=False, listsIO3=True, sidecarSha256=path_lists.DIGEST,
                    listSummary=path_lists.summarize(rows, False))
        self.assertEqual(path_lists.evidence(data)['timers'], [9, 10, 10, 8])
        with self.assertRaisesRegex(ValueError, 'different list trial'):
            path_lists.evidence(dict(data, listsIO3=False))
        with self.assertRaisesRegex(ValueError, 'changed list summary'):
            path_lists.evidence(dict(data, listSummary={}))
        rows[1]['timedPromotions'] = -1
        with self.assertRaisesRegex(ValueError, 'invalid timed promotion'):
            path_lists.evidence(data)

    def test_measured_lists_and_demand(self):
        from tools.perf import camera_match, path_trial
        baseline, data = [json.loads((REPORT/name).read_bytes()) for name in (
            'outdoor-cold-async-rss-io3-120s-1920x1080-76eefdad55d6-local.json',
            'path-lists-async-rss-io3-120s-1920x1080-76eefdad55d6-local.json')]
        report = path_lists.evidence(data)
        self.assertIs(data['listsEnabled'], True)
        self.assertIs(data['listsIO3'], True)
        self.assertEqual(report['timing']['intervals'], 6479)
        self.assertEqual(report['lists']['totals'], [12796, 13268, 30721])
        self.assertEqual(report['lists']['activeFrames'], 7)
        peak = report['lists']['peak']
        self.assertEqual(peak['frame'], data['pathTrial']['mostLocks']['frame'])
        self.assertEqual((peak['frame'], peak['count']+peak['filtered'], peak['locks']),
                         (5547, 26023, 115604))
        self.assertEqual(report['budget']['received'], 14087064)
        self.assertEqual(data['reload']['music']['underruns'], 0)
        with path_resume.lighting(True), path_trial.configuration('1'):
            camera = camera_match.compare(baseline, data)
        self.assertTrue(camera['comparable'])
        self.assertLess(camera['maxXY'], .78)
        with self.assertRaisesRegex(ValueError, 'unexpected list coverage'):
            path_lists.evidence(dict(data, listsEnabled=False))
        with self.assertRaisesRegex(ValueError, 'unexpected player build'):
            path_lists.evidence(dict(data, sidecarSha256=baseline['sidecarSha256']))
