import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import cold_spike

CONTROL = '094375ba062cb8b5bfa12d5c67072ad7f6c4b75f49a8a0915da8f49bb2ba4b90'
RELEASE = 'ffddc74a4e9e74e3606f26fab41f668f4a163a895d085b3d5257d08ca90ce635'
DYNAMIC = 'c7eb3911dce586c9c28cfaa7bff869eb4105a9653928766445a125ca345f7275'
LOD = 'a6467bce060e12e56a063c94ddc40b0110d348626e629796795301efcf4f6cc9'


class EngineCombination(unittest.TestCase):
    def record(self, name, sha):
        record = json.loads((REPORT / f'{name}-checks-local.json').read_bytes())
        self.assertEqual({test['candidate'] for test in record.values()}, {sha})
        for key, test in record.items():
            expected = ('ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d'
                        if key in ('hot', 'cold', 'spike', 'traps') else cold_spike.COLD)
            self.assertEqual(test['baseline'], expected)
        hot, cold = record['hot'], record['cold']
        self.assertEqual(hot['layout'], hot['candidateLayout'])
        self.assertEqual(sum(row['checks'] for row in hot['results']), 100360)
        self.assertTrue(all(not row['mismatches'] for row in hot['results']))
        self.assertEqual((cold['checks'], cold['mismatches']), (18681, []))
        self.assertEqual(hot['finalGuestFirstDiffPerPage'], [])
        self.assertEqual(cold['finalGuestFirstDiffPerPage'], [])
        self.assertEqual(record['spike']['two']['totalCovered'], 214)
        self.assertEqual((record['traps']['checks'], record['traps']['traps']), (128, 64))
        return record

    def test_lod_math(self):
        lod = self.record('lod-math', LOD)['lod']
        self.assertEqual((lod['cases'], lod['checks'], lod['traps']), (5384, 5441, 5))
        self.assertEqual((lod['hits'], lod['fallbacks']), (4768, 615))
        self.assertEqual([row['budget'] for row in lod['threadCpuPerCall']], [5, 6])

    def test_return_probes(self):
        probe = self.record('dynamic-tail', DYNAMIC)['returns']
        self.assertEqual((probe['edges'], probe['reached'], probe['hits']), (425, 425, 425))
        self.assertEqual((probe['checks'], probe['traps']), (1700, 48))

    def check_six(self, data):
        expected = {
            'state_parent': (2982, 5390, 9),
            'type_scan': (4370, 8482, 14),
            'type_miss': (4350, 8472, 15),
            'lookup_match': (16916, 33534, 18),
            'bitmap_wrappers': (932, 1840, 140),
            'lod_math': (5384, 5441, 5),
        }
        for key, counts in expected.items():
            self.assertEqual(tuple(data[key][field] for field in ('cases', 'checks', 'traps')), counts)
            self.assertFalse(data[key].get('self', False))

    def test_control(self):
        self.check_six(self.record('combined-control', CONTROL))

    def test_release(self):
        data = self.record('combined-release', RELEASE)
        self.check_six(data)
        for name in ('lod_math','state_parent','type_scan','type_miss'):
            self.assertTrue(data[name]['release'])

    def test_player_variants(self):
        import argparse
        from tools.perf import combined, play_compact as player
        parser = argparse.ArgumentParser()
        player.add_modes(parser, allow_scan=True)
        self.assertFalse(parser.parse_args([]).combined)
        self.assertTrue(parser.parse_args(['--combined']).combined)

        def choose(**flags):
            return player.engine_hash(False, False, combined=True, **flags)

        self.assertEqual(choose(scan=True), RELEASE)
        self.assertEqual(choose(scan=True, cold_spike=True, lean_engine=True), combined.LEAN_COMBINED)
        for flags in ({}, {'planes': True}, {'scan': True, 'zero_stos': True},
                      {'scan': True, 'watch_pair': True}, {'scan': True, 'frontier': True},
                      {'scan': True, 'bitmap_wrappers': True}):
            with self.assertRaises(ValueError):
                choose(**flags)
        prefix = dict(source='prefix.cpp', sha256=cold_spike.COLD_PREFIX)
        driver = dict(source='driver.cpp', sha256=combined.COMBINED_DRIVER)
        trial = dict(latePrefix=True, objects=[driver, prefix])
        self.assertEqual(player.scan_objects(trial, combined=True)['objects'], [driver])
        with self.assertRaises(ValueError):
            player.scan_objects(trial, combined=True, bitmap_wrappers=True)
        with self.assertRaises(ValueError):
            player.scan_objects(dict(trial, objects=[dict(driver, sha256=cold_spike.COLD_DRIVER), prefix]),
                                combined=True)
