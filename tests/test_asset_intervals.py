import unittest

from tools.accept_winmain import intervals


class AssetIntervalTests(unittest.TestCase):
    def test_coalescing_preserves_gaps_and_pack_identity(self):
        expected = [('a', 10, 30), ('a', 31, 40), ('b', 40, 45)]
        self.assertEqual(intervals([('a', 20, 10), ('b', 40, 5), ('a', 10, 10), ('a', 31, 9)]), expected)
        self.assertNotEqual(intervals([('a', 10, 29), ('b', 40, 5)]), expected)

    def test_double_fetch_is_rejected(self):
        for at in (10, 19):
            with self.assertRaisesRegex(ValueError, 'overlapping'):
                intervals([('a', 10, 10), ('a', at, 10)])
