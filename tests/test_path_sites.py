import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import lock_soak, opt_soak, path_inventory, path_sites


class PathSites(unittest.TestCase):
    def test_helper(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp)
            path_sites.prepare(host)
            modules = routes()
            modules['/profile'] = 'application/json', lambda: b'{"path":""}'
            for name in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs', '/web/host/locals.mjs'):
                modules[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
            lock_soak.install(modules, host, timing=True, seconds=120)
            opt_soak.instrument(modules)
            path_sites.instrument(modules)
            for name in (lock_soak.RUNTIME, path_sites.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=modules[name][1](), check=True)
            # Run the actual injected JS collector around real Wasm bursts.
            source = modules[lock_soak.RUNTIME][1]().decode()
            begin = source.index('  const hitPC=')
            end = source.index('  function advance(thread,pc)', begin)
            harness = (ROOT/'tests/perf/path_sites.mjs').read_text()
            subprocess.run(['node', '--input-type=module', '-', str(host/'lock.wasm')],
                           input=source[begin:end]+harness, text=True, check=True)

    def test_join(self):
        name = 'path-inventory-1-distance-120s-1920x1080-76eefdad55d6-local.json'
        samples = json.loads((REPORT/name).read_bytes())['reload']['soak']
        gaps = []
        frame = path_inventory.summarize(samples, first_gaps=gaps)['firstSearch']['frame']
        for s in samples:
            s['siteTrace'] = None
        window = next(s for s in samples if s['frame'] >= frame)
        marks = next(m for n, _, m in window['phases'] if n == frame)
        counts = next(c for n, c in window['inventoryMarks'] if n == frame)
        # Synthetic histograms with two sites in all eligible intervals.
        rows = [[i, 3, [[0x401a67, 0x66d4ef, 2], [0x41cd8e, 0, 1]]]
                for i, (a, b) in enumerate(zip(marks, marks[1:]))
                if a[1] == 2 and b[1] == 1 and counts[i] == counts[i+1]]
        window['siteTrace'] = dict(frame=frame, rows=rows, hitCount=3*len(rows))
        result = path_sites.summarize(samples)
        self.assertEqual(result['coverage'], path_inventory.coverage(gaps)['withoutSites'])
        self.assertEqual(result['ranked'][0], dict(pc='0x401a67', caller='0x66d4ef', gaps=164, hits=328, us=89400))
        self.assertEqual(result['ranked'][1]['us'], 89400)
        self.assertEqual(result['omitted'], 0)
        for key, value in [('frame', frame+1), ('hitCount', 0), ('rows', rows[1:]), ('rows', rows[::-1])]:
            save = window['siteTrace'][key]
            window['siteTrace'][key] = value
            with self.assertRaises(ValueError):
                path_sites.summarize(samples)
            window['siteTrace'][key] = save

    def test_recorded_returns(self):
        name = 'path-sites-1-distance-120s-1920x1080-76eefdad55d6-local.json'
        data = json.loads((REPORT/name).read_bytes())
        v = path_sites.evidence(data)
        self.assertEqual((v['frame'], v['hits'], v['omitted']), (4043, 26890, 81))
        self.assertEqual(v['coverage'], dict(gaps=166, us=98800, entries=[0]*3, locks=31265))
        self.assertEqual(v['ranked'][:2], [
            dict(pc='0x4529b2', caller='0x0', gaps=166, hits=7201, us=98800),
            dict(pc='0x497b2a', caller='0x66ca59', gaps=166, hits=166, us=98800)])
        data['pathSites']['ranked'][1]['hits'] += 1
        with self.assertRaisesRegex(ValueError, 'changed path site evidence'):
            path_sites.evidence(data)
