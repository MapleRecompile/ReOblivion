import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import routes, prepare
from tools.analyze.pe import ROOT, REPORT
from tools.perf import actor_lookup as trial, approach, ini_soak, lock_soak, opt_soak, outdoor_io, quick_soak


class ActorLookup(unittest.TestCase):
    def test_hooks(self):
        files = routes()
        files['/web/host/media_graph.mjs'] = ('text/javascript', (ROOT/'web/host/media_graph.mjs').read_bytes)
        files[ini_soak.PROFILE] = ('text/javascript', (ROOT/ini_soak.PROFILE[1:]).read_bytes)
        with TemporaryDirectory() as folder:
            host = Path(folder)
            prepare(host)
            lock_soak.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            approach.install(files)
            ini_soak.install(files, 'distance', async_music=True)
            outdoor_io.instrument_timer(files)
            trial.instrument(files)
            code = quick_soak.receipt_snapshots(files[lock_soak.SOAK][1]().decode())
            self.assertEqual(files[lock_soak.RUNTIME][1]().count(b'w.actor_count('), len(trial.FIELDS))
            self.assertEqual(code.count('actorRows.push('), 1)
            subprocess.run(['node', '--input-type=module', '--check'], input=code, text=True, check=True)
            with self.assertRaisesRegex(ValueError, 'actor site'):
                trial.transform('')

    def test_separate_frame_boundaries_and_bad_data(self):
        zero = [0]*len(trial.FIELDS)
        a, b = zero.copy(), zero.copy()
        a[0] = a[2] = b[4] = b[6] = 1
        samples = [dict(frame=0, actorRows=[], actorCounts=zero),
                   dict(frame=2, actorRows=[a, b], actorCounts=[x+y for x, y in zip(a, b)],
                        frameRows=[[12000, 12, 0, 4], [40000, 21, 5, 8]], locks=[14, 19])]
        summary = trial.summarize(samples)
        self.assertEqual(summary['mostLocks']['frame'], 2)
        self.assertEqual(summary['mostCalls']['frame'], 1)
        self.assertEqual(summary['totals']['write'], 1)
        for bad in (True, -1, 2**32, 1):
            a[-1] = bad
            with self.assertRaisesRegex(ValueError, 'actor counters'):
                trial.summarize(samples)
        a[-1] = 0
        a[2] += 1
        with self.assertRaisesRegex(ValueError, 'actor totals'):
            trial.summarize(samples)
        samples[-1]['actorRows'].pop()
        with self.assertRaisesRegex(ValueError, 'misaligned'):
            trial.summarize(samples)

    def test_seven_path_turn(self):
        data = json.loads((REPORT/'actor-lookup-io3-120s-1920x1080-14b7c4995f6a-local.json').read_bytes())
        summary = trial.evidence(data)
        self.assertEqual(summary['mostLocks'], summary['mostCalls'])
        self.assertEqual(summary['mostCalls'], dict(frame=5293, us=131900, wait=0, park=200,
                         locks=53324, **trial.row([1919,0,1919,0,1919,0,1919,0,0,0,0,0])))
        self.assertEqual([w['direct'] for w in summary['windows']], [27037,27525,27395,28429])
        self.assertEqual(summary['totals'], trial.row([110386,0,110386,0,110384,2,110386,0,0,0,0,0]))
        rows = [r for sample in data['reload']['soak'] for r in sample['actorRows']]
        self.assertEqual(len(rows), summary['active'])
        self.assertEqual([i for i,r in enumerate(rows,1) if r[5]], [5317])
        self.assertTrue(all(r[0] == r[2] == r[4]+r[5] == r[6] for r in rows))
