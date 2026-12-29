"""Link the paired list counters to the measured builds and cache receipts."""
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import locked_pair,reference_tail
from tools.perf.play_compact import SCAN


class ListRecords(unittest.TestCase):
    def test_comparison(self):
        data=json.loads((REPORT/'list-scan-comparison-local.json').read_bytes())
        control=data['control']
        sha=control['candidate']
        self.assertEqual(control['baseline'],SCAN)
        self.assertGreater(control['active']['segments'],0)
        self.assertGreaterEqual(control['active']['mergedNodes'],2*control['active']['segments'])
        self.assertGreater(control['active']['fallbacks'],0)
        stream=data['stream']
        self.assertEqual(stream['previous']['sha'],SCAN)
        plan,load=stream['anchored'],stream['load']
        self.assertEqual(plan['sha'],load['sha'])
        self.assertNotEqual(plan['sha'],sha)
        self.assertEqual(load['upgrade']['previous'],SCAN)
        for row,key in [(load['cold'],'cold'),(load['warm'],'metadata'),(load['upgrade']['changed'],'upgrade')]:
            self.assertEqual(row['requested'],row['arrived'])
            self.assertEqual(row['arrived'],plan[key])
            self.assertEqual(row['arrived']+row['engine']['cached'],plan['cold'])
        self.assertEqual(len(data['trials']),3)
        for trial in data['trials']:
            self.assertEqual(trial['candidate'],plan['sha'])
            self.assertEqual(trial['baseline'],SCAN)
            self.assertEqual(trial['traps'],control['traps'])
            self.assertGreater(trial['resumes'],0)
            self.assertEqual([(r['count'],r['match']) for r in trial['bench']],
                             [(n,m) for n in (1,4,16,128) for m in (-1,n-1)])
            for r in trial['bench']:
                self.assertEqual(r['rounds'],16)
                self.assertTrue(0<=r['faster']<=16)
                self.assertEqual(r['count']*r['repeats'],262144)

        run=json.loads((REPORT/f'list-scan-pair-1920x1080-{sha[:12]}-local.json').read_bytes())
        self.assertEqual(run['reload']['wasmSha256'],sha)
        self.assertEqual(run['reload']['music']['underruns'],0)
        self.assertEqual(run['probe'],'list')
        check=locked_pair.verify(run['reload']['soak'],'list')
        for key,value in check.items():
            self.assertEqual(value,run['summary'][key])
        self.assertEqual(reference_tail.report(run)['toggle'],'list')
