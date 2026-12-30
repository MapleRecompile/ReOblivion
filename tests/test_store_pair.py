import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import store_pair as store


class StorePair(unittest.TestCase):
    def test_folds_only_full_zero_test(self):
        calls = b'\x10' + store.call_operand(321)
        # The OR alone has a different observable result and must be preserved.
        body = b'\x00' + store.PAIR[:-1] + b'\x1a' + store.PAIR + b'\x1a' + calls + b'\x0b'
        sites, users = store.inspect(body)
        self.assertEqual(sites, [1 + len(store.PAIR)])
        self.assertEqual(len(users), 1)
        expected = body.replace(store.PAIR, store.WIDE).replace(calls, b'\x10'+store.call_operand(420000))
        self.assertEqual(store.splice(body,sites,users,{321:420000}), expected)
        self.assertEqual(store.inspect(expected)[0], [])
        self.assertEqual(store.WIDE, bytes.fromhex('41002902c4d6ba830450'))
        self.assertEqual(store.DIRTY, store.WATCH+4)

    def test_never_searches_inside_immediates(self):
        # f64.const's final payload byte would look like an extra opcode
        # to an unaligned byte scan. Local group counts may be multi-byte.
        body = b'\x01\x81\x01\x7f\x44' + store.PAIR[:8] + b'\x1a' + store.PAIR + b'\x0b'
        self.assertEqual(store.inspect(body), ([14], {}))
        self.assertEqual(store.inspect(b'\x00\x0e\x02\x00\x00\x00\x0b'), ([],{}))
        self.assertEqual(store.inspect(b'\x00\xfc\x0a\x00\x00\x0b'), ([],{}))
        with self.assertRaisesRegex(ValueError, 'unsupported hot'):
            store.inspect(b'\x00\xfd\x00\x0b')
        with self.assertRaisesRegex(ValueError, 'seven-path'):
            store.layout(b'\x00asm\x01\x00\x00\x00')

    def test_only_reachable_functions_and_their_callers(self):
        bodies = {32: b'\x00\x10\x21\x10\x23\x0b',
                  33: b'\x00\x10\x22\x0b', 34: b'\x00'+store.PAIR+b'\x0b',
                  35: b'\x00\x0b', 36: b'\x00'+store.PAIR+b'\x0b'}
        result = store.discover(bodies, {i:(0,len(b),b) for i,b in bodies.items()})
        self.assertEqual(list(result), [32,33,34])
        self.assertEqual(result[34][0], [1])

    def test_recorded_stores_and_traps(self):
        d = json.loads((REPORT/'store-pair-entries-2d187f4bd9eb-local.json').read_bytes())
        self.assertEqual((d['baseline'],d['candidate']), (store.BASE,store.CANDIDATE))
        self.assertEqual((d['guestBytes'],d['routes']), (1 << 30,88))
        self.assertEqual(sum(r['checks'] for r in d['results']), 100360)
        self.assertEqual(sum(r['traps'] for r in d['results']), 622)
        for row in d['results']:
            self.assertEqual(row['mismatches'], [])
            self.assertEqual(row['checks'],row['complete']+row['other']+row['traps'])
        self.assertEqual((d['checks'],d['traps'],d['stores']), (2968,2636,72))
        self.assertEqual(d['directRuns']+d['observed']+d['disabled'], d['checks'])
        self.assertEqual((d['watchOnly'],d['dirtyOnly'],d['both']), (1380,112,1316))

    def test_fixed_release_uses_original_routes_and_all_checks(self):
        from tools.perf import store_release, outdoor_engine
        release = json.loads((REPORT/'store-lean-entries-ae8bf5ca791f-local.json').read_bytes())
        paired = json.loads((REPORT/'store-pair-entries-2d187f4bd9eb-local.json').read_bytes())
        self.assertEqual(release['candidate'], store_release.LEAN)
        self.assertEqual(outdoor_engine.ENGINES['store-pair'], store_release.LEAN)
        for key in ('baseline','entries','checks','stores','routes','traps','results','guestBytes'):
            self.assertEqual(release[key], paired[key])
        self.assertEqual(release['disabled'], 0)
        self.assertEqual(release['directRuns']+release['observed'], 2968)
        self.assertGreater(release['dirtyOnly'], 0)
        self.assertGreater(release['watchOnly'], 0)

    def test_cache_reuse_against_the_same_published_seven_layout(self):
        from tools.perf import store_release, compose_cold
        before, after = [json.loads((REPORT/name).read_bytes()) for name in (
            'store-lean-stream-ae8bf5ca791f-local.json',
            'store-lean-parent-stream-ae8bf5ca791f-local.json')]
        self.assertEqual(before['previous'], after['previous'])
        self.assertEqual(before['sharedAnchor'], after['sharedAnchor'])
        self.assertEqual(after['previous']['sha'], compose_cold.LEAN_COMBINED_TRANSFORM)
        self.assertEqual(after['parent'], store.BASE)
        for record, reuse, upgrade in ((before,7,13280667), (after,110,878275)):
            catalog, load = record['anchored'], record['load']
            self.assertEqual(catalog['sha'], store_release.LEAN)
            self.assertEqual(catalog['blocks'], 115)
            self.assertEqual(catalog['reusable'], reuse)
            self.assertEqual(load['upgrade']['changed']['requested'], upgrade)
            self.assertEqual(load['warm']['requested'], catalog['metadata'])
            self.assertEqual(load['cold']['requested'], catalog['cold'])
            self.assertEqual(load['upgrade']['old']['requested'], record['previous']['cold'])
            for s in (load['cold'],load['warm'],load['upgrade']['changed']):
                self.assertEqual(s['requested'],s['arrived'])
                self.assertEqual(s['flight'],0)
