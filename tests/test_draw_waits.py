import unittest

from tools.accept_exterior import ROOT, poll_soak_routes
from tools.perf.draw_waits import instrument, validate


class DrawWaits(unittest.TestCase):
    def test_combines_with_poll_and_rejects_incomplete_records(self):
        paths=('/tests/host/exterior_soak.mjs','/web/host/startup.mjs',
               '/web/gpu/fixed.mjs','/web/gpu/programmable.mjs')
        routes={name:('text/javascript',(ROOT/name[1:]).read_bytes) for name in paths}
        poll_soak_routes(instrument(routes))
        code=routes[paths[0]][1]()
        self.assertIn(b'waits=0',code)
        self.assertIn(b'import {waits as drawWaitProbe}',code)
        self.assertIn(b'drawWaitProbe.take()',code)
        self.assertIn(b'drawWaitProbe.start()',code)
        for path in paths[2:]:
            self.assertEqual(routes[path][1]().count(b'drawWaitProbe.observe('),1)
        with self.assertRaises(ValueError):
            instrument(routes)
        row=dict(frame=2,kind='programmable',us=8000,vertex=3,pixel=7,decl=4,repeat=False)
        def check(**opts):
            return validate([dict(frame=1),dict(frame=4,links={**dict(rows=[row],live=0,dropped=0),**opts})])
        self.assertEqual(check(),dict(promises=1,elapsedUs=8000,over8ms=1))
        for change in [dict(live=1),dict(dropped=1),dict(rows=[dict(row,frame=1)]),
                       dict(rows=[dict(row,repeat=1)]),dict(rows=[dict(row,us=-1)])]:
            with self.assertRaises(ValueError):
                check(**change)
