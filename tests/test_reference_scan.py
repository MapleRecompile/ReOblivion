"""Regression checks for the archived reference-loop evidence, no local engine needed."""
import unittest

from tools.perf.reference_scan import branch_samples, observations


class ReferenceScan(unittest.TestCase):
    def test_pair_limit_counts_decrements_only(self):
        result = observations()
        self.assertEqual(result['frames'], 38)
        self.assertEqual(result['order'], ['93443a', '934463', '93452b'])
        self.assertEqual(result['minCounts'], [6690, 7034, 344])
        self.assertEqual(result['maxCounts'], [6807, 7157, 350])
        self.assertEqual(result['medianPairCeiling'], 6690)
        self.assertAlmostEqual(result['nsPerPairForOneMs']*6690, 1e6)

    def test_prefixes_are_independent_samples(self):
        paths = branch_samples()
        self.assertEqual(paths['46f_506_50c_421'], dict(entered=[4874, 5163], reached=[3382, 3588]))
        self.assertEqual(paths['421_42c_430'], dict(entered=[4769, 5057], reached=[4541, 4825]))
