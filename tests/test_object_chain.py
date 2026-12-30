import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import object_chain, compose_cold


class ObjectChain(unittest.TestCase):
    def test_only_two_active_labels_are_guarded(self):
        label = '    L_004d8220:\n        hot_004d8220(c);'
        inline = 'static __attribute__((always_inline)) bool inline_zone_004d8200('
        outer = '__attribute__((noinline)) bool arena_zone_004d8200('
        body = ') {\n'+label+'\n}\n'
        source = 'void stack('+body+inline+body+outer+body+object_chain.route_engine.KERNEL+'\n}'
        result = object_chain.transform(source)
        self.assertEqual(result.count('if (object_chain(c,left,prev))'), 2)
        self.assertEqual(result.count('hot_004d8220(c);'), 3)
        self.assertIn('void stack('+body, result)
        self.assertEqual(result.count('object_runs+=object_enabled;'), 1)
        release = object_chain.transform(source, release=True)
        self.assertEqual(release.count('if (object_chain(c,left,prev)) return true;'), 2)
        self.assertEqual(release.count('hot_004d8220(c);'), 3)
        self.assertIn('void stack('+body, release)
        self.assertIn('always_inline)) inline bool object_chain(', release)
        for name in ('object_enabled', 'object_runs', 'object_calls', 'object_hits', 'route_select'):
            self.assertNotIn(name, release)
        for bad in (source+label, source.replace(outer,'other('), result,
                    source.replace(inline,inline+label).replace(outer+body,outer+') {\n}')):
            with self.assertRaises(ValueError):
                object_chain.transform(bad)
            with self.assertRaises(ValueError):
                object_chain.transform(bad, release=True)

    def test_release_vs_list_engine(self):
        from tools.perf import list_miss, object_list
        def record(name):
            data = json.loads((REPORT/f'object-list-{name}-{object_list.LEAN[:12]}-local.json').read_bytes())
            self.assertEqual((data['baseline'], data['candidate']), (list_miss.LEAN, object_list.LEAN))
            self.assertEqual(data['guestBytes'], 1 << 30)
            return data
        cases = record('cases')
        self.assertTrue(cases['release'])
        self.assertNotIn('hits', cases)
        self.assertEqual((cases['checks'], cases['eligible'], cases['traps']), (2124, 261, 43))
        entries = record('entries')
        self.assertEqual((entries['checks'], entries['routes'], entries['traps']), (2968, 88, 2636))
        self.assertEqual(sum(row['checks'] for row in entries['results']), 100360)
        for row in entries['results']:
            self.assertEqual(row['mismatches'], [])

    def report(self, kind):
        name = 'object-chain-'+kind+'-'+object_chain.CANDIDATE[:12]+'-local.json'
        result = json.loads((REPORT/name).read_bytes())
        self.assertEqual(result['baseline'], compose_cold.COMBINED_TRANSFORM)
        self.assertEqual(result['candidate'], object_chain.CANDIDATE)
        return result

    def test_all_entry_comparisons(self):
        data = self.report('full')
        self.assertEqual(data['layout'], data['candidateLayout'])
        self.assertEqual(data['layout']['capacity'], 1 << 30)
        self.assertEqual((data['excluded'], data['routeChecks']), (49, 88))
        self.assertEqual(data['finalGuestFirstDiffPerPage'], [])
        results = data['results']
        self.assertEqual([(r['budget'], r['entries']) for r in results],
                         [(1, 8993), (2, 3035), (4, 488), (8, 29)])
        for r in results:
            self.assertEqual(r['mismatches'], [])
            self.assertEqual(r['checks'], r['entries'] * 8)
            self.assertEqual(r['checks'], r['complete'] + r['traps'] + r['other'])
        self.assertEqual(sum(r['traps'] for r in results), 622)
        self.assertEqual(data['routeCount'], sum(r['checks'] for r in results) + 88)

    def test_split_and_caller_coverage(self):
        r = self.report('cases')
        self.assertFalse(r['self'])
        self.assertEqual(r['guestBytes'], 1 << 30)
        self.assertEqual((r['checks'], r['enabledChecks'], r['visits']), (4248, 2124, 2016))
        self.assertEqual((r['attempts'], r['hits'], r['eligible']), (1000, 261, 261))
        self.assertEqual((r['callerVisits'], r['callerHits'], r['unsplitCallerHits']), (816, 64, 48))
        self.assertEqual((r['traps'], r['aliases']), (86, 18))
