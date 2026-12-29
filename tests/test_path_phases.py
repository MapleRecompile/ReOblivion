import subprocess
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from tests.test_ini_soak import routes
from tools.analyze.pe import ROOT
from tools.perf import path_phases, lock_soak, opt_soak


class PathPhases(unittest.TestCase):
    def test_phase_probe(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp)
            path_phases.prepare(host)
            subprocess.run(['node', 'tests/perf/path_phases.mjs', str(host/'lock.wasm')], cwd=ROOT, check=True)
            modules = routes()
            modules["/profile"] = "application/json", lambda: b'{"path":""}'
            for name in (lock_soak.RUNTIME, lock_soak.CRITICAL, "/web/host/startup.mjs", "/web/host/locals.mjs"):
                modules[name] = 'text/javascript', (ROOT/name[1:]).read_bytes
            lock_soak.install(modules, host, timing=True, seconds=120)
            opt_soak.instrument(modules)
            path_phases.instrument(modules)
            for name in (lock_soak.RUNTIME, path_phases.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=modules[name][1](), check=True)

    def test_nested(self):
        marks = [[10, 1, 1, 3, 1], [30, 3, 2, 9, 3], [75, 4, 2, 15, 5], [90, 2, 1, 17, 5]]
        def analyze(events):
            return path_phases.summarize([dict(frame=0, phases=[]),
                dict(frame=1, phases=[[1, 6, events]], locks=[20], pathRows=[[1, 0, 1]],
                     frameRows=[[100, 1, 0, 0]])])
        self.assertEqual(analyze(marks)['firstSearch']['parts'],
                         dict(before=[10, 3, 1], submit=[35, 8, 2], search=[45, 6, 2], outside=[10, 3, 1]))
        for bad in [marks[:-1], marks[1:], marks[::-1], marks[:1]+marks[3:],
                    [*marks[:2], [80, 4, 1, 14, 4], marks[-1]], [*marks[:3], [90, 2, 1, 16, 7]]]:
            with self.assertRaises(ValueError):
                analyze(bad)
