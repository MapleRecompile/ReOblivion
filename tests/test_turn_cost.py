import unittest

from tools.perf.turn_cost import series


class TurnCost(unittest.TestCase):
    def test_same_engine_varying_hosts_and_camera(self):
        runs = series()
        a,b = runs['compact-clock'],runs['rice-render-cpu']
        self.assertEqual((round(a['fps'],2),round(b['fps'],2)),(60.34,46.84))
        self.assertEqual((a['ordinary'],b['ordinary']),(7040,5429))
        self.assertEqual((a['medianMs'],b['medianMs']),(15.9,19.905))
        self.assertTrue(b['cameraMatch'])
        self.assertFalse(runs['rice-clock']['cameraMatch'])
        self.assertNotEqual(a['host'],b['host'])
        self.assertEqual(runs['compact-isolated']['host'],runs['compact-shared']['host'])
        self.assertTrue(b['traced'])
        self.assertFalse(runs['rice-shared-clock']['traced'])
        self.assertAlmostEqual(b['meanMs']-a['meanMs'],4.775,places=3)
        self.assertAlmostEqual(b['remainingMs']-a['remainingMs'],4.778,places=3)
        self.assertLess(abs(b['draws']-a['draws']),1)
