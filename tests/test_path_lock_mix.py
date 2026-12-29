import json
import os
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, outdoor_io, path_lock_mix as trial, quick_soak


class PathLockMix(unittest.TestCase):
    def test_routes(self):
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
            code = files[trial.SOAK][1]()
            for marker in (b'mixRows.push(', b'timedPromotions:', b'pageIO:'):
                self.assertEqual(code.count(marker), 1)
            for key in (lock_soak.RUNTIME, trial.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=files[key][1](), check=True)
            build = Path(os.getenv('REOBLIVION_SCALAR_BUILD', ROOT/'build/fps-source/cold'))
            if not (build/'oblivion.wasm').is_file():
                self.skipTest('requires local engine')
            self.assertEqual(quick_soak.digest(build/'oblivion.wasm'), outdoor_io.outdoor_engine.ENGINES['cold'])
            subprocess.run(['node', 'tests/perf/path_lock_mix.mjs', host, build.resolve()], cwd=ROOT, check=True)

    def test_mix(self):
        row = [11, 10, 2, 1, 1, 5, 1, 1, 2]
        a = dict(frame=0, mixRows=[], mixTotals=[0]*9, lockHits=0)
        b = dict(frame=1, mixRows=[row], mixTotals=row, lockHits=20, locks=[20], frameRows=[[102000000, 1, 0, 0]])
        event = trial.summarize([a, b])['near102s']
        self.assertEqual([event[key] for key in ('otherExtra', 'otherLocks', 'unknown', 'leaves')], [1, 1, 1, 9])
        for changes in (dict(mixRows=[]), dict(mixTotals=[0]*9), dict(locks=[10]),
                        dict(mixRows=[row[:8]+[4]]), dict(mixRows=[[1]*9])):
            with self.assertRaises(ValueError):
                trial.summarize([a, b | changes])

    def test_accepted_outdoor_mix_and_window_peak(self):
        data = json.loads((REPORT/'path-lock-mix-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        result = trial.evidence(data)
        mix = result['lockMix']
        peak = mix['near102s']
        self.assertEqual(peak, mix['mostLocks'])
        self.assertNotEqual(peak['frame'], mix['near102sSlowest']['frame'])
        self.assertEqual(peak['enters'], peak['extra']+peak['otherLocks'])
        self.assertEqual(peak['firstMatch']+peak['firstMismatch']+peak['empty'], peak['lookup'])
        samples = data['reload']['soak']
        samples[-1]['mixRows'][-1][0] += 1
        with self.assertRaises(ValueError):
            trial.evidence(data)

    def test_evidence(self):
        data = json.loads((REPORT/'outdoor-cold-timer-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        samples = data['reload']['soak']
        # Synthetic partition of existing lock rows for validator coverage only.
        n = 0
        for s in samples:
            s['mixRows'] = [[hits//2]+[0]*8 for hits in s.get('locks', [])]
            n += sum(r[0] for r in s['mixRows'])
            s['mixTotals'] = [n]+[0]*8
        data.update(mixIO3=True, mixTimer=True, sidecarSha256=trial.DIGEST, lockMix=trial.summarize(samples))
        self.assertEqual(trial.evidence(data)['timers'], [9, 10, 10, 8])
        for changes in (dict(mixTimer=False), dict(lockMix={}), dict(sidecarSha256='bad')):
            with self.assertRaises(ValueError):
                trial.evidence(data | changes)
