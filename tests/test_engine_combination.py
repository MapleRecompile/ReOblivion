import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import cold_spike

CONTROL = '094375ba062cb8b5bfa12d5c67072ad7f6c4b75f49a8a0915da8f49bb2ba4b90'
RELEASE = 'ffddc74a4e9e74e3606f26fab41f668f4a163a895d085b3d5257d08ca90ce635'
DYNAMIC = 'c7eb3911dce586c9c28cfaa7bff869eb4105a9653928766445a125ca345f7275'
LOD = 'a6467bce060e12e56a063c94ddc40b0110d348626e629796795301efcf4f6cc9'


class EngineCombination(unittest.TestCase):
    def record(self, name, sha, record=None):
        if record is None:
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

        self.assertEqual(choose(scan=True), combined.INLINE)
        self.assertEqual(choose(scan=True, cold_spike=True, lean_engine=True), combined.LEAN_INLINE)
        for flags in ({}, {'planes': True}, {'scan': True, 'zero_stos': True},
                      {'scan': True, 'watch_pair': True}, {'scan': True, 'frontier': True},
                      {'scan': True, 'bitmap_wrappers': True}):
            with self.assertRaises(ValueError):
                choose(**flags)
        prefix = dict(source='prefix.cpp', sha256=cold_spike.COLD_PREFIX)
        driver = dict(source='driver.cpp', sha256=combined.INLINE_DRIVER)
        trial = dict(latePrefix=True, objects=[driver, prefix])
        self.assertEqual(player.scan_objects(trial, combined=True)['objects'], [driver])
        with self.assertRaises(ValueError):
            player.scan_objects(trial, combined=True, bitmap_wrappers=True)
        with self.assertRaises(ValueError):
            player.scan_objects(dict(trial, objects=[dict(driver, sha256=cold_spike.COLD_DRIVER), prefix]),
                                combined=True)

    def test_combined_transform_execution_and_stream(self):
        from tools.perf import compose_cold as compose, lean_engine
        record = json.loads((REPORT/'combined-transform-checks-local.json').read_bytes())
        fixed = record.pop('compose')
        self.assertEqual(fixed, dict(baseline=lean_engine.LEAN_COLD, candidate=compose.LEAN_COMBINED_TRANSFORM,
                         checks=1974, guestBytes=1 << 30, expected=dict(hits=528, attempts=1692, guards=36, short=1128)))
        self.check_six(self.record('combined-transform', compose.COMBINED_TRANSFORM, record))
        served = json.loads((REPORT/'combined-transform-stream-local.json').read_bytes())
        self.assertEqual(served['engine'], fixed['candidate'])
        self.assertTrue(all(served[k] for k in ('cleaned', 'lockCache', 'leanEngine', 'combinedTransform',
                            'coldSpike', 'musicTimer', 'mergePasses', 'shortDistance', 'backgroundPathing')))
        cold, warm = (served['stream'][k] for k in ('cold', 'warm'))
        self.assertEqual(cold['engine']['raw'], 119402751)
        self.assertEqual(cold['requested'], cold['engine']['requested']+3*65536)
        self.assertEqual(cold['engine']['encoded'], warm['engine']['cached'])
        self.assertEqual((warm['ranges'], warm['requested']), (0, 18307))
        self.assertLessEqual(cold['largest'], 131072)
        self.assertLessEqual(cold['requestPeak100ms'], 262144)
        self.assertLessEqual(cold['requestPeak1s'], 2 << 20)

    def test_combined_transform_player(self):
        from argparse import ArgumentParser
        from tools.perf import compose_cold as compose, play_compact as player
        parser = ArgumentParser()
        player.add_modes(parser, allow_scan=True)
        self.assertFalse(parser.parse_args([]).combined_transform)
        self.assertTrue(parser.parse_args(['--combined-transform']).combined_transform)

        def choose(**flags):
            return player.engine_hash(False, False, combined_transform=True, **flags)

        self.assertEqual(choose(scan=True), compose.COMBINED_TRANSFORM)
        self.assertEqual(choose(scan=True, lean_engine=True), compose.LEAN_COMBINED_TRANSFORM)
        with self.assertRaises(ValueError):
            choose()
        for key in ('planes', 'combined', 'bitmap_wrappers', 'watch_pair', 'frontier', 'zero_stos'):
            with self.assertRaises(ValueError):
                choose(scan=True, **{key: True})
        prefix = dict(source='prefix.cpp', sha256=cold_spike.COLD_PREFIX)
        driver = dict(source='driver.cpp', sha256=compose.COMBINED_TRANSFORM_DRIVER)
        record = dict(latePrefix=True, objects=[driver, prefix])
        self.assertEqual(player.scan_objects(record, combined_transform=True)['objects'], [driver])
        for opts in ({'combined': True}, {'combined': True, 'combined_transform': True}):
            with self.assertRaises(ValueError):
                player.scan_objects(record, **opts)
        with self.assertRaises(ValueError):
            player.scan_objects(dict(record, objects=[dict(driver, sha256=cold_spike.COLD_DRIVER), prefix]),
                                combined_transform=True)

    def paired(self, mode, digest):
        from tools import accept_exterior as exterior
        from tools.perf import approach, locked_pair, lock_cache, lock_soak
        path = REPORT / f'{mode}-distance-60s-1920x1080-{digest[:12]}-local.json'
        data = json.loads(path.read_bytes())
        game = data['reload']
        self.assertEqual(game['wasmSha256'], digest)
        self.assertEqual(data['sidecarSha256'], lock_cache.DIGEST)
        self.assertEqual(data['probe'], mode)
        self.assertEqual(data['probeModes'], dict(A='off', B='on'))
        self.assertEqual(data['preset'], 'distance')
        self.assertEqual(data['summary']['approach'], approach.verify(game))
        lock_soak.check_preset(data['ini'], 'distance')
        exterior.check_audio(game, restart=True)
        rows = game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        measured = locked_pair.verify(rows, mode)
        for key, result in measured.items():
            self.assertEqual(result, data['summary'][key])
        orders = ('ABBABAAB', 'BAABABBA')
        def results(field):
            return tuple(measured['orders'][order][field] for order in orders)
        return results, [measured['probeCoverage'][order] for order in orders]

    def test_combined_pair(self):
        from tools.perf import combined
        results, coverage = self.paired('combined', CONTROL)
        self.assertEqual(results('groups'), (166, 158))
        self.assertEqual(results('bFaster'), (111, 93))
        self.assertEqual(results('medianSavedMs'), (0.275, 0.2875))
        for window in coverage:
            self.assertEqual(set(window['paths']), set(combined.PROBES))
            self.assertTrue(all(v['hits'] > 0 for v in window['paths'].values()))

    def test_dynamic_pair(self):
        results, coverage = self.paired('dynamic-tail', DYNAMIC)
        self.assertEqual(results('groups'), (153, 155))
        self.assertEqual(results('bFaster'), (48, 35))
        self.assertEqual(results('medianSavedMs'), (-0.6, -0.775))
        self.assertEqual([v['hits'] for v in coverage], [107221343, 110015441])

    def verify_continuous(self, name, digest):
        from tools import accept_exterior as exterior
        from tools.perf import camera_match, frame_budget, lock_cache, opt_soak, stability
        path = REPORT / f'{name}-distance-120s-1920x1080-{digest[:12]}-local.json'
        data = json.loads(path.read_bytes())
        game = data['reload']
        ref = json.loads((REPORT/'resident-distance-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        self.assertEqual(game['wasmSha256'], digest)
        self.assertEqual(data['sidecarSha256'], lock_cache.DIGEST)
        self.assertEqual(data['soakSeconds'], 120)
        exterior.check_audio(game, restart=True)
        rows = game['soak']
        exterior.check_batches(rows)
        exterior.frame_io_summary(rows)
        self.assertTrue(camera_match.compare(ref, data)['comparable'])
        self.assertFalse(any('probes' in w or 'paired' in w for w in rows))
        measured = opt_soak.verify(data, 'distance')['all']
        budget = frame_budget.budget(rows)
        metrics = stability.analyze(data)['metrics']
        excess = frame_budget.excess(rows[1:])
        self.assertAlmostEqual(excess['totalMs'], excess['pauseMs'] + excess['residualAtMost50Ms']
                               + excess['residualOver50Ms'])
        return rows, measured, budget, metrics, excess

    def test_combined_release(self):
        from tools.perf import combined
        rows, measured, budget, metrics, excess = self.verify_continuous('combined', combined.LEAN_COMBINED)
        self.assertAlmostEqual(excess['totalMs'], 19468.6)
        self.assertEqual(measured['intervals'], 6034)
        self.assertAlmostEqual(measured['fps'], 50.269, places=3)
        self.assertEqual(metrics['worst10sFps'], [44.9, 44.9])
        self.assertEqual((budget['over100'], budget['residualOver100']), (5, 4))
        self.assertEqual(budget['received'], 14637851)
        self.assertEqual(budget['pageReceipts']['activeFrames'], 76)
        slowest = max((row, locks) for window in rows[1:]
                      for row, locks in zip(window['frameRows'], window['locks'], strict=True))
        self.assertEqual(slowest, ([246400, 371, 0, 300], 259658))

    def check_stream(self, name, digest, blocks, upgrade, cold):
        from tools.perf.lean_engine import LEAN_COLD
        record = json.loads((REPORT / f'{name}-stream-local.json').read_bytes())
        old, new, load = record['previous'], record['anchored'], record['load']
        self.assertEqual((old['sha'], new['sha']), (LEAN_COLD, digest))
        self.assertEqual((new['reusable'], new['blocks']), blocks)
        self.assertEqual(new['upgrade'], upgrade)
        self.assertEqual(new['cold'], cold)
        self.assertEqual(load['upgrade']['changed']['requested'], upgrade)
        self.assertEqual(load['cold']['requested'], cold)
        self.assertEqual(load['warm']['requested'], new['metadata'])
        self.assertLessEqual(load['cold']['largest'], 131072)

    def test_player_upgrade(self):
        from tools.perf import combined
        self.check_stream('combined', combined.LEAN_COMBINED, (7, 115), 13275754, 16249250)

    def test_inline_build(self):
        from tools.perf import combined
        self.check_six(self.record('combined-inline', combined.INLINE))
        self.check_stream('combined-inline', combined.LEAN_INLINE, (110, 116), 883423, 16243337)
        old = json.loads((REPORT / 'combined-stream-local.json').read_bytes())
        new = json.loads((REPORT / 'combined-inline-stream-local.json').read_bytes())
        self.assertEqual(new['sharedAnchor'], old['sharedAnchor'])
        self.assertEqual(new['previous'], old['previous'])
        self.assertLess(new['anchored']['upgrade'], old['anchored']['upgrade'] / 10)

    def test_local_inlining(self):
        from tools.perf import combined, lod_math, lookup_match, state_parent
        driver = lod_math.FAST + state_parent.FAST + lookup_match.FAST
        code = combined.inline_helpers(driver)
        self.assertEqual(code.count('lod_store(c,'), 4)
        self.assertEqual(code.count('[[clang::always_inline]]'), 1)
        self.assertEqual(code.count('__attribute__((always_inline))'), 3)
        for invalid in (driver + lod_math.FAST, driver.replace('static bool state_parent(', ''),
                        driver.replace('static inline bool lookup_match(', '')):
            with self.assertRaises(ValueError):
                combined.inline_helpers(invalid)

    def test_inline_release(self):
        from tools.perf import combined
        rows, measured, budget, metrics, excess = self.verify_continuous('combined-inline', combined.LEAN_INLINE)
        self.assertEqual(measured['intervals'], 6020)
        self.assertAlmostEqual(measured['fps'], 50.153, places=3)
        self.assertEqual(metrics['worst10sFps'], [45.6, 45.6])
        self.assertEqual((budget['over100'], budget['residualOver100']), (1, 1))
        self.assertEqual(budget['received'], 14155776)
        self.assertEqual(budget['pageReceipts']['maxBytes'], 851968)
        self.assertAlmostEqual(excess['residualAtMost50Ms'] / excess['totalMs'], 0.8804, places=4)
        slowest = max((row, locks) for window in rows[1:]
                      for row, locks in zip(window['frameRows'], window['locks'], strict=True))
        self.assertEqual(slowest, ([231000, 375, 0, 400], 246350))

    def test_paired_flags(self):
        data = self.record('paired-flags', '5cc5527df32318e91131a10d918f19ee88c42b7d69b81a673c0d2358fcec9a4c')
        self.check_six(data)
        for name in ('lod_math', 'state_parent', 'type_scan', 'type_miss'):
            self.assertTrue(data[name]['release'])

    def test_paired_flags_upgrade(self):
        from tools.perf import combined, lean_engine
        report = json.loads((REPORT / 'paired-flags-stream-local.json').read_bytes())
        old, new, load = report['previous'], report['anchored'], report['load']
        self.assertEqual(old['sha'], combined.LEAN_INLINE)
        self.assertEqual(new['sha'], lean_engine.LEAN_PAIRED_FLAGS)
        self.assertEqual((new['reusable'], new['blocks']), (110, 115))
        self.assertEqual(new['upgrade'], 881293)
        self.assertEqual(load['upgrade']['changed']['requested'], new['upgrade'])
        self.assertEqual(load['cold']['requested'], new['cold'])
        self.assertEqual(load['warm']['requested'], new['metadata'])
        self.assertLessEqual(load['cold']['largest'], 131072)

    def test_paired_flags_timing(self):
        from tools.perf import lean_engine
        rows, measured, budget, metrics, excess = self.verify_continuous('paired-flags', lean_engine.LEAN_PAIRED_FLAGS)
        self.assertEqual(measured['intervals'], 6445)
        self.assertAlmostEqual(measured['fps'], 53.696, places=3)
        self.assertEqual(metrics['worst10sFps'], [51.0, 51.0])
        self.assertEqual((budget['over100'], budget['residualOver100']), (1, 1))
        self.assertEqual(budget['received'], 13565952)
        self.assertEqual(budget['pageReceipts']['maxBytes'], 917504)
        self.assertAlmostEqual(excess['residualAtMost50Ms'], 10602.882)
        slowest = max((row, locks) for window in rows[1:]
                      for row, locks in zip(window['frameRows'], window['locks'], strict=True))
        self.assertEqual(slowest, ([227101, 376, 0, 400], 248277))
