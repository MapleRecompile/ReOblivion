import json
import subprocess
import unittest

from tests.test_ini_soak import PROBE, routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import ini_soak, path_trial, view_trial


class ViewTrial(unittest.TestCase):
    def test_config_bounds_and_restoration(self):
        before = dict(ini_soak.DISTANCE)
        for invalid in (True, 1999, 10001, 5000.0, '5000'):
            with self.assertRaises(ValueError):
                view_trial.configuration(invalid)
        for far in (2000, 5000, 10000):
            with view_trial.configuration(far), path_trial.configuration('1'):
                self.assertEqual(ini_soak.DISTANCE['far'], ('Display', 'fFarDistance', f'{far}.0000'))
                self.assertEqual(ini_soak.DISTANCE['pathing'][-1], '1')
                self.assertEqual(ini_soak.DISTANCE['land'], ('LOD', 'bDisplayLODLand', '0'))
            self.assertEqual(ini_soak.DISTANCE, before)

    def test_read_override_and_comparison(self):
        modules = routes()
        with view_trial.configuration(5000), path_trial.configuration('1'):
            ini_soak.install(modules, 'distance')
        probe = PROBE.replace(r'[Display]\r\nbDoTall', r'[Display]\r\nfFarDistance=10000.0000\r\nbDoTall')
        probe = probe.replace(r'[LOD]\r\nfLOD', r'[LOD]\r\nbDisplayLODLand=1\r\nfLOD')
        probe = probe.replace('const after=grass();', """
assert.equal(int('LOD','bDisplayLODLand'),0);
assert.equal(int('LOD','bDisplayLODLand','Oblivion.ini'),9);
const n=call('GetPrivateProfileStringA',[put(0,'Display'),put(1,'fFarDistance'),
  0,0x18000,64,put(2,userIni)]).eax;
assert.equal(new TextDecoder().decode(guest.slice(0x18000,0x18000+n)),'5000.0000');
const after=grass();""")
        source = modules[ini_soak.PROFILE][1]().decode()+probe
        output = subprocess.check_output(['node', '--input-type=module'], cwd=ROOT/'web/vfs', input=source, text=True)
        rows = json.loads(output)['iniSettings']
        # Use a recorded frame series on both sides to isolate the validator.
        path = REPORT/'path-trace-1-distance-120s-1920x1080-76eefdad55d6-local.json'
        baseline = json.loads(path.read_bytes())
        candidate = json.loads(path.read_bytes())
        settings = candidate['ini']['settings']
        settings.update(land=rows['land'], far=rows['far'])
        result = view_trial.compare(baseline, candidate, 5000)
        self.assertTrue(result['comparable'])
        self.assertEqual(result['delta']['fps'], 0)
        with self.assertRaises(ValueError):
            view_trial.compare(baseline, candidate, 6000)
        settings['land']['applied'] = 0
        with self.assertRaises(ValueError):
            view_trial.compare(baseline, candidate, 5000)
        self.assertNotIn('land', ini_soak.DISTANCE)
