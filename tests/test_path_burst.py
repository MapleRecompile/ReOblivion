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
