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

    def test_walk_comparison_requires_only_the_two_dispatch_objects_to_differ(self):
        from tools.accept_gate_cache import compare_objects
        def manifest(*hashes):
            return dict(schema=1,profile='tes4-1.0.228-cb6aa2fb',objects=[
                dict(source=src,sha256=sha) for src,sha in zip(
                    ['driver.cpp','regions.cpp','initializers/initializers.cpp','driver.cpp'],hashes)])
        baseline=manifest(1,2,3)
        compare_objects(baseline,manifest(4,5,3))
        for other in [manifest(4,5,3,4),manifest(1,2,3),manifest(4,5),manifest(4,5,6)]:
            with self.assertRaises(ValueError):
                compare_objects(baseline,other)

    def test_walk_pair_keeps_javascript_fixed_and_does_not_read_assets(self):
        from tools.accept_gate_cache import freeze_modules
        modules={}
        def routes(content):
            return {'a':('text/javascript',lambda:content),
                    'asset':('application/octet-stream',lambda:self.fail('eager read'))}
        a,b=routes(b'1'),routes(b'2')
        self.assertEqual(freeze_modules(a,modules),freeze_modules(b,modules))
        self.assertEqual(b['a'][1](),b'1')
        with self.assertRaises(ValueError):
            freeze_modules({},modules)
