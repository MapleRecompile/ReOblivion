import json
import unittest
from copy import deepcopy

from tools.analyze.pe import ROOT
from tools.perf import outdoor_io, quick_soak


class OutdoorIO(unittest.TestCase):
    def test_install_uses_only_requested_files(self):
        name = '/tests/host/exterior_soak.mjs'
        routes = {
            name: ('text/javascript', (ROOT/name[1:]).read_bytes),
            '/profile': ('application/json', lambda: b'{"files":[{"bytes":68192}],"frameIO":true}'),
            '/asset/0/1': ('binary', lambda: self.fail('read before demand')),
        }
        quick_soak.audio_routes(routes)
        config = json.loads(routes['/profile'][1]())
        self.assertEqual((config['ioWindow'], config['pace']), (3, 'balanced-audio'))
        for key in ('cachedReads', 'persistent', 'ioWorker', 'frameIO'):
            self.assertIs(config[key], True)
        self.assertIn('/asset/'+config['assetVersion']+'/0/1', routes)
        self.assertNotIn('/asset/0/1', routes)
        self.assertIn(b'pageIO:', routes[name][1]())
        for module in ('play-page-cache', 'worker-assets', 'page-worker', 'play-pacing'):
            self.assertTrue(routes['/web/'+module+'.mjs'][1]())

    def test_active_windows_and_transfer_budget(self):
        def point(n):
            return dict(received=n*65536, hits=n, resident=dict(reads=n, bytes=n*65536),
                readWindow=dict(width=3, batches=1, overlapped=1),
                ioWorker=dict(requests=n, responses=n, errors=0, pending=0, transferred=n*65536),
                pace=dict(profile='balanced-audio', rate=2097152, cancelled=0,
                          requested=(n-1)*65536, arrived=(n-1)*65536, cachedBytes=65536,
                          requestPeak100ms=262144, requestPeak1s=393216,
                          disk=dict(available=True, hits=0, bytes=0, written=1, queued=0, invalid=0)))
        data = dict(assets=point(7), soak=[dict(frame=i*1000, pageIO=point(i+3), received=(i+3)*65536,
                        demand=dict(received=65536)) for i in range(5)])
        report = outdoor_io.traffic(data)
        self.assertEqual(report['start']['requested'], 131072)
        self.assertEqual([x['requested'] for x in report['windows']], [65536]*4)
        self.assertEqual(report['drain']['received'], 0)
        for path, value in [(('received',), 1), (('pageIO','pace','requestPeak100ms'), 262145),
                            (('pageIO','pace','requested'), 0), (('pageIO','readWindow','width'), 1),
                            (('demand','received'), 0)]:
            changed = deepcopy(data)
            current = changed['soak'][2]
            for key in path[:-1]:
                current = current[key]
            current[path[-1]] = value
            with self.assertRaises(ValueError):
                outdoor_io.traffic(changed)
