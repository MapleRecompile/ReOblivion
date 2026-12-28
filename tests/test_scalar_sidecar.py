from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.scalar_sidecar import ROOT, prepare
from tools.perf.scalar_sidecar_soak import instrument, summarize, SAVE, SOAK


class ScalarSidecar(unittest.TestCase):
    @unittest.skipUnless(shutil.which('emcc'), 'requires Emscripten clang')
    def test_private_trial_keeps_original_driver_and_one_shared_cooldown(self):
        with TemporaryDirectory() as folder:
            trial = Path(folder)
            binary = prepare(trial)
            inspect = """import assert from 'node:assert/strict';
              import {readFileSync} from 'node:fs';
              const m=new WebAssembly.Module(readFileSync(0));
              assert.deepEqual(WebAssembly.Module.imports(m).map(i=>i.name).sort(),['advance','charge','memory','run']);
              const memory=new WebAssembly.Memory({initial:2}), bytes=new Uint8Array(memory.buffer);
              bytes.fill(37);
              const noop=()=>0;
              new WebAssembly.Instance(m,{env:{memory,run:noop,advance:noop,charge:noop}});
              assert.ok(bytes.every(n=>n===37));
            """
            subprocess.run(['node', '--input-type=module', '-e', inspect], input=binary, check=True)
            for reverse in (False, True):
                routes = {path: ('text/javascript', (ROOT / path[1:]).read_bytes)
                          for path in ('/tests/host/exterior_worker.mjs', SOAK, SAVE, '/web/host/runtime.mjs',
                                       '/web/host/locals.mjs', '/web/host/startup.mjs')}
                routes['/profile'] = ('application/json', lambda: b'{"path":null}')
                instrument(routes, trial, 30, reverse)
                for path in (SOAK, SAVE, '/web/host/runtime.mjs', '/web/host/startup.mjs'):
                    subprocess.run(['node', '--input-type=module', '--check'], input=routes[path][1](), check=True)
                loop = routes[SOAK][1]()
                self.assertEqual(loop.count(b'batchPoll('), 1)
                self.assertIn(b'driver.run=w.run;', loop)
                self.assertIn(b'pollBatch(n,b,p,trial.enabled())', loop)
                self.assertIn(b'route.driver.sidecarRun=w.run;', routes[SAVE][1]())
                self.assertIn(b"binding.present?undefined:brief", routes['/web/host/startup.mjs'][1]())
                self.assertNotIn(b'@WASM@', routes['/web/host/runtime.mjs'][1]())

    def test_requires_real_sidecar_calls_and_per_frame_entry_accounting(self):
        a = dict(pollTurns=0, idle=0, sideCalls=0)
        b = dict(pollTurns=401, idle=1, sideCalls=101,
                 paired=dict(pattern='ABBABAAB', rows=[[1000, 10, 2, 0, 0]] * 40),
                 timing=dict(intervals=40, ms=40), waitMs=0, yieldMs=0)
        self.assertEqual(summarize([a, b], False)['windows'][0]['candidateEntries'], 200)
        for changed in [dict(idle=0), dict(sideCalls=0), dict(sideCalls=201), dict(pollTurns=402)]:
            with self.subTest(changed=changed), self.assertRaises(ValueError):
                summarize([a, {**b, **changed}], False)
        with self.assertRaises(ValueError):
            summarize([a, b], True)
