import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes
from tests.test_locked_pair import fixture
from tools.analyze.pe import ROOT
from tools.perf import pinned_lock as trial


class PinnedLock(unittest.TestCase):
    def test_pairs(self):
        samples = fixture('priority')
        for i, window in enumerate(samples):
            window['pinTotals'] = [41*i, 0]
            window['pinRows'] = [] if not i else [
                [1, 0, int(window['paired']['pattern'][n % 8] == 'B')] for n in range(41)]
        self.assertEqual(len(trial.verify(samples)['pinCoverage']), 2)
        samples[1]['pinRows'][0][2] ^= 1
        with self.assertRaisesRegex(ValueError, 'pin mode'):
            trial.verify(samples)

    def test_imports(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp).resolve()
            trial.prepare(host)
            files = routes()
            path = trial.ini_soak.PROFILE
            files[path] = 'text/javascript', (ROOT/path[1:]).read_bytes
            trial.install(files, host)
            code = files[trial.SOAK][1]()
            self.assertEqual(code.count(b'rt.pinLock(trial.enabled());'), 2)
            subprocess.run(['node', '--check', '--input-type=module'], input=code, check=True)
            build = Path(os.getenv('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-locks/cold')).resolve()
            if not (build/'oblivion.wasm').exists():
                self.skipTest('requires local lean cold engine')
            self.assertEqual(trial.quick_soak.digest(build/'oblivion.wasm'), trial.LEAN_COLD)
            subprocess.run(['node', 'tests/perf/pinned_lock.mjs', host, build], cwd=ROOT, check=True)
            subprocess.run(['node', '--test', 'tests/perf/lock_cache.mjs'], cwd=ROOT, check=True,
                           env=dict(os.environ, REOBLIVION_SCALAR_BATCH=str(host), REOBLIVION_SCALAR_BUILD=str(build)))
