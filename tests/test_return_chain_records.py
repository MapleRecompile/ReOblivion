"""Check production and synthetic entries independently of microbenchmark speed."""
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf.play_compact import SCAN


CHAIN='2309a4636cc5e100a32cc05595357b507dc574f2fc9ae2fd67964df1583a705e'


class ReturnChainRecords(unittest.TestCase):
    def test_private_controlled_build_differentials(self):
        data=json.loads((REPORT/'return-chain-checks-local.json').read_bytes())
        self.assertEqual(data['changed'],['driver.cpp','prefix.cpp'])
        hot,cold=data['hot'],data['cold']
        for run in (hot,cold,*data['epilogues']):
            self.assertEqual((run['baseline'],run['candidate']),(SCAN,CHAIN))
        self.assertEqual(hot['layout'],hot['candidateLayout'])
        self.assertEqual(hot['excluded'],49)
        self.assertEqual(sum(r['checks'] for r in hot['results']),100360)
        self.assertTrue(all(r['complete'] and not r['mismatches'] for r in hot['results']))
        self.assertEqual(cold['checks'],18681)
        self.assertFalse(cold['mismatches'])
        for run in (hot,cold):
            self.assertFalse(run['finalGuestFirstDiffPerPage'])
        self.assertEqual(len(data['epilogues']),3)
        for row in data['epilogues']:
            self.assertEqual((row['cases'],row['checks'],row['traps']),(1802,2901,50))
            stats=row['active']
            self.assertEqual(stats['blocks'],3*stats['hits'])
            self.assertGreater(min(stats['hits'],stats['misses']),0)
            direct,misaligned,miss=row['bench']
            self.assertEqual(misaligned['row']['sp'],direct['row']['sp']+1)
            self.assertEqual(miss['row']['wrong'],2)
            for sample in row['bench']:
                self.assertEqual((sample['rounds'],sample['repeats']),(16,65536))
                self.assertIn(sample['faster'],range(sample['rounds']+1))

    def test_whole_frame_proof_in_both_orders(self):
        from tools import accept_exterior as exterior
        from tools.perf import locked_pair,lock_cache,reference_tail,ini_soak
        data=json.loads((REPORT/f'return-chain-pair-1920x1080-{CHAIN[:12]}-local.json').read_bytes())
        game=data['reload']
        self.assertEqual(game['wasmSha256'],CHAIN)
        self.assertEqual(game['resolution'],'1920x1080')
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertEqual(data['ini']['preset'],'control')
        self.assertEqual(reference_tail.report(data)['toggle'],'returns')
        rows=game['soak']
        self.assertEqual(data['ini']['windows'],ini_soak.workload(rows))
        exterior.check_audio(game,restart=True)
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        checked=locked_pair.verify(rows,'returns')
        for key,result in checked.items():
            self.assertEqual(result,data['summary'][key])
        coverage=checked['probeCoverage']
        self.assertEqual(set(coverage),{'ABBABAAB','BAABABBA'})
        for pattern,counts in coverage.items():
            self.assertEqual(counts['frames'],checked['orders'][pattern]['B']['n'])
            self.assertGreater(counts['hits'],0)
            self.assertEqual(counts['blocks'],counts['hits']*3)
            self.assertEqual(counts['hitRate'],counts['hits']/(counts['hits']+counts['misses']))
