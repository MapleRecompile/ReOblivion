"""Recheck measured trial records without rebuilding either 122 MiB binary."""
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf.cold_spike import COLD


class ScanTrials(unittest.TestCase):
    def verified(self, name, sha):
        data = json.loads((REPORT / f'{name}-checks-local.json').read_bytes())
        groups = [data[k] for k in ('hot', 'cold', 'spike', 'traps')]
        self.assertEqual({g['candidate'] for g in groups}, {sha})
        self.assertEqual({g['baseline'] for g in groups}, {'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d'})
        hot, cold, spike, faults = groups
        self.assertEqual(hot['layout'], hot['candidateLayout'])
        self.assertEqual(sum(row['checks'] for row in hot['results']), 100360)
        self.assertTrue(all(not row['mismatches'] for row in hot['results']))
        self.assertEqual((cold['checks'], cold['mismatches']), (18681, []))
        for group in (hot, cold):
            self.assertEqual(group['finalGuestFirstDiffPerPage'], [])
        self.assertEqual(spike['two']['totalCovered'], 214)
        self.assertEqual((faults['checks'], faults['traps']), (128, 64))
        return data

    def test_rank(self):
        sha = 'f24bd45530ded5e0a12d0608de35cba0891887bb72f682ec86f5d78b0904732a'
        records = self.verified('rank-dispatch', sha)['bench']
        self.assertEqual(len(records), 3)
        for r in records:
            self.assertEqual((r['baseline'], r['candidate']), (COLD, sha))
            self.assertEqual((r['entries'], r['visits'], r['trapped'], r['pairs']), (874, 169413, 1, 24))
        self.assertEqual(sum(r['fasterPairs'] for r in records), 34)

    def test_type_scan(self):
        sha = 'ac4b6a2e37134d05148dcb5fcab6ec29d74d8a0d3c6ef3d6474f016270243659'
        record = self.verified('type-scan', sha)['scan']
        self.assertEqual((record['baseline'], record['candidate']), (COLD, sha))
        self.assertEqual((record['cases'], record['checks'], record['traps']), (4370, 8482, 14))
        self.assertEqual(record['loops'], [dict(head=pc, hits=1376, misses=1947) for pc in ('96162c', '9616c6')])
        self.assertEqual([(r['head'], r['n'], r['rounds']) for r in record['threadCpuPerRow']],
                         [(pc, n, 12) for pc in ('96162c', '9616c6') for n in (0, 3, 12)])
