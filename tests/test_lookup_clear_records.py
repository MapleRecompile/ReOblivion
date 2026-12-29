import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import lean_engine as lean


class LookupClearRecords(unittest.TestCase):
    def test_reference_and_cold_driver_differentials(self):
        checks=json.loads((REPORT/'lookup-clear-checks-local.json').read_bytes())
        self.assertEqual(checks['changed'],['driver.cpp'])
        hot,cold,spike,traps=(checks[key] for key in ('hot','cold','spike','traps'))
        for check in (hot,cold,spike,traps):
            self.assertEqual(check['baseline'],lean.SCAN)
            self.assertEqual(check['candidate'],lean.LOOKUP_CLEAR)
        self.assertEqual(hot['layout'],hot['candidateLayout'])
        self.assertEqual(sum(r['checks'] for r in hot['results']),100360)
        self.assertTrue(all(r['complete'] and not r['mismatches'] for r in hot['results']))
        self.assertEqual(hot['excluded'],49)
        self.assertEqual((cold['checks'],cold['mismatches']),(18681,[]))
        for check in (hot,cold):
            self.assertFalse(check['finalGuestFirstDiffPerPage'])
        self.assertEqual((spike['added']['covered'],spike['existing']['covered']),(559,182))
        self.assertEqual((spike['two']['totalCovered'],spike['two']['missing']),(214,[]))
        self.assertEqual((traps['checks'],traps['traps']),(128,64))
        self.assertEqual(len(checks['tls']),3)
        for run in checks['tls']:
            self.assertEqual((run['baseline'],run['candidate']),(lean.COLD,lean.LOOKUP_CLEAR))
            self.assertEqual((run['cases'],run['checks'],run['traps'],run['watchTraps']),(312,497,34,28))
            self.assertEqual([(r['budget'],r['offset']) for r in run['threadCpu']],[(1,0),(1,1),(2,0)])
            for r in run['threadCpu']:
                self.assertEqual((r['iterations'],r['rounds']),(32768,12))
                self.assertIn(r['fasterPairs'],range(13))

    def test_no_probe_distance_run(self):
        from tools import accept_exterior as exterior
        from tools.perf import camera_match,stability
        ref=json.loads((REPORT/f'resident-distance-120s-1920x1080-{lean.LEAN_COLD[:12]}-local.json').read_bytes())
        trial=json.loads((REPORT/f'lookup-clear-distance-120s-1920x1080-{lean.LEAN_LOOKUP_CLEAR[:12]}-local.json').read_bytes())
        self.assertEqual(trial['reload']['wasmSha256'],lean.LEAN_LOOKUP_CLEAR)
        self.assertEqual(trial['sidecarSha256'],ref['sidecarSha256'])
        pair=camera_match.compare(ref,trial)
        self.assertTrue(pair['comparable'],pair['reasons'])
        self.assertEqual(pair['presets'],['distance','distance'])
        exterior.check_audio(trial['reload'],restart=True)
        rows=trial['reload']['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        self.assertFalse(any('peakParents' in w or 'queueProbe' in w for w in rows))
        self.assertEqual(stability.analyze(trial)['metrics']['worst10sFps'],[43.8,43.8])
        slow=max((r for w in rows[1:] for r in w['demand']['rows']),key=lambda r:r[1])
        self.assertEqual(slow,[4969,273000,0,2200,0,0,65536,0])
