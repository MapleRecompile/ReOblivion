import re
import unittest
from pathlib import Path
from unittest.mock import patch
from urllib.parse import urljoin

from tools.accept_winmain import check, ROOT


class GateRoutes(unittest.TestCase):
    def test_closed_browser_routes_cover_gate_and_dialogue_static_imports(self):
        # Intercept before packing assets. This exercises the real route selection
        # without requiring a local game installation or a generated layout.
        def read(path):
            if path==ROOT/'generated/post/initializers/initializers.json':
                return b'{"layout":{}}'
            return original(path)
        original=Path.read_bytes
        for mode in ('gate','dialogue'):
            with self.subTest(mode=mode),patch.object(Path,'read_bytes',read), \
                    patch('tools.accept_winmain.packed_check') as packed:
                check(ROOT/'build/post',None,None,False,packed=True,**{mode:True})
                routes=packed.call_args.args[5]
                pending=['/tools/gate_input.mjs','/tests/host/gate_audio.mjs']
                if mode=='dialogue':
                    pending.append('/tools/dialogue_input.mjs')
                visited=set()
                while pending:
                    path=pending.pop()
                    if path in visited:
                        continue
                    visited.add(path)
                    self.assertIn(path,routes)
                    mime,body=routes[path]
                    self.assertEqual(mime,'text/javascript')
                    for spec in re.findall(r"""^import\s+.*?from\s*['"]([^'"]+)""",body().decode(),re.M):
                        pending.append(urljoin(path,spec))
                self.assertNotIn('/tools/save_probe.mjs',routes)
                self.assertNotIn('/tools/trace.mjs',routes)
