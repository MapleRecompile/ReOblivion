import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import cold_spike

STATE = '1c65b3c7f71b11355d6c486ba0c78f376e35b777b2a7dc1f2604fd0ab110833f'


class StateParentRecords(unittest.TestCase):
    def test_controlled_engine(self):
        data = json.loads((REPORT / 'state-parent-checks-local.json').read_bytes())
        self.assertEqual({g['candidate'] for g in data.values()}, {STATE})
        hot, cold = data['hot'], data['cold']
        self.assertEqual(hot['layout'], hot['candidateLayout'])
        self.assertEqual(sum(r['checks'] for r in hot['results']), 100360)
        self.assertTrue(all(not r['mismatches'] for r in hot['results']))
        self.assertEqual((cold['checks'], cold['mismatches']), (18681, []))
        for group in (hot, cold):
            self.assertEqual(group['finalGuestFirstDiffPerPage'], [])
        self.assertEqual(data['spike']['two']['totalCovered'], 214)
        self.assertEqual((data['traps']['checks'], data['traps']['traps']), (128, 64))
        probe = data['parent']
        self.assertEqual(probe['baseline'], cold_spike.COLD)
        self.assertEqual((probe['cases'], probe['checks'], probe['traps']), (2982, 5390, 9))
        self.assertEqual(probe['hits'] + probe['fallbacks'], probe['cases'] - 1)
        self.assertEqual([(r['mask'], r['budget']) for r in probe['threadCpuPerCall']],
                         [(0, 85), (31, 115), (255, 133)])

    def test_alternating_windows(self):
        from tools import accept_exterior as exterior
        from tools.perf import approach, locked_pair, lock_cache, lock_soak
        data = json.loads((REPORT / 'state-parent-distance-60s-1920x1080-1c65b3c7f71b-local.json').read_bytes())
        game = data['reload']
        self.assertEqual(game['wasmSha256'], STATE)
        self.assertEqual(data['sidecarSha256'], lock_cache.DIGEST)
        self.assertEqual(data['probe'], 'state-parent')
        self.assertEqual(data['probeModes'], dict(A='off', B='on'))
        self.assertEqual(data['preset'], 'distance')
        self.assertEqual(data['summary']['approach'], approach.verify(game))
        lock_soak.check_preset(data['ini'], 'distance')
        exterior.check_audio(game, restart=True)
        rows = game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        measured = locked_pair.verify(rows, 'state-parent')
        for key, result in measured.items():
            self.assertEqual(result, data['summary'][key])
        groups = measured['orders']
        self.assertEqual(sum(o['groups'] for o in groups.values()), 361)
        self.assertEqual(sum(o['bFaster'] for o in groups.values()), 191)
        self.assertEqual(sum(r['hits'] for r in measured['probeCoverage'].values()), 655254)
        self.assertEqual(sum(r['misses'] for r in measured['probeCoverage'].values()), 206544)
        self.assertEqual(max(rows[-1]['paired']['rows']), [127600, 33526, 358, 0, 104700])
