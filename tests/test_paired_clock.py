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
