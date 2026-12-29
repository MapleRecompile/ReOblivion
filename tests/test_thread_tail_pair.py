import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, path_phases, path_resume, thread_tail_pair as pair


class ThreadTailPair(unittest.TestCase):
    def test_hooks(self):
        with TemporaryDirectory() as folder:
            host = Path(folder)
            path_phases.prepare(host)
            files = routes()
            files['/profile'] = 'application/json', lambda: b'{"path":""}'
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs',
                        '/web/host/locals.mjs', '/web/host/media_graph.mjs'):
                files[key] = 'text/javascript', (ROOT/key[1:]).read_bytes
            lock_soak.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            path_resume.instrument(files)
            diagnostic = files.copy()
            dinput = '/web/host/dinput.mjs'
            diagnostic[dinput] = 'text/javascript', (ROOT/dinput[1:]).read_bytes
            pair.instrument(diagnostic, baseline=True, diagnose=True)
            for name in (pair.SOAK, dinput, '/tools/perf/soak_drift.mjs'):
                subprocess.run(['node', '--input-type=module', '--check'], input=diagnostic[name][1](), check=True)
            self.assertIn(b'rt.tailSelect(0)', diagnostic[pair.SOAK][1]())
            self.assertIn(b'driftKeys(guest,b)', diagnostic[dinput][1]())
            pair.instrument(files)
            self.assertIn(b'w.thread_tail_select(0)', files[lock_soak.RUNTIME][1]())
            self.assertEqual(files[pair.SOAK][1]().count(b'selectTail();'), 3)
            for name in (lock_soak.RUNTIME, pair.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=files[name][1](), check=True)
            with self.assertRaises(ValueError):
                pair.instrument(files)

    def test_balance_and_counters(self):
        for order in pair.PATTERNS:
            modes = [int(order[i%8] == 'B') for i in range(51)]
            w = dict(frameRows=[[21000-1000*x, 50, 500-250*x, 100] for x in modes],
                     tails=[[x, x*10, x, x*4] for x in modes])
            summary = pair.groups([w], order)
            self.assertEqual((summary['groups'], summary['faster']), (2, 2))
            self.assertEqual((summary['medianMs'], summary['residualMs']), (1, .75))
            self.assertEqual((summary['hits'], summary['misses'], summary['equal']), (80, 8, 32))
            with self.assertRaises(ValueError):
                pair.groups([w], order[::-1])
            for i in (0, 40, 50):
                for field, value in ((3, 11), (2, -1), (0, bool(modes[i])), (1, 2**32)):
                    prior = w['tails'][i][field]
                    w['tails'][i][field] = value
                    with self.assertRaises(ValueError):
                        pair.groups([w], order)
                    w['tails'][i][field] = prior
            with self.assertRaises(ValueError):
                pair.groups([dict(w, tails=w['tails'][:-1])], order)
            with self.assertRaises(ValueError):
                pair.groups([dict(w, tails=[[x, 0, 0, 0] for x in modes])], order)

    def test_revalidate_control_and_detect_changed_position(self):
        # Reuse a real lit outdoor run as the surrounding fixture. Synthetic
        # counters exercise the checker only, never report benchmark timings.
        from unittest.mock import patch
        data = json.loads((REPORT/'outdoor-cold-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        data.update(baseline=True, diagnostic=False)
        game = data['reload']
        for i, w in enumerate(game['soak'][1:]):
            w['tails'] = [[int(pair.PATTERNS[i%2][j%8] == 'B'), 0, 0, 0]
                          for j in range(len(w['frameRows']))]
        with patch.object(pair, 'CONTROL', game['wasmSha256']):
            self.assertEqual(pair.verify(data)['pairs'], {})
            for w in game['soak'][1:]:
                for row in w['tails']:
                    row[1] = row[0]*5
            with self.assertRaisesRegex(ValueError, 'active baseline'):
                pair.verify(data)
            data['baseline'] = False
            self.assertEqual(pair.verify(data)['peak']['hits'], 5)
            game['soak'][2]['position'][0] += 28
            with self.assertRaisesRegex(ValueError, 'drift='):
                pair.verify(data)

    def test_recorded_diagnostic(self):
        data = json.loads((REPORT/'thread-tail-diagnostic-120s-1920x1080-9f749201b809-local.json').read_bytes())
        self.assertIs(data['diagnostic'], True)
        self.assertIs(data['baseline'], False)
        trial = pair.verify(data)
        self.assertEqual(trial['trial']['timing']['intervals'], 5319)
        self.assertEqual((trial['peak']['frame'], trial['peak']['hits']), (4515, 371))
        for row, count, equal in zip(trial['pairs'].values(), (58649, 63863), (58649, 63806)):
            self.assertEqual((row['hits'], row['equal'], row['medianHits']), (count, equal, 46))
        self.assertEqual(data['reload']['music']['underruns'], 0)
