"""Exercise a disposable inline math helper against an existing engine."""
import os
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.scalar_batch import ROOT


class InlineMath(unittest.TestCase):
    @unittest.skipUnless(shutil.which('node') and shutil.which('emcc'), 'requires Node and emcc')
    def test_guest_math_dispatch(self):
        build = Path(os.environ.get('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-refscan-late/candidate'))
        if not (build/'oblivion.wasm').is_file() or not (ROOT/'generated/post/initializers/initializers.json').is_file():
            self.skipTest('requires existing reference scan engine and generated/post')
        from tools.perf.inline_math import prepare

        with TemporaryDirectory() as folder:
            host = Path(folder).resolve()
            prepare(host)
            env = dict(os.environ, REOBLIVION_SCALAR_BATCH=str(host),
                       REOBLIVION_SCALAR_BUILD=str(build.resolve()))
            subprocess.run(['node', '--test', 'tests/perf/inline_math.mjs'],
                           env=env, cwd=ROOT, check=True)
