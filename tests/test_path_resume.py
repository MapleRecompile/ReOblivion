from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_ini_soak import routes
from tools.analyze.pe import ROOT
from tools.perf import lock_soak, opt_soak, path_phases, path_resume


class PathResume(unittest.TestCase):
    def test_integrated_hooks(self):
        with TemporaryDirectory() as tmp:
            host = Path(tmp)
            path_phases.prepare(host)
            modules = routes()
            media = '/web/host/media_graph.mjs'
            modules['/profile'] = 'application/json', lambda: b'{"path":""}'
            for key in (lock_soak.RUNTIME, lock_soak.CRITICAL, '/web/host/startup.mjs',
                        '/web/host/locals.mjs', media):
                modules[key] = 'text/javascript', (ROOT/key[1:]).read_bytes
            lock_soak.install(modules, host, timing=True, seconds=120)
            opt_soak.instrument(modules)
            path_resume.instrument(modules)
            path_phases.instrument(modules)
            for name in (media, path_resume.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=modules[name][1](), check=True)
            self.assertIn(b'service.boosts=resume.boosts', modules[media][1]())
            self.assertIn(b'rt.serviceMusic.boosts()-priorBoosts', modules[path_resume.SOAK][1]())

    def test_pooled_events_and_time_bounds(self):
        samples = [dict(frame=0),
                   dict(frame=2, parks=[[1, 10, 1], [1, 2, 0]], frameRows=[[500, 1, 0, 11], [200, 1, 0, 0]]),
                   dict(frame=3, parks=[[3, 20001, 1]], frameRows=[[25000, 2, 0, 20003]])]
        self.assertEqual(path_resume.summarize(samples),
                         dict(parks=3, boosts=2, over20ms=1, totalUs=20013, longestUs=20001))
        with self.assertRaises(ValueError):
            path_resume.summarize([dict(frame=0, parks=[[0, 1, 1]]), *samples[1:]])
        for rows in ([[3, 1, 2]], [[2, 1, 0]], [[3, -1, 0]], [[3, 20000, 0], [3, 100, 0]],
                     [[3, 1, True]], [[4, 0, 1]]):
            with self.assertRaises(ValueError):
                path_resume.summarize([*samples[:2], dict(samples[-1], parks=rows)])
