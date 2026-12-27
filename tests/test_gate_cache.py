import unittest

from tools.accept_gate_cache import bandwidth


class GateCache(unittest.TestCase):
    def test_separates_binary_from_pages_and_counts_duplicate_responses(self):
        events=[(0,'/probe.wasm',3000),(0,'/asset/1/1',200),(99_000_000,'/asset/1/1',100),
                (100_000_000,'/asset/1/2',50),(1_000_000_000,'/asset/1/3',150)]
        self.assertEqual(bandwidth(events[::-1],800),dict(wasmBytes=3000,assetResponses=4,
                         assetBytes=500,logicalBytes=800,servedFromCache=300,peak100ms=300,peak1s=350))

    def test_zero_transfer_on_all_hits_and_no_negative_cache_credit(self):
        self.assertEqual(bandwidth([],200)['servedFromCache'],200)
        with self.assertRaises(ValueError):
            bandwidth([(1,'/asset/0/0',65536)],64)
