import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import cold_map as cm


class ColdMap(unittest.TestCase):
    def test_holdout_cannot_affect_selection(self):
        a, b = 0x576ac9, 0x99c654
        self.assertEqual(cm.slot(a), cm.slot(b))
        for first, second, expected in ((3, 1, a), (1, 3, b), (2, 2, a)):
            rows = [(b, second, 9999), (a, first, 0), (0x403000, 0, 900), (0x404000, 7, 7)]
            table, stats = cm.choose(rows, {0x404000})
            self.assertEqual(table, {cm.slot(a): expected})
            self.assertEqual(stats['train'], first + second)
            self.assertEqual(stats['held'], 10899)
            self.assertEqual(stats['selectedHeld'], 9999 if expected == b else 0)
            self.assertEqual(cm.choose([(p,t,0) for p,t,_ in reversed(rows)], {0x404000})[0], table)

    def test_lebs_match_signed_constants_and_unsigned_lengths(self):
        self.assertEqual(cm.u(cm.SLOTS), b'\x80\x80\x01')
        self.assertEqual(cm.const(cm.CPU), bytes.fromhex('4198d7ba8304'))
        self.assertEqual(cm.const(0x7fffffff), bytes.fromhex('41ffffffff07'))
        self.assertEqual(cm.const(0x80000000), bytes.fromhex('418080808078'))
        self.assertEqual(cm.const(0xffffffff), b'\x41\x7f')
        self.assertEqual(cm.extend(b'\x01\x00', [b'\x09']), b'\x02\x00\x09')
        with self.assertRaisesRegex(ValueError, 'complete seven-path'):
            cm.rewrite(b'\0asm\1\0\0\0', {})
        with self.assertRaisesRegex(ValueError, 'dispatch body'):
            cm.dispatch_body(b'\x01\x01\x7f\x0b')

    def test_pinned_training(self):
        table, stats = cm.selection()
        self.assertEqual(stats, dict(selected=7026, train=33558, held=31833,
                                     selectedTrain=29676, selectedHeld=24986))
        self.assertTrue(all(cm.slot(pc) == key for key,pc in table.items()))
        self.assertEqual(table[9030], 0x576ac9)

    def test_entry_comparisons(self):
        result = json.loads((REPORT/'cold-map-entries-c3333469cd90-local.json').read_bytes())
        self.assertEqual((result['baseline'], result['candidate']), (cm.BASE, cm.CANDIDATE))
        self.assertEqual(result['addresses']['regs'], cm.CPU)
        self.assertEqual(result['addresses']['capacity'], 1 << 30)
        self.assertEqual(result['checks'], 242400)
        self.assertEqual(result['disabled'], result['active'])
        self.assertEqual(result['active']['entries'] + result['excluded'], 7026)
        self.assertEqual(result['active']['traps'], 104)
        self.assertEqual(result['hits'], 6977 * 8)
        self.assertEqual(result['misses'], 8 * (6977 + 9358 + 1))
        self.assertEqual(cm.slot(result['ret']), cm.slot(result['owner']))
        for name in ('disabledGuestDiff', 'activeGuestDiff', 'finalGuestDiff'):
            self.assertEqual(result[name], [])
        for key in ('active','zeroBudget','stops','fallback','holesChecked','vacant','restored'):
            row = result[key]
            self.assertEqual(row['errors'], [])
            self.assertEqual(8 * row['entries'], row['complete'] + row['traps'] + row['other'])

    def test_streamed_build(self):
        r = json.loads((REPORT/'cold-map-stream-c3333469cd90-local.json').read_bytes())
        prior, new = r['previous'], r['anchored']
        self.assertEqual((prior['sha'], new['sha']), (cm.BASE, cm.CANDIDATE))
        self.assertEqual(new['cold'] - prior['cold'], 56462)
        self.assertEqual((new['reusable'], new['blocks']), (119, 126))
        for result, expected in ((r['load']['cold'], new['cold']),
                                 (r['load']['warm'], new['metadata']),
                                 (r['load']['upgrade']['changed'], new['upgrade'])):
            self.assertEqual(result['requested'], expected)
            self.assertEqual(result['arrived'], expected)
            self.assertEqual(result['flight'], 0)
