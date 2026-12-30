import unittest

from tools.perf import unit_order


class UnitOrder(unittest.TestCase):
    def test_holdout_cannot_train_or_link_frames(self):
        a, b, c = 0x401000, 0x401010, 0x401020
        rows = {
            a:dict(exit='branch', targets=['0x1000', '0x1010']),
            b:dict(exit='call', targets=['0x1000', '0x1020']),
            c:dict(exit='jump', targets=['0x1020'])
        }
        traces = [[a,a,a,b,c], [c,b,a,b], [c]*100, [a,a,b,c,c]]
        result = unit_order.rank(traces, rows, limit=2)
        self.assertEqual(result['matched'], [3,2,99,3])
        self.assertEqual(result['heldTop'], 2)
        self.assertEqual(result['heldCalls'], 105)
        self.assertEqual(result['loops'], [dict(pc='00401000',target='00401000',
            kind='branch', counts=[2,0,0,1],longest=[3,1,0,2])])
        self.assertEqual(result['pairs'][1]['target'], '00401010')
        with self.assertRaisesRegex(ValueError, 'four complete'):
            unit_order.rank(traces[:-1], rows)

    def test_unseen_callers_count_as_misses(self):
        traces = [[5,4,3,5,1], [1,2,2], [3,5,8,8], [8,9,1]]
        rows = {pc:dict(unit='b' if pc >= 3 else 'a') for pc in range(1,10)}
        result = unit_order.priorities(traces, rows)
        self.assertEqual(result[0]['unit'], 'a')
        self.assertEqual(result[1], dict(unit='b', top=['00000005','00000003'],
                                         hits=[3,0,2,0], calls=[4,0,4,2]))

    def test_training_threshold_ties_and_boundary(self):
        train = [10, 10, 13, 14, 14, 18, 20, 21, 22, 30, 34, 38, 42]
        self.assertEqual(list(unit_order.choose([10,20,30], train, width=4, minimum=4)),
                         [(10,10,13)])
        self.assertEqual(list(unit_order.choose([10,20,30], train, width=4, minimum=3)),
                         [(10,10,13), (20,20,23)])

    def test_ordered_list_run_and_selector_replay(self):
        import json
        from tools.analyze.pe import REPORT
        from tools.build_client import sha
        source = REPORT/'unit-ordered-list-io3-120s-1920x1080-23d68dc6a27d-local.json'
        data = json.loads(source.read_bytes())
        replay = json.loads((REPORT/'unit-ordered-replay-23d68dc6a27d-local.json').read_bytes())
        self.assertEqual(replay['source'], sha(source))
        self.assertEqual(replay['processes'], 6)
        unit_order.unit_soak.evidence(data)
        fixed = [w['unitSample']['trace'] for w in data['reload']['soak'][1:]]
        self.assertEqual(list(map(len, fixed)), [29572,30426,28858,28384])
        a,b,c,d = fixed
        bases = data['unitBases']
        windows = list(unit_order.choose(bases, a+b))
        self.assertEqual(len(windows), 10)
        self.assertEqual(set(replay['runs']), {f'{unit:08x}' for unit,_,_ in windows})
        hits = held = 0
        for unit,start,end in windows:
            run = replay['runs'][f'{unit:08x}']
            self.assertEqual(len(run['rows']), replay['processes'])
            stop = bases[bases.index(unit)+1]
            calls = sum(unit <= pc < stop for pc in c+d)
            inside = sum(start <= pc <= end and pc < stop for pc in c+d)
            for row in run['rows']:
                # A final window stops at the last real key in this unit.
                self.assertEqual(row['start'], start)
                self.assertTrue(start <= row['end'] <= min(end, stop-1))
                self.assertEqual(sum(start <= pc <= row['end'] for pc in c+d), inside)
                self.assertEqual((row['held'],row['windowHits']), (calls,inside))
            hits += inside
            held += calls
        self.assertEqual((hits,held), (6114,8304))
