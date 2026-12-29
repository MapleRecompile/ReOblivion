from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import prepare, routes
from tools.perf import frame_setters_soak as soak
from tools.perf.scalar_batch import ROOT


class SetterTiming(unittest.TestCase):
    def test_lock_routes_with_and_without_positional_setters(self):
        original = soak.lock_soak.install
        names = ('/web/host/com.mjs', '/web/host/d3d_device.mjs')
        for control in (True, False):
            with TemporaryDirectory() as directory:
                host = Path(directory)
                prepare(host)
                files = routes()
                for name in names:
                    path = ROOT/name[1:]
                    (host/name[1:]).write_bytes(path.read_bytes())
                    files[name] = ('text/javascript', path.read_bytes)
                with soak.configuration(control) as stamps:
                    soak.lock_soak.install(files, host, timing=True, seconds=120)
                self.assertIs(soak.lock_soak.install, original)
                self.assertEqual(set(stamps), set(names))
                for name in names:
                    code = files[name][1]()
                    self.assertEqual(code == (ROOT/name[1:]).read_bytes(), control)
                    self.assertEqual(b'deviceSetter' in code, not control)
                    self.assertNotIn(b'export let arrays=', code)
                self.assertIn(b'lockBatch(true)', files[soak.lock_soak.RUNTIME][1]())
