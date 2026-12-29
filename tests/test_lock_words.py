import os
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf import lock_words


class LockWords(unittest.TestCase):
    @unittest.skipUnless(shutil.which('emcc') and shutil.which('node'), 'requires emcc and Node')
    def test_private_helper(self):
        build = Path(os.getenv('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-stack-single/candidate'))
        if not (build/'oblivion.wasm').is_file():
            self.skipTest('requires local Wasm')
        with TemporaryDirectory() as tmp:
            host = Path(tmp).resolve()
            lock_words.prepare(host)
            code = (host/'lock.c').read_text()
            self.assertEqual(code.count('*(Pair*)'), 3)
            self.assertLess(code.index('&& lock_fast('), code.index('if (p && (p==vs || p==ps))'))
            with self.assertRaises(ValueError):
                lock_words.extend(code)
            # Include both provider fallback (competition, recreation, stack
            # overlap, traps) and the dynamic ranges now tested after locks.
            cases = ['lock_cache', 'scalar_sidecar', 'scalar_batch', 'inline_math', 'state_batch']
            env = dict(os.environ, REOBLIVION_SCALAR_BUILD=str(build.resolve()),
                       REOBLIVION_SCALAR_BATCH=str(host))
            subprocess.run(['node', '--test', '--test-concurrency=1',
                            *(f'tests/perf/{name}.mjs' for name in cases)], env=env, cwd=ROOT, check=True)
