import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_lock_soak import prepare, routes
from tools.analyze.pe import REPORT, ROOT
from tools.perf import setter_pair as pair


class SetterPair(unittest.TestCase):
    def test_routes(self):
        with TemporaryDirectory() as folder:
            host = Path(folder)
            prepare(host)
            files = routes()
            for name in (pair.COM, '/web/host/d3d_device.mjs'):
                path = ROOT/name[1:]
                (host/name[1:]).write_bytes(path.read_bytes())
                files[name] = 'text/javascript', path.read_bytes
            with pair.frame_setters_soak.configuration():
                pair.frame_setters_soak.lock_soak.install(files, host, timing=True, seconds=120)
            pair.opt_soak.instrument(files)
            self.assertEqual(set(pair.instrument(files)), {'com', 'soak'})
            for name in (pair.COM, pair.SOAK):
                subprocess.run(['node', '--input-type=module', '--check'], input=files[name][1](), check=True)

    def test_whole_groups_and_unmatched_tail(self):
        for order in pair.PATTERNS:
            modes = [int(order[i % 8] == 'B') for i in range(51)]
            w = dict(frameRows=[[21000-1000*x, 50, 500-250*x, 100] for x in modes],
                     setterRows=[[x, 10, x*10] for x in modes])
            summary = pair.groups([w], order)
            self.assertEqual(summary['groups'], 2)
            self.assertEqual(summary['faster'], 2)
            self.assertEqual(summary['medianMs'], 1)
            self.assertEqual(summary['residualMs'], .75)
            self.assertEqual(summary['calls'], [80, 80])
            with self.assertRaises(ValueError):
                pair.groups([w], order[::-1])
            for i in (0, 40, 50):
                w['setterRows'][i][2] += 1
                with self.assertRaises(ValueError):
                    pair.groups([w], order)
                w['setterRows'][i][2] -= 1

    def test_measured_pairs(self):
        name = 'setter-pair-lighting-120s-1920x1080-76eefdad55d6-local.json'
        data = json.loads((REPORT/name).read_bytes())
        self.assertEqual(pair.verify(data), data['setterPair'])
        for pattern, (count, faster, ms) in zip(pair.PATTERNS, [(361, 188, .0495), (365, 182, -.00025)]):
            row = data['setterPair'][pattern]
            self.assertEqual((row['groups'], row['faster'], row['medianMs']), (count, faster, ms))
            self.assertTrue(all(s['intervals'] == 4*count for s in row['sides']))
        data['frameSetters']['enabled'] = False
        with self.assertRaisesRegex(ValueError, 'missing setter instrumentation'):
            pair.verify(data)
        data['frameSetters']['enabled'] = True
        data['ini']['settings']['specular']['events'][0]['stored'] = '0'
        with self.assertRaisesRegex(ValueError, 'ambiguous override'):
            pair.verify(data)
