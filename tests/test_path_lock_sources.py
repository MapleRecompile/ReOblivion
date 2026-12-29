import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, outdoor_io, path_lock_sources as trial, quick_soak


class LockSources(unittest.TestCase):
    def test_helper(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp).resolve()
            trial.prepare(host)
            files = routes()
            files['/profile'] = 'application/json', lambda: b'{"path":""}'
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs',
                        '/web/host/locals.mjs', '/web/host/media_graph.mjs'):
                files[key] = 'text/javascript', (ROOT/key[1:]).read_bytes
            lock_soak.install(files, host, timing=True, seconds=120)
            opt_soak.instrument(files)
            outdoor_io.instrument_timer(files)
            trial.instrument(files)
            files['/profile'] = 'application/json', lambda: b'{"files":[{"bytes":68192}],"frameIO":true}'
            quick_soak.audio_routes(files)
            code = files[trial.mix.SOAK][1]()
            for marker in (b'sourceRows.push(', b'timedPromotions:', b'pageIO:'):
                self.assertEqual(code.count(marker), 1)
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, trial.mix.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=files[key][1](), check=True)
            build = Path(os.getenv('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-locks/cold'))
            if not (build/'oblivion.wasm').is_file():
                self.skipTest('requires local engine')
            self.assertEqual(quick_soak.digest(build/'oblivion.wasm'), outdoor_io.outdoor_engine.ENGINES['cold'])
            subprocess.run(['node', 'tests/perf/path_lock_sources.mjs', host, build.resolve()], cwd=ROOT, check=True)

    def test_partition(self):
        cached = dict(enters=12, leaves=8, otherLocks=10)
        row = [[5, 1, 2, 3, 0], 2, 1, 0, [[0x401a67, 8, 2]]]
        result = trial.report(trial.decode(row, cached))
        self.assertEqual(result['ranked'], [dict(site='0x401a67', cached=8, js=2)])
        self.assertEqual(result['jsShare'], 6/26)
        for idx, invalid in [(0, [0, 0, 1, 0, 0]), (1, 3), (2, 4), (4, [[0, 8, 2]]), (4, row[4]*2)]:
            bad = row.copy()
            bad[idx] = invalid
            with self.assertRaises(ValueError):
                trial.decode(bad, cached)

    def test_replay(self):
        data = json.loads((REPORT/'path-lock-mix-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        samples = data['reload']['soak']
        for sample in samples:
            sample['jsTotals'] = [0]*5
            sample['sourceRows'] = [[[0]*5, row[0]-row[1], 0, 0, []] for row in sample['mixRows']]
        sources = trial.summarize(samples)
        data.update(lockSources=sources, sidecarSha256=trial.DIGEST)
        result = trial.evidence(data)['lockSources']
        self.assertEqual(result['peaks']['mostCached']['frame'], 4187)
        groups = result['groups']
        self.assertEqual(groups['all']['frames'], 4819)
        self.assertEqual(groups['received']['frames'], 81)
        self.assertEqual(groups['ordinary']['frames']+groups['slow']['frames'], 4738)
        samples[1]['jsTotals'][0] = 1
        with self.assertRaisesRegex(ValueError, 'JS totals disagree'):
            trial.summarize(samples)

    def test_recorded_sources(self):
        data = json.loads((REPORT/'path-lock-sources-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        sources = trial.evidence(data)['lockSources']
        groups = sources['groups']
        self.assertEqual([groups[k]['frames'] for k in ('ordinary', 'slow', 'received')], [4903, 53, 76])
        self.assertEqual(groups['ordinary']['ranked'][0], dict(site='0x6f1a3f', cached=2480772, js=1163689))
        self.assertEqual(groups['ordinary']['jsShare'], 2065472/25126607)
        peak = sources['peaks']['near102s']
        self.assertEqual(peak['frame'], 4376)
        self.assertEqual(peak['ranked'][0]['site'], '0x401a67')
        self.assertEqual(peak['jsShare'], 1245/75218)
        data['lockSources']['groups']['ordinary']['ranked'][0]['js'] += 1
        with self.assertRaisesRegex(ValueError, 'changed sources'):
            trial.evidence(data)
