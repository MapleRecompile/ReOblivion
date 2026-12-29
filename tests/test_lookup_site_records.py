"""Recompute lookup distributions independently of the peak frame selection."""
import json
import unittest

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT
from tools.perf import lookup_sites as lookup
from tools.perf.lean_engine import LEAN_COLD


class LookupRecord(unittest.TestCase):
    def test_cached_enters_and_observed_chains(self):
        path=REPORT/f'lookup-sites-120s-1920x1080-{LEAN_COLD[:12]}-local.json'
        data=json.loads(path.read_bytes())
        windows=lookup.verify(data)
        self.assertEqual(windows,data['summary']['lookups'])
        game=data['reload']
        exterior.check_audio(game,restart=True)
        rows=game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        for before,after,stats in zip(rows[:-1],rows[1:],windows,strict=True):
            i=stats['frame']-before['frame']-1
            samples=after['lookupRows']
            self.assertEqual(samples[i][0],max(row[0] for row in samples))
            self.assertEqual(stats['totals']['hits'],after['sites'][1]-before['sites'][1])
            self.assertEqual(stats['peak']['hits'],sum(n for pc,n in stats['callers']))
            self.assertEqual(stats['peak']['found']+stats['peak']['end'],stats['peak']['hits'])
            for field in ('invalid','truncated','overflow'):
                self.assertEqual(stats['peak'][field],0)
            self.assertGreater(stats['peak']['nodes'],0)
            self.assertGreater(stats['peak']['clearCandidate'],0)
