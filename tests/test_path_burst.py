import json
import subprocess
import unittest

from tests.test_ini_soak import PROBE, routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import ini_soak, path_burst, path_trial, frontier_walk


class PathBurst(unittest.TestCase):
    def test_census(self):
        data = path_burst.analyze()
        peaks = data['importPeaks']+[data['cpuPeak']]
        self.assertEqual([p['searches'] for p in peaks], [0, 0, 0, 77, 94])
        self.assertEqual([p['sharedWrapper'] for p in peaks], [6]*5)
        self.assertEqual(data['sampledRoutes']['0x631dae']['directSamples'], 1)

    def test_reject_incomplete_histograms(self):
        peak = json.loads((REPORT/'spike-cpu-d9d2d7b2943e-100.json').read_bytes())['peak']
        rows = peak['enterReturns']
        for changes in (dict(dropped=1), dict(enterReturns=rows[:-1]),
                        dict(enterReturns=rows+[[0x401010, 1]]), dict(enterReturns=rows[:-1]+rows[:1])):
            with self.assertRaises(ValueError):
                path_burst.census({**peak, **changes})

    def test_disposable_reads_and_analysis(self):
        # Reuse real frame/lock rows only to exercise the report validator.
        data = json.loads((REPORT/f'frontier-walk-distance-120s-1920x1080-{frontier_walk.WASM[:12]}-local.json')
                          .read_bytes())
        for mode in ('0', '1'):
            modules = routes()
            with path_trial.configuration(mode):
                ini_soak.install(modules, 'distance')
            self.assertNotIn('pathing', ini_soak.DISTANCE)
            probe = PROBE.replace("const template='", r"const template='[PathFinding]\r\nbBackgroundPathing=0\r\n")
            probe = probe.replace('const after=grass();',
                                  f"assert.equal(int('pathfinding','bbackgroundpathing'),{mode}); const after=grass();")
            output = json.loads(subprocess.check_output(['node', '--input-type=module'], cwd=ROOT/'web/vfs',
                                input=modules[ini_soak.PROFILE][1]().decode()+probe, text=True))
            data['ini']['settings']['pathing'] = output['iniSettings']['pathing']
            summary = path_trial.analyze(data, mode)
            self.assertEqual(summary['mostLocks']['frame'], 5065)
            with self.assertRaises(ValueError):
                path_trial.analyze(data, '1' if mode == '0' else '0')

    def test_path_trace_integrity(self):
        from tools.perf import path_trace
        first = dict(frame=0, paths=[2, 3], pathRows=[])
        second = dict(frame=3, paths=[6, 5], pathRows=[[1, 4, 0], [3, 0, 2]],
                      frameRows=[[120000, 366, 0, 400], [17000, 365, 0, 0], [18000, 363, 10, 70]],
                      locks=[220000, 5400, 5500])
        result = path_trace.summarize([first, second])
        self.assertEqual((result['activeFrames'], result['main'], result['other']), (2, 4, 2))
        self.assertEqual(result['busiest']['frame'], 1)
        self.assertEqual(result['busiest']['yieldMs'], .4)
        for rows in ([[1, 4, 0]], [[0, 4, 0], [3, 0, 2]], [[3, 0, 2], [1, 4, 0]],
                     [[1, 4, 0], [2, 0, 0], [3, 0, 2]], [[1, 4, -1], [3, 0, 3]]):
            with self.assertRaises(ValueError):
                path_trace.summarize([first, dict(second, pathRows=rows)])

    def test_wasm_path_probe(self):
        import os
        from pathlib import Path
        from tempfile import TemporaryDirectory
        from tools.perf import path_trace
        with TemporaryDirectory() as tmp:
            path_trace.prepare(Path(tmp))
            subprocess.run(['node', '--test', 'tests/perf/path_trace.mjs'], cwd=ROOT, check=True,
                           env=dict(os.environ, REOBLIVION_SCALAR_BATCH=tmp))

    def test_original_path_baseline(self):
        from tools.perf import path_trace
        data = json.loads((REPORT/'path-trace-0-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        trace = path_trace.verify(data, '0')
        self.assertEqual(trace, data['pathTrial'])
        self.assertEqual((trace['main'], trace['other'], trace['activeFrames']), (80, 0, 1))
        self.assertEqual(trace['busiest']['frame'], 4818)
        self.assertEqual(trace['busiest']['locks'], 239644)
        self.assertEqual(trace['busiest']['frame'], trace['slowest']['frame'])

    def test_background_searches_spread_across_frames(self):
        from tools.perf import path_trace
        runs = [json.loads((REPORT/f'path-trace-{mode}-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
                for mode in ('0', '1')]
        comparison = path_trace.compare(*runs)
        self.assertTrue(comparison['comparable'])
        self.assertLess(comparison['maxXY'], 0.26)
        self.assertAlmostEqual(comparison['delta']['longestMs'], -119.901)
        data = runs[1]
        events = [row for window in data['reload']['soak'] for row in window['pathRows']]
        self.assertEqual(events, [[frame, 0, 1] for frame in range(5215, 5294)])
        self.assertEqual(data['pathTrial']['slowest']['frame'], 5215)
        self.assertEqual(data['pathTrial']['slowest']['ms'], 130.5)
        self.assertEqual(data['pathTrial']['mostLocks']['locks'], 74747)
