import json
import subprocess
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from tests.test_lock_soak import prepare, routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import approach, ini_soak, opt_soak, outdoor_io, outdoor_spike, quick_soak
from tools.perf.scalar_soak import SOAK


class OutdoorSpike(unittest.TestCase):
    def test_profile_survives_setup_and_pacing(self):
        files = routes()
        for name in ('/web/host/media_graph.mjs', ini_soak.PROFILE):
            files[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
        with TemporaryDirectory() as folder:
            host = Path(folder)
            prepare(host)
            outdoor_spike.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            approach.install(files)
            ini_soak.install(files, 'distance', async_music=True)
            outdoor_io.instrument_timer(files)
            code = quick_soak.receipt_snapshots(files[SOAK][1]().decode())
            for marker in ("console.profile('walk-spike')", "console.profileEnd('walk-spike')",
                           'at-start>=96000', 'at-start>=108000', 'spike.peak={frame,locks:',
                           'locks:locks.splice(0),spike', 'pageIO=source.stats()'):
                self.assertEqual(code.count(marker), 1)
            subprocess.run(['node', '--input-type=module', '--check'], input=code, text=True, check=True)

    def test_lock_peak_cross_checks_complete_frame_history(self):
        data = json.loads((REPORT/'outdoor-store-pair-io3-120s-1920x1080-ae8bf5ca791f-local.json').read_bytes())
        (low, high), row = outdoor_spike.locate(data)
        self.assertEqual(row, [5307, 152900, 0, 400, 0, 0, 0, 0])
        self.assertTrue(102811 < low < high < 102812)
        last = data['reload']['soak'][-1]
        row[2] += 1
        with self.assertRaisesRegex(ValueError, 'timing mismatch'):
            outdoor_spike.locate(data)
        row[2] -= 1
        data['reload']['soak'][1]['locks'][0] = 54096
        with self.assertRaisesRegex(ValueError, 'invalid late lock peak'):
            outdoor_spike.locate(data)
        last['locks'].pop()
        with self.assertRaisesRegex(ValueError, 'incomplete lock series'):
            outdoor_spike.locate(data)

    def test_peak_interior_excludes_uncertain_ticks(self):
        spike = dict(first=4700, last=5299, begin=96000, armed=96002, end=108000, closed=108012,
                     leading=[96002, 96012], trailing=[108000, 108010],
                     peak=dict(frame=5000, endMs=102150, locks=60000))
        peak = dict(frame=5000, ms=150, locks=60000)
        profile = dict(elapsedUs=12012000, labels=[['js','spike_anchor.mjs'], ['zone','00401000'],
                                                    ['router','run'], ['idle','idle']],
                       ticks=[[3000,0],[6000,0],[11000,0],[5500000,1],[6000000,3],[6010000,2],
                              [6149999,3],[6500000,1],[12001000,0],[12005000,0],[12009000,0]])
        result = outdoor_spike.slices(spike, peak, profile)
        self.assertEqual(result['during']['hits'], {'router':1})
        self.assertEqual(result['before']['hits'], {'zone':1})
        self.assertEqual(result['after']['hits'], {'zone':1})
        for changed in (dict(peak, frame=5001), dict(peak, locks=5000), dict(peak, ms=12)):
            with self.assertRaisesRegex(ValueError, 'outside CPU window'):
                outdoor_spike.slices(spike, changed, profile)
        for tick in ([100000,0], [12010000,4], [13000000,0]):
            with self.assertRaisesRegex(ValueError, 'invalid CPU tick'):
                outdoor_spike.slices(spike, peak, dict(profile, ticks=profile['ticks']+[tick]))

    def test_named_worker_peak(self):
        data = json.loads((REPORT/'outdoor-spike-173-io3-120s-1920x1080-f4c42011dcec-local.json').read_bytes())
        self.assertEqual(data['wasm'], outdoor_spike.compose_cold.COMBINED_TRANSFORM)
        self.assertEqual(data['spike']['peak']['frame'], data['peak']['frame'])
        self.assertEqual(data['demand'], [5844, 152100, 0, 200, 0, 0, 0, 0])
        self.assertEqual(data['music']['underruns'], 0)
        for name in ('before', 'during', 'after'):
            part = data[name]
            self.assertEqual(sum(part['hits'].values()), part['samples'])
            self.assertLess(part['startUs'], part['endUs'])
        during = data['during']
        self.assertEqual(during['samples'], 669)
        self.assertEqual(during['hits']['unit'], 168)
        self.assertIn(['unit', '00630000', 25], during['top'])
        self.assertLess(data['before']['endUs'], during['startUs'])
        self.assertLess(during['endUs'], data['after']['startUs'])
