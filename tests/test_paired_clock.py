from copy import deepcopy
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import prepare, routes
from tests.test_locked_pair import fixture
from tools.analyze.pe import ROOT
from tools.perf import paired_clock as clock, locked_pair


def sample():
    samples = fixture('source-fixed')
    for i, window in enumerate(samples):
        window['frame'] = i*41
    intervals = []
    for window in samples[1:]:
        pair = window['paired']
        for i, row in enumerate(pair['rows']):
            time = 20000 if i < 32 or i == 40 else 18000 if pair['pattern'][i%8] == 'A' else 16000
            intervals.append([row[0], time])
    return samples, dict(fields=['wallUs','cpuUs'], frames=intervals, parks=[])


class PairClock(unittest.TestCase):
    def test_same_group_boundaries_in_both_orders(self):
        samples, trace = sample()
        counts = locked_pair.verify(samples, 'source-fixed')
        for order, cpu in clock.summarize(samples, trace).items():
            self.assertEqual(cpu['groups'], counts['orders'][order]['groups'])
            self.assertEqual(cpu['medianSavedMs'], 2)
            self.assertEqual(cpu['bFaster'], 1)
            self.assertEqual(cpu['A']['overBudget'], 4)
            self.assertEqual(cpu['B']['overBudget'], 0)
        for i in (0, 40, 41, 80):
            changed = deepcopy(trace)
            changed['frames'][i][0] += 1001
            with self.assertRaisesRegex(ValueError, 'misaligned'):
                clock.summarize(samples, changed)
        with self.assertRaisesRegex(ValueError, 'dimensions'):
            clock.summarize(samples, dict(trace, frames=trace['frames'][:-1]))
        samples[2]['paired']['pattern'] = samples[1]['paired']['pattern']
        with self.assertRaisesRegex(ValueError, 'order'):
            clock.summarize(samples, trace)

    def test_recorded_frame_groups(self):
        from tools.analyze.pe import REPORT
        import json
        data = json.loads((REPORT/'source-fixed-distance-pair-1920x1080-1c13e280d513-local.json').read_bytes())
        result = clock.evidence(data)
        self.assertEqual([result['cpu'][k]['groups'] for k in ('ABBABAAB', 'BAABABBA')], [124, 111])
        data['summary']['probeCoverage']['ABBABAAB']['hits'] -= 1
        with self.assertRaisesRegex(ValueError, 'changed paired report'):
            clock.evidence(data)

    def test_private_clock_tags_without_music_hooks(self):
        files = routes()
        path = locked_pair.ini_soak.PROFILE
        files[path] = ('text/javascript',(ROOT/path[1:]).read_bytes)
        with TemporaryDirectory() as tmp:
            prepare(Path(tmp))
            locked_pair.install(files, Path(tmp), 'source-fixed')
            clock.pump_clock.mark_frames(files, 'test-')
            code = files[locked_pair.SOAK][1]().decode()
        self.assertEqual(code.count('at=tag(frame+1)'), 1)
        self.assertEqual(code.count('start=tag(0)'), 1)
        self.assertNotIn('timedMusic', code)
        self.assertIn('rt.routeSelect', code)
        subprocess.run(['node', '--check', '--input-type=module'], input=code, text=True, check=True)

    def test_transform_coverage_and_engine(self):
        from tools.analyze.pe import REPORT
        import json
        data = json.loads((REPORT/'compose-transform-distance-pair-1920x1080-74bf76f979db-local.json').read_bytes())
        result = clock.evidence(data)
        for order, groups, hits in (('ABBABAAB', 164, 702893), ('BAABABBA', 151, 647074)):
            self.assertEqual(result['cpu'][order]['groups'], groups)
            counts = result['probeCoverage'][order]
            self.assertEqual((counts['attempts'], counts['composed']), (hits, hits))
            self.assertEqual(counts['perFrame'], hits/(groups*4))
        with self.assertRaisesRegex(ValueError, 'unexpected paired run'):
            clock.evidence(dict(data, probe='source-fixed'))
        data['summary']['probeCoverage']['BAABABBA']['composed'] -= 1
        with self.assertRaisesRegex(ValueError, 'changed paired report'):
            clock.evidence(data)

    def test_store_pair_with_identical_run_wrappers(self):
        from tools.analyze.pe import REPORT
        import json
        data = json.loads((REPORT/'store-pair-1920x1080-2d187f4bd9eb-local.json').read_bytes())
        result = clock.evidence(data)
        for order, groups, runs in (('ABBABAAB',157,16553779), ('BAABABBA',156,16467675)):
            self.assertEqual(result['cpu'][order]['groups'], groups)
            self.assertEqual(result['probeCoverage'][order], dict(frames=groups*4,hits=runs,misses=0))
        with self.assertRaisesRegex(ValueError, 'unexpected paired run'):
            clock.evidence(dict(data, probe='direct-region'))

    def test_recorded_direct_region_pair(self):
        from tools.analyze.pe import REPORT
        import json
        data = json.loads((REPORT/'direct-region-pair-1920x1080-2dcf10909a39-local.json').read_bytes())
        stats = clock.evidence(data)
        for order, groups, calls in (('ABBABAAB', 196, 20531188), ('BAABABBA', 200, 21003783)):
            self.assertEqual(stats['cpu'][order]['groups'], groups)
            self.assertEqual(stats['probeCoverage'][order], dict(frames=4*groups, hits=calls, misses=0))
        with self.assertRaisesRegex(ValueError, 'unexpected paired run'):
            clock.evidence(dict(data, probe='source-fixed'))
        data['summary']['probeCoverage']['BAABABBA']['hits'] -= 1
        with self.assertRaisesRegex(ValueError, 'changed paired report'):
            clock.evidence(data)

    def test_cold_table_pair_accounts_for_full_address_misses(self):
        from tools.analyze.pe import REPORT
        import json
        data = json.loads((REPORT/'cold-map-pair-1920x1080-c3333469cd90-local.json').read_bytes())
        result = clock.evidence(data)
        for order, groups, hits, misses in (('ABBABAAB', 149, 14798447, 4458363),
                                            ('BAABABBA', 148, 14525122, 4558269)):
            counts = result['probeCoverage'][order]
            self.assertEqual(result['cpu'][order]['groups'], groups)
            self.assertEqual((counts['frames'], counts['hits'], counts['misses']), (4*groups, hits, misses))
            self.assertAlmostEqual(counts['hitRate'], hits/(hits+misses))
        data['summary']['probeCoverage']['ABBABAAB']['misses'] -= 1
        with self.assertRaisesRegex(ValueError, 'changed paired report'):
            clock.evidence(data)

    def test_recorded_object_pair(self):
        from tools.analyze.pe import REPORT
        import json
        data = json.loads((REPORT/'object-chain-pair-1920x1080-2efa4d6e4038-local.json').read_bytes())
        result = clock.evidence(data)
        for order, groups in (('ABBABAAB', 183), ('BAABABBA', 180)):
            self.assertEqual(result['cpu'][order]['groups'], groups)
            counts = result['probeCoverage'][order]
            self.assertEqual(counts['attempts'], 2551 * groups * 4)
            self.assertEqual(counts['composed'], 2519 * groups * 4)
        with self.assertRaisesRegex(ValueError, 'unexpected paired run'):
            clock.evidence(dict(data, probe='compose'))
        data['summary']['probeCoverage']['ABBABAAB']['attempts'] -= 1
        with self.assertRaisesRegex(ValueError, 'changed paired report'):
            clock.evidence(data)

    def test_pinned_clock_requires_consistent_helper_and_switches(self):
        pin = clock.pinned_lock
        samples, trace = sample()
        for index, sample_row in enumerate(samples):
            sample_row['pinTotals'] = [index*41, 0]
            sample_row['pinRows'] = [] if index == 0 else [
                [1, 0, int(sample_row['paired']['pattern'][i % 8] == 'B')] for i in range(41)]
        data = dict(probe='pinned', preset='distance', lockModes='on', sidecarSha256=pin.DIGEST,
                    probeModes=dict(A='off', B='on'), pinModes=dict(A='off', B='on'),
                    reload=dict(wasmSha256=pin.LEAN_COLD, soak=samples), summary=pin.verify(samples),
                    pairClock=trace)
        result = clock.evidence(data)
        self.assertEqual(result['cpu']['BAABABBA']['medianSavedMs'], 2)
        self.assertEqual(result['pinCoverage']['BAABABBA']['B']['cached'], 4)
        for changed in (dict(sidecarSha256=''), dict(lockModes='off'), dict(pinModes=dict(A='on', B='off'))):
            with self.assertRaisesRegex(ValueError, 'wrong pinned lock helper'):
                clock.evidence(dict(data, **changed))

    def test_recorded_pinned_pair(self):
        from tools.analyze.pe import REPORT
        import json
        data = json.loads((REPORT/'pinned-lock-distance-pair-1920x1080-76eefdad55d6-local.json').read_bytes())
        result = clock.evidence(data)
        for order, groups, a, b in [('ABBABAAB', 176, 57495, 528), ('BAABABBA', 182, 60173, 546)]:
            self.assertEqual(result['cpu'][order]['groups'], groups)
            coverage = result['pinCoverage'][order]
            self.assertEqual([coverage[k]['js'] for k in 'AB'], [a, b])
            self.assertLess(coverage['B']['jsShare'], 0.001)
        data['reload']['soak'][0]['pinTotals'][0] += 1
        with self.assertRaisesRegex(ValueError, 'pin totals disagree'):
            clock.evidence(data)
