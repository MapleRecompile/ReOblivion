import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.build_client import region_router, sha, snapshot
from tools.perf.paired_walk import combine


class PairedWalk(unittest.TestCase):
    def test_separate_routers_shared_cpu(self):
        with TemporaryDirectory() as tmp:
            a,b,out=(Path(tmp)/name for name in ('a','b','combined'))
            def write(path,pc,code='return 0;'):
                path.mkdir(exist_ok=True)
                router=region_router((pc,),indexed=True,front=True)
                (path/'driver.cpp').write_text(router+'extern "C" {\nuint32_t run(uint32_t budget) {\n'+code+'\n}\n}\n')
                (path/'regions.cpp').write_text(f'bool zone_{pc:08x}();')
                sources=['driver.cpp','regions.cpp']
                data=dict(schema=1,profile='pair',sceneRegions=[hex(pc)],sources=sources,exports=['run'],
                          files={k:sha(path/k) for k in sources},generator={})
                (path/'manifest.json').write_text(json.dumps(data))
            write(a,0x401000)
            write(b,0x403000)
            combine(a,b,out)
            self.assertEqual(snapshot(out)['exports'],['run','run_prefix'])
            self.assertIn('prefix_zone_00401000',(out/'prefix.cpp').read_text())
            self.assertIn('prefix_region(',(out/'driver.cpp').read_text())
            self.assertEqual(snapshot(a)['exports'],['run'])
            write(b,0x403000,'return 2;')
            with self.assertRaisesRegex(ValueError,'mismatched drivers'):
                combine(a,b,out)
