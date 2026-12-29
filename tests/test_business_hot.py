import unittest

from tools.perf.business_hot import visits, zone_share


class BusinessHot(unittest.TestCase):
    def test_separate_callers_and_windows(self):
        a, b = visits(dict(period=512, counts=[[0x700bdb, 1, 0], [0x749d40, 2, 4]],
                           windows=[dict(frames=4, samples=3), dict(frames=2, samples=4)]))
        self.assertEqual(a['estimatedVisitsPerFrame']['mergeCall'], 128)
        self.assertEqual(a['nsPerMergeCallForHalfMs'], 500000 / 128)
        self.assertEqual(b['estimatedVisitsPerFrame']['mergeEntry'], 1024)
        self.assertIsNone(b['nsPerMergeCallForHalfMs'])

    def test_count_each_zone_once_excluding_idle(self):
        w = dict(samples=120, hits=dict(idle=20, zone=60, js=40))
        profile = dict(windows=[w, w], zones=[[0x700a00, 2, 4], [0x749c00, 8, 7],
                                               [0x749e00, 1, 2], [0x717000, 49, 47]])
        self.assertEqual([row['combinedZonePct'] for row in zone_share(profile)], [11, 13])
        profile['zones'].pop()
        with self.assertRaises(ValueError):
            zone_share(profile)

    def test_duplicate_pc(self):
        with self.assertRaisesRegex(ValueError, 'duplicate PC'):
            visits(dict(counts=[[1, 0, 1], [1, 2, 3]]))
