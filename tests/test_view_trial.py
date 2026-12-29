import json
import subprocess
import unittest

from tests.test_ini_soak import PROBE, routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import ini_soak, path_trial, view_trial


class ViewTrial(unittest.TestCase):
    def test_config_restoration(self):
        before = dict(ini_soak.DISTANCE)
        with view_trial.configuration(), path_trial.configuration('1'):
            self.assertEqual(ini_soak.DISTANCE['pathing'][-1], '1')
            self.assertEqual(ini_soak.DISTANCE['land'], ('LOD', 'bDisplayLODLand', '0'))
        self.assertEqual(ini_soak.DISTANCE, before)

    def test_read_override_and_comparison(self):
        modules = routes()
        with view_trial.configuration(), path_trial.configuration('1'):
            ini_soak.install(modules, 'distance')
        probe = PROBE.replace(r'[LOD]\r\nfLOD', r'[LOD]\r\nbDisplayLODLand=1\r\nfLOD')
        probe = probe.replace('const after=grass();', """
assert.equal(int('LOD','bDisplayLODLand'),0);
assert.equal(int('LOD','bDisplayLODLand','Oblivion.ini'),9);
const after=grass();""")
        source = modules[ini_soak.PROFILE][1]().decode()+probe
        output = subprocess.check_output(['node', '--input-type=module'], cwd=ROOT/'web/vfs', input=source, text=True)
        rows = json.loads(output)['iniSettings']
        # Use a recorded frame series on both sides to isolate the validator.
        path = REPORT/'path-trace-1-distance-120s-1920x1080-76eefdad55d6-local.json'
        baseline = json.loads(path.read_bytes())
        candidate = json.loads(path.read_bytes())
        settings = candidate['ini']['settings']
        settings.update(land=rows['land'])
        result = view_trial.compare(baseline, candidate)
        self.assertTrue(result['comparable'])
        self.assertEqual(result['delta']['fps'], 0)
        with self.assertRaises(ValueError):
            view_trial.compare(baseline, dict(candidate, pathPhases={}))
        settings['land']['events'][0]['stored'] = '0'
        with self.assertRaises(ValueError):
            view_trial.compare(baseline, candidate)
        settings['land']['events'][0]['stored'] = '1'
        settings['land']['applied'] = 0
        with self.assertRaises(ValueError):
            view_trial.compare(baseline, candidate)
        self.assertNotIn('land', ini_soak.DISTANCE)
