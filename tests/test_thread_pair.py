"""Drive the real EnterCriticalSection and GetCurrentThreadId continuations."""
import os
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.scalar_batch import ROOT


class ThreadPair(unittest.TestCase):
    @unittest.skipUnless(shutil.which('node') and shutil.which('emcc'), 'requires Node and emcc')
    def test_guest_thread_pair(self):
        build = Path(os.environ.get('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-thread-pair/candidate'))
        if not (build/'oblivion.wasm').is_file() or not (ROOT/'generated/post/initializers/initializers.json').is_file():
            self.skipTest('requires existing thread-pair engine and generated/post')
        from tools.perf.thread_pair import prepare

        with TemporaryDirectory() as folder:
            host = Path(folder).resolve()
            prepare(host)
            env = dict(os.environ, REOBLIVION_SCALAR_BATCH=str(host),
                       REOBLIVION_SCALAR_BUILD=str(build.resolve()))
            subprocess.run(['node', '--test', 'tests/perf/thread_pair.mjs'],
                           env=env, cwd=ROOT, check=True)
