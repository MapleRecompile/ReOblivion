import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import outdoor_engine as engine


class OutdoorEngine(unittest.TestCase):
    def test_freeze_script_bytes_only(self):
        calls = []
        def routes(version):
            return {'/shader.js': ('text/javascript', lambda: version),
                    '/web/audio.mjs': ('text/javascript', lambda: version+b'2'),
                    '/asset/0': ('binary', lambda: calls.append(1)),
                    '/profile': ('application/json', lambda: version)}
        a, b = routes(b'v1'), routes(b'v2')
        pinned = {}
        digest = engine.freeze(a, pinned)
        self.assertNotEqual(engine.freeze(routes(b'v2')), digest)
        self.assertEqual(engine.freeze(b, pinned), digest)
        self.assertEqual(b['/shader.js'][1](), b'v1')
        self.assertEqual(b['/web/audio.mjs'][1](), b'v12')
        self.assertEqual(b['/profile'][1](), b'v2')
        self.assertFalse(calls)
        del b['/shader.js']
        with self.assertRaisesRegex(ValueError, 'script set'):
            engine.freeze(b, pinned)

    def test_reject_probe_and_split_hosts(self):
        name = 'path-resume-lighting-1-distance-120s-1920x1080-76eefdad55d6-local.json'
        data = json.loads((REPORT/name).read_bytes())
        with self.assertRaisesRegex(ValueError, 'unexpected player build'):
            engine.verify(data, 'cold')
        with self.assertRaisesRegex(ValueError, 'different host scripts'):
            engine.compare(dict(hostDigest='a'), dict(hostDigest='b'))

    def test_pinned_exterior(self):
        cold, inline = [json.loads((REPORT/name).read_bytes()) for name in (
            'outdoor-cold-120s-1920x1080-76eefdad55d6-local.json',
            'outdoor-inline-120s-1920x1080-7a071cbb656d-local.json')]
        result = engine.compare(cold, inline)
        self.assertEqual(cold['hostDigest'], '6a50bc347377b5455c03846a0ad4a017f48f7197a9a0babe11a4c25e5ae4e58a')
        for data in (cold, inline):
            self.assertEqual(data['reload']['music']['underruns'], 0)
            self.assertEqual(data['pathTrial']['mostLocks']['waitMs'], 0)
        self.assertEqual(inline['summary']['frames']['all']['intervals'], 6910)
        self.assertEqual(result['runs'][1]['timing']['metrics']['worst10sFps'], [53.5, 53.5])
        self.assertEqual(cold['summary']['frames']['all']['intervals'], 6632)
        self.assertTrue(result['camera']['comparable'])
        self.assertAlmostEqual(result['camera']['delta']['meanMs'], -0.72925, places=4)
        inline['reload']['soak'][-1]['frameRows'].pop()
        with self.assertRaises(ValueError):
            engine.verify(inline, 'inline')
