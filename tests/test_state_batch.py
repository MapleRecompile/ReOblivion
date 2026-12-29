"""Use an existing engine with the disposable state-batch scripts."""
import os
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.scalar_batch import ROOT


class StateBatch(unittest.TestCase):
    @unittest.skipUnless(shutil.which('node') and shutil.which('emcc'), 'requires Node and emcc')
    def test_real_guest_and_com(self):
        build = Path(os.environ.get('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-refscan-late/candidate'))
        if not (build/'oblivion.wasm').is_file() or not (ROOT/'generated/post/initializers/initializers.json').is_file():
            self.skipTest('requires an existing reference scan engine and generated/post')
        from tools.perf.state_batch import prepare

        with TemporaryDirectory() as folder:
            host = Path(folder).resolve()
            prepare(host)
            env = dict(os.environ, REOBLIVION_SCALAR_BATCH=str(host),
                       REOBLIVION_SCALAR_BUILD=str(build.resolve()))
            subprocess.run(['node', '--test', 'tests/perf/state_batch.mjs'],
                           env=env, cwd=ROOT, check=True)
