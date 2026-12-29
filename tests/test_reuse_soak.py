import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import reuse_soak, sound_windows


class ReuseSoak(unittest.TestCase):
    def test_real_calls_eviction_age_and_audio_window_counts(self):
        data = json.loads((REPORT/'lock-reuse-sounds-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        proof = reuse_soak.evidence(data)
        ordinary = proof['lockReuse']['ordinary']
        self.assertEqual(ordinary['site6f1a3f']['cold'], 1152140)
        self.assertEqual(ordinary['site6f1a3f']['older'], 1122711)
        self.assertEqual(ordinary['fixedAd7f00']['last4'], 334133)
        self.assertEqual(ordinary['fixedAd7f00']['cold'], 345773)
        start, turn = (proof['soundWindows'][k] for k in ('startup', 'soak'))
        self.assertEqual((start['calls'], start['large'], start['fewer']), (400, 1, 0))
        self.assertEqual((turn['calls'], turn['resident'], turn['large']), (875, 807, 0))
        self.assertEqual((turn['slices'], turn['oldWindows'], turn['newWindows']), (68, 68, 68))
        self.assertEqual(sound_windows.locality(data['reload']['soak']),
                         dict(groups=30, pairs=38, actual=68, joined=59, fullReads=47, nextPages=94, unused=11))
        data['soundWindows']['soak']['fewer'] += 1
        with self.assertRaisesRegex(ValueError, 'changed reuse counters'):
            reuse_soak.evidence(data)
