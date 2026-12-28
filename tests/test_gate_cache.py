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

    def test_walk_order_cannot_swap_labels_or_hide_a_changed_candidate(self):
        from pathlib import Path
        from unittest.mock import patch
        from tools import accept_gate_cache as gate
        candidate=Path('trial')
        def run(*,walk,modules):
            return dict(wasmSha256='B' if walk else 'A',moduleSha256=modules.setdefault('js','same'))
        for reverse in (False,True):
            with patch.object(gate,'pair',side_effect=run) as pair, patch.object(gate,'digest',side_effect=['A','B','A','C']):
                result=gate.compare_walk((),candidate,reverse=reverse)
                self.assertEqual(list(result),['candidate','baseline'] if reverse else ['baseline','candidate'])
                self.assertEqual(result['candidate']['wasmSha256'],'B')
                self.assertIs(pair.call_args_list[0].kwargs['modules'],pair.call_args_list[1].kwargs['modules'])
                with self.assertRaisesRegex(ValueError,'candidate changed'):
                    gate.compare_walk((),candidate,reverse=reverse)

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

    def test_paced_urls_include_the_fixture_identity_and_keep_page_reads_lazy(self):
        import json
        from tools.accept_gate_cache import pace_routes
        def fixture(path):
            routes={'/asset/0/0':('application/octet-stream',lambda:self.fail('eager asset read')),
                    '/profile':('application/json',lambda:json.dumps(dict(files=[path])).encode())}
            pace_routes(routes,'balanced')
            config=json.loads(routes['/profile'][1]())
            self.assertEqual(config['pace'],'balanced')
            self.assertNotIn('/asset/0/0',routes)
            self.assertIn('/asset/'+config['assetVersion']+'/0/0',routes)
            self.assertIn('/web/play-pacing.mjs',routes)
            return config['assetVersion']
        self.assertNotEqual(fixture('a'),fixture('b'))

    def test_worker_run_must_finish_every_requested_page(self):
        from tools.accept_gate_cache import check_worker
        clean=dict(requests=3,responses=3,transferred=150,pending=0,errors=0,cancelled=0)
        check_worker(dict(ioWorker=clean,received=150),True)
        check_worker(dict(received=150),False)
        for bad in [dict(responses=2,pending=1),dict(cancelled=1),dict(errors=1),dict(transferred=100)]:
            with self.assertRaises(ValueError):
                check_worker(dict(ioWorker=clean|bad,received=150),True)
