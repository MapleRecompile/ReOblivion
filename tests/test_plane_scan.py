"""Verify weights separately from the local generated-code differential."""
import unittest

from tools.perf.plane_scan import counts, profiles


class PlaneScan(unittest.TestCase):
    def test_six_plane_scan_and_individual_tests_have_different_rates(self):
        train, held = counts()
        self.assertAlmostEqual(train['scansPerFrame'], 933*512/398)
        self.assertAlmostEqual(held['scansPerFrame'], 972*512/394)
        self.assertAlmostEqual(held['distanceTestsPerFrame'], 2101*512/394)
        self.assertAlmostEqual(held['maskLoadsPerFrame'], (3885+587)*512/394)

    def test_active_sample_weights(self):
        rows = profiles()
        self.assertEqual([row['zone'] for row in rows], [68, 172, 91, 60])
        self.assertEqual([row['active'] for row in rows], [9108, 26033, 10789, 8352])
        self.assertEqual([row['interval'] for row in rows], [173, 173, 733, 733])
