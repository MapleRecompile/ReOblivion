import json
import subprocess
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from tests.test_lock_soak import routes, prepare
from tools.analyze.pe import ROOT, REPORT
from tools.perf import (approach, ini_soak, lock_soak, opt_soak, outdoor_cpu as trial,
                        outdoor_io, quick_soak, soak_cpu)
from tools.perf.scalar_soak import SOAK


class OutdoorCPU(unittest.TestCase):
    def test_same_sampling_hooks_in_all_four_windows(self):
        files = routes()
        files['/web/host/media_graph.mjs'] = ('text/javascript', (ROOT/'web/host/media_graph.mjs').read_bytes)
        files[ini_soak.PROFILE] = ('text/javascript', (ROOT/ini_soak.PROFILE[1:]).read_bytes)
        with TemporaryDirectory() as folder:
            host = Path(folder)
            prepare(host)
            soak_cpu.instrument(files)
            lock_soak.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            approach.install(files)
            ini_soak.install(files, 'distance', async_music=True)
            outdoor_io.instrument_timer(files)
            code = quick_soak.receipt_snapshots(files[SOAK][1]().decode())
            for marker in ("console.profile('walk-steady')", "console.profileEnd('walk-steady')",
                           'cpu=undefined', 'const demand=pages?.take(),pageIO=source.stats()'):
                self.assertEqual(code.count(marker), 1)
            subprocess.run(['node', '--input-type=module', '--check'], input=code, text=True, check=True)
        for interval in (True, 99, 2001, 733.5):
            with self.assertRaisesRegex(ValueError, 'sampling interval'):
                trial.run(None, None, None, None, interval)

    def test_held_counts_do_not_choose_the_training_set(self):
        def sample(name, count):
            return dict(samples=count*2+1, gaps=0, rows=[['zone', name, count, count], ['idle','idle',1,0]])
        profiles = [sample('00401000', 10), sample('00402000', 8),
                    sample('00403000', 100), sample('00402000', 2)]
        rank = trial.coverage(profiles)
        self.assertEqual(rank['active'], [20, 16, 200, 4])
        self.assertEqual(rank['coverage']['10'], [20, 16, 0, 4])
        self.assertEqual(rank['top'][0], ['00401000', 20, 0, 0, 0])
        with self.assertRaisesRegex(ValueError, 'half windows'):
            trial.histogram(dict(profiles[0], samples=25))
        with self.assertRaisesRegex(ValueError, 'CPU leaf'):
            trial.histogram(dict(profiles[0], rows=profiles[0]['rows']*2))
        with self.assertRaisesRegex(ValueError, 'CPU windows'):
            trial.coverage(profiles[:3])

    def test_combined_transform_turn(self):
        result = json.loads((REPORT/'outdoor-cpu-733-io3-120s-1920x1080-f4c42011dcec-local.json').read_bytes())
        report = trial.evidence(result)
        top = report['ranking']['top'][0]
        self.assertEqual(top, ['004d8200', 301, 315, 296, 310])
        self.assertEqual(sum(report['ranking']['active']), 51619)
        self.assertEqual(sum(w['hits']['router'] for w in report['windows']), 7148)
        self.assertEqual([w['hot']['zone']['top'][0][0] for w in report['windows']], [top[0]]*4)
        fourth = report['windows'][-1]
        self.assertTrue(fourth['first'] < result['pathTrial']['mostLocks']['frame'] <= fourth['last'])
        self.assertEqual(result['reload']['music']['underruns'], 0)
        result['cpuLeaves'][1]['interval'] += 1
        with self.assertRaisesRegex(ValueError, 'invalid outdoor profile window'):
            trial.evidence(result)
