"""Recheck context trial records without needing game files or a browser."""
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf.play_compact import SCAN


ENGINE='b8c804770f2bebc1aea887694095784653b8ee3a78326249236d5c67184302ff'


class ContextRecords(unittest.TestCase):
    def test_selected_route_matches_reference(self):
        data=json.loads((REPORT/'zone-context-checks-local.json').read_bytes())
        self.assertEqual(data['changed'],['driver.cpp','prefix.cpp'])
        hot,cold=data['hot'],data['cold']
        for run in (hot,cold):
            self.assertEqual((run['baseline'],run['candidate']),(SCAN,ENGINE))
            self.assertEqual(run['finalGuestFirstDiffPerPage'],[])
        self.assertEqual(hot['layout'],hot['candidateLayout'])
        self.assertEqual((hot['routeChecks'],hot['excluded']),(88,49))
        self.assertEqual([r['checks'] for r in hot['results']],[71944,24280,3904,232])
        self.assertTrue(all(r['complete'] and not r['mismatches'] for r in hot['results']))
        self.assertEqual(hot['routeCount'],100360+88)
        self.assertEqual((cold['checks'],cold['resumed'],cold['traps']),(18681,2,140))
        self.assertEqual(cold['routeCount'],cold['checks']+2*cold['resumed'])
        self.assertEqual(cold['mismatches'],[])

    def test_paired_frames(self):
        from tools import accept_exterior as exterior
        from tools.perf import locked_pair,lock_cache,reference_tail,ini_soak
        data=json.loads((REPORT/f'zone-context-pair-1920x1080-{ENGINE[:12]}-local.json').read_bytes())
        game=data['reload']
        self.assertEqual((game['wasmSha256'],game['resolution']),(ENGINE,'1920x1080'))
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(data['ini']['preset'],'control')
        self.assertEqual(reference_tail.report(data)['toggle'],'context')
        rows=game['soak']
        self.assertEqual(data['ini']['windows'],ini_soak.workload(rows))
        exterior.check_audio(game,restart=True)
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        checked=locked_pair.verify(rows,'context')
        for key,result in checked.items():
            self.assertEqual(result,data['summary'][key])
        coverage=checked['probeCoverage']
        self.assertEqual(set(coverage),{'ABBABAAB','BAABABBA'})
        for key,row in coverage.items():
            self.assertEqual(row['frames'],checked['orders'][key]['B']['n'])
            self.assertGreater(row['hits'],0)
            self.assertEqual(row['misses'],0)
