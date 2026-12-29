import subprocess
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from tests.test_ini_soak import routes
from tools.analyze.pe import ROOT
from tools.perf import lock_soak, opt_soak, path_callers


class PathCallers(unittest.TestCase):
    def test_helper(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp)
            path_callers.prepare(host)
            modules = routes()
            modules['/profile'] = 'application/json', lambda: b'{"path":""}'
            for name in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs', '/web/host/locals.mjs'):
                modules[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
            lock_soak.install(modules, host, timing=True, seconds=120)
            opt_soak.instrument(modules)
            path_callers.instrument(modules)
            for name in (lock_soak.RUNTIME, path_callers.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=modules[name][1](), check=True)
            source = modules[lock_soak.RUNTIME][1]().decode()
            begin = source.index('  const pathClock=')
            end = source.index('  function advance(thread,pc)', begin)
            harness = (ROOT/'tests/perf/path_callers.mjs').read_text()
            subprocess.run(['node', '--input-type=module', '-', str(host/'lock.wasm')],
                           input=source[begin:end]+harness, text=True, check=True)

    def test_intervals(self):
        marks = [[100, 5, 1, 1, 0], [200, 6, 1, 10, 1], [1700, 1, 1, 50, 4]]
        rows = [[240, 1, 0x4d0ffb], [490, 2, 0x63474d], [720, 3, 0x63474d], [900, 1, 0x4d0ffb]]
        points = [[0x631e04, 0], [0x631e04, 0], [0x631dee, 4]]
        trace = dict(frame=2, points=points, rows=rows)
        result = path_callers.profile(marks, trace)
        self.assertEqual(result['totals'], dict(us=1500, gaps=1, locks=40, lookups=3, checkUs=230))
        self.assertEqual(result['sites'][0], dict(site='thread@0x4d0ffb', hits=2, gaps=1, coverageUs=1500, slow=1))
        self.assertEqual(result['intervals'][0]['us'], 800)
        for bad in [dict(rows=rows[:-1]), dict(rows=rows[::-1]), dict(points=points[:-1]),
                    dict(points=[points[0], [0x637779, 0], points[2]])]:
            with self.assertRaises(ValueError):
                path_callers.profile(marks, dict(trace, **bad))
