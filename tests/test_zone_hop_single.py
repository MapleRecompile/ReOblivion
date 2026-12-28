import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.build_client import region_router, sha
from tools.perf import zone_hop, zone_hop_single as single
from tools.perf.zone_dot import HEADER, ZONE


class SingleHop(unittest.TestCase):
    def setUp(self):
        a,b,c=0x401010,0x401210,0x401410
        # A and B form a cycle. C has no incoming edge, so its original
        # implementation must have no reachable reference from run.
        self.rows={pc:dict(exit='jump',targets=[hex(t-0x400000)]) for pc,t in [(a,b),(b,a),(c,b)]}
        self.router=region_router(tuple(self.rows),indexed=True,front=True,wide=True)
        self.header='// identical shared helpers\n'
        self.driver=self.router+self.router.replace('bool region(','bool trial_region(')+'''extern "C" {
uint32_t dynamic_base() { return 0xce0000u; }
uint32_t run(uint32_t budget);
uint32_t run_watched(uint32_t budget) { return run(1); }
uint32_t run(uint32_t budget) {
    return trial_region(&cpu,target,budget,previous);
}
}
'''+self.header+HEADER+'00401010(X86* c) {}\n'
        self.regions=self.header+''.join(HEADER+f'{pc:08x}(X86* c) {{}}\n' for pc in self.rows)
        self.regions+=''.join(ZONE+f'''{pc&~511:08x}(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {{
    switch (va) {{
    case {pc:#x}u:
        hot_{pc:08x}(c);
        prev={pc:#x}u;
        return true;
    default: return false;
    }}
}}
''' for pc in self.rows)

    def test_one_kernel_and_only_reachable_destinations(self):
        manifest=dict(sceneRegions=list(map(hex,self.rows)),exports=['run','run_watched'],generator={},
                      sources=['driver.cpp','regions.cpp'],files={'regions.cpp':
                      'e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774'})
        with TemporaryDirectory() as tmp:
            src=Path(tmp)
            (src/'driver.cpp').write_text(self.driver)
            (src/'regions.cpp').write_text(self.regions)
            (src/'manifest.json').write_text(json.dumps(manifest))
            with patch.object(zone_hop,'snapshot',return_value=manifest), \
                    patch.object(zone_hop,'graph',return_value=self.rows):
                single.rewrite(src)
            result=json.loads((src/'manifest.json').read_bytes())
            self.assertEqual(result['sources'],['driver.cpp','regions.cpp'])
            self.assertEqual(result['exports'],['run','run_watched'])
            self.assertEqual(result['files']['driver.cpp'],sha(src/'driver.cpp'))
            self.assertFalse((src/'prefix.cpp').exists())
            code=(src/'driver.cpp').read_text()
            self.assertTrue(code.startswith(self.router))
            active=code[len(self.router):]
            for text in ('run_prefix','trial_region(','if (hop_zone_','return zone_00401400(','if (zone_00401400('):
                self.assertNotIn(text,active)
            self.assertEqual(active.count('return hop_zone_'),3)
            self.assertEqual(active.count('if (zone_00401200('),2)
            self.assertEqual(active.count('if (zone_00401000('),1)
            self.assertEqual(active.count(self.header),1)
            self.assertEqual(active.count(HEADER+'00401010('),1)
            self.assertEqual(active.count('hop_hot_00401010('),2)
            self.assertIn('return run(1);',active)
            self.assertIn('return hop_region(&cpu,target,budget,previous);',active)

    def test_reject_drift(self):
        pair,extra=zone_hop.paired(self.driver,self.regions,self.rows)
        for bad,prefix in [(pair.replace('run_prefix(','changed('),extra),
                           (pair,extra.replace('if (zone_','if (hop_zone_')),(pair,extra[1:])]:
            with self.assertRaises(ValueError):
                single.merge(self.driver,bad,self.header,prefix)
