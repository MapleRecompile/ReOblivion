import io
import json
import unittest
from unittest.mock import patch

from tests.test_opt_soak import fixture
from tools.perf import opt_residual as residual


class OptResidual(unittest.TestCase):
    def test_fractional_deadline_and_positive_gaps(self):
        rows=[[17666,1,0,1000],[21667,1,4000,1000]]
        result=residual.describe(rows)
        self.assertEqual(result['over60'],1)
        self.assertEqual(result['over60Rate'],.5)
        self.assertEqual(result['meanGapMs'],0)
        self.assertAlmostEqual(result['meanExcessMs'],1/6000)
        self.assertAlmostEqual(result['low1GapMs'],1/3000)
        self.assertEqual(result['p50Ms'],16.666)
        self.assertEqual(result['p99Ms'],16.667)
        self.assertAlmostEqual(result['zeroWaitYieldFps'],2_000_000/33333)
        groups=result['byWait']
        self.assertEqual(groups['noWait']['over60'],0)
        self.assertEqual(groups['wait']['over60'],1)
        self.assertAlmostEqual(groups['waitMinusNoWaitMs'],.001)

    def test_slowest_one_percent_is_reranked_after_subtraction(self):
        rows=[[1000*i,1,0,0] for i in range(1,101)]+[[200000,1,180000,20000]]
        result=residual.metrics(rows)
        self.assertEqual([result[k] for k in ('p50Ms','p95Ms','p99Ms')],[50,95,99])
        self.assertEqual(result['low1MeanMs'],99.5)
        self.assertAlmostEqual(result['low1GapMs'],99.5-1000/60)
        self.assertAlmostEqual(result['meanGapMs'],50-1000/60)

    def test_rounding_and_empty_groups_produce_finite_json(self):
        result=residual.describe([[1000,1,500,502],[1000,1,999,1]])
        self.assertEqual(result['meanMs'],0)
        self.assertIsNone(result['zeroWaitYieldFps'])
        self.assertIsNone(result['byWait']['noWait'])
        self.assertIsNone(result['byWait']['waitMinusNoWaitMs'])
        json.dumps(result,allow_nan=False)

    def test_verified_windows_are_pooled_after_independent_warmups(self):
        data=fixture()
        result=residual.analyze(data)
        self.assertEqual(result['all']['intervals'],80)
        self.assertEqual(result['all']['byWait']['wait']['intervals'],2)
        self.assertAlmostEqual(result['all']['meanMs'],31.65)
        steady=result['steady']
        self.assertEqual(steady['intervals'],16)
        self.assertEqual(steady['p50Ms'],19.9)
        self.assertEqual(steady['p95Ms'],39.9)
        self.assertEqual(steady['meanMs'],29.9)
        self.assertIsNone(steady['byWait']['wait'])
        data['reload']['soak'][1]['frameRows'][0][2]+=100
        with self.assertRaises(ValueError):
            residual.analyze(data)

    def test_four_windows_remove_each_warmup_before_pooling(self):
        data=fixture()
        data['soakSeconds']=120
        windows=data['reload']['soak']
        for sample in fixture()['reload']['soak'][1:]:
            sample['frame']+=80
            sample['programTotals']['draws']+=1580
            sample['demand']['rows'][0][0]+=80
            windows.append(sample)
        data['summary']=residual.opt_soak.metrics([r for w in windows[1:] for r in w['frameRows']])
        result=residual.analyze(data)
        self.assertEqual(result['all']['intervals'],160)
        self.assertEqual(result['steady']['intervals'],32)
        self.assertEqual(result['steady']['meanMs'],29.9)
        self.assertEqual(result['all']['byWait']['wait']['intervals'],4)
        self.assertIsNone(result['steady']['byWait']['wait'])

    def test_cli_accepts_one_or_multiple_reports(self):
        for paths in (['first.json'],['first.json','second.json']):
            with patch('sys.argv',['opt_residual',*paths]),patch.object(
                    residual.Path,'read_bytes',return_value=json.dumps(fixture()).encode()),patch(
                    'sys.stdout',new_callable=io.StringIO) as output:
                residual.main()
            reports=json.loads(output.getvalue())
            self.assertEqual([r['report'] for r in reports],paths)
            self.assertTrue(all(r['steady']['intervals']==16 for r in reports))
