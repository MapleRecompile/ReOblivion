"""Validate archived evidence for the optional STOSD zero fill."""
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf.cold_spike import COLD
from tools.perf.lean_engine import LEAN_COLD,LEAN_ZERO_STOS
from tools.perf.play_compact import SCAN,ZERO_STOS,ZERO_STOS_DRIVER


class ZeroStosRecords(unittest.TestCase):
    def test_differentials(self):
        d=json.loads((REPORT/'zero-stos-checks-local.json').read_bytes())
        self.assertEqual(d['objects'],385)
        self.assertEqual(d['driver'],ZERO_STOS_DRIVER)
        for key in ('hot','cold','traps','spike'):
            self.assertEqual(d[key]['baseline'],SCAN)
            self.assertEqual(d[key]['candidate'],ZERO_STOS)
        hot=d['hot']
        self.assertEqual(hot['layout'],hot['candidateLayout'])
        self.assertEqual(hot['excluded'],49)
        self.assertEqual(sum(row['checks'] for row in hot['results']),100360)
        for row in hot['results']:
            self.assertFalse(row['mismatches'])
            self.assertGreater(row['complete'],0)
        self.assertFalse(hot['finalGuestFirstDiffPerPage'])
        self.assertFalse(d['cold']['finalGuestFirstDiffPerPage'])
        self.assertFalse(d['cold']['mismatches'])
        self.assertEqual(d['cold']['checks'],18681)
        self.assertEqual(d['spike']['added']['covered'],559)
        self.assertEqual(d['spike']['two']['totalCovered'],214)
        self.assertFalse(d['spike']['two']['missing'])
        self.assertEqual((d['traps']['checks'],d['traps']['traps']),(128,64))
        self.assertEqual(len(d['zero']),3)
        for row in d['zero']:
            self.assertEqual((row['baseline'],row['candidate']),(COLD,ZERO_STOS))
            self.assertEqual((row['cases'],row['checks'],row['traps'],row['watchTraps']),(312,497,34,28))
            self.assertEqual([(i['budget'],i['offset']) for i in row['threadCpu']],[(1,0),(1,1),(2,0)])
            for timing in row['threadCpu']:
                self.assertEqual(timing['rounds'],12)
                self.assertEqual(timing['iterations'],32768)
                self.assertLessEqual(timing['fasterPairs'],timing['rounds'])

    def test_upgrade_cost(self):
        d=json.loads((REPORT/'zero-stos-lean-stream-local.json').read_bytes())
        plan,load=d['anchored'],d['load']
        self.assertEqual((d['previous']['sha'],load['upgrade']['previous']),(LEAN_COLD,LEAN_COLD))
        self.assertEqual((plan['sha'],load['sha']),(LEAN_ZERO_STOS,LEAN_ZERO_STOS))
        self.assertGreater(plan['reusable'],0)
        self.assertLess(plan['upgrade'],d['fixed']['upgrade'])
        for key,event in [('cold',load['cold']),('metadata',load['warm']),('upgrade',load['upgrade']['changed'])]:
            self.assertEqual((event['requested'],event['arrived']),(plan[key],plan[key]))
            self.assertEqual(event['engine']['cached']+event['arrived'],plan['cold'])
            self.assertEqual(event['profile'],'balanced')
            self.assertEqual(event['flight'],0)
            self.assertLessEqual(event['largest'],131072)
