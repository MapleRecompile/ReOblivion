from contextlib import contextmanager
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.perf import scalar_sidecar_soak as soak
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
                instrument(routes, trial, 60 if reverse else 30, reverse, alternate=reverse)
                for path in (SOAK, SAVE, '/web/host/runtime.mjs', '/web/host/startup.mjs'):
                    subprocess.run(['node', '--input-type=module', '--check'], input=routes[path][1](), check=True)
                loop = routes[SOAK][1]()
                self.assertEqual(b"pattern=pattern==='ABBABAAB'?" in loop, reverse)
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

    def test_both_orders_check_each_window_and_reject_swapped_start(self):
        a = dict(pollTurns=0, idle=0, sideCalls=0)
        def sample(index, pattern):
            return dict(pollTurns=401*index, idle=index, sideCalls=101*index,
                        paired=dict(pattern=pattern, rows=[[1000, 10, 2, 0, 0]] * 40),
                        timing=dict(intervals=40, ms=40), waitMs=0, yieldMs=0)
        for reverse in (False, True):
            first, second = ('BAABABBA', 'ABBABAAB') if reverse else ('ABBABAAB', 'BAABABBA')
            rows = [a, sample(1, first), sample(2, second)]
            self.assertEqual(set(summarize(rows, reverse, True)['orders']), {first, second})
            with self.assertRaises(ValueError):
                summarize(rows, not reverse, True)

    def test_wrong_digest_stops_before_launch_and_cleans_failed_trial(self):
        @contextmanager
        def compact():
            with TemporaryDirectory() as temp:
                yield dict(REOBLIVION_PLAY_DISPATCH=temp)
        with patch.object(soak.scalar_sidecar, 'prepare', return_value=b'invalid') as built, \
                patch.object(soak, 'player_env', side_effect=compact) as player, \
                patch.object(soak.quick_soak, 'check') as check:
            with self.assertRaisesRegex(ValueError, 'unverified scalar'):
                soak.run(None, None, '', 60, False, True)
            player.assert_not_called()
            with patch.object(soak, 'SIDECAR', sha256(b'invalid').hexdigest()), \
                    patch.object(soak.exterior, 'digest', return_value=soak.STACK) as digest:
                with self.assertRaisesRegex(ValueError, 'wrong single-entry engine'):
                    soak.run(None, None, '', 60, False, True)
                check.assert_not_called()
                digest.return_value = soak.COMPACT
                check.side_effect = RuntimeError('test interruption')
                with self.assertRaisesRegex(RuntimeError, 'test interruption'):
                    soak.run(None, None, '', 60, False, True)
                self.assertFalse(check.call_args.args[3].exists())
            self.assertTrue(all(not call.args[0].exists() for call in built.call_args_list))
