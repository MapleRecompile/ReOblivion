import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.build_client import region_router, sha
from tools.perf import zone_pair_store as paired
from tools.perf import zone_pair_store_single as single
from tools.perf.zone_dot_single import single_driver


class SingleStore(unittest.TestCase):
    def test_real_routing_generators_with_synthetic_bodies(self):
        # Execute both existing routing transformations, without a game
        # image, a compiler, or any change to the checked-in source tree.
        report=json.loads((single.REPORT/'walk-zone-pair-store.json').read_bytes())
        hits={int(k,16):v for k,v in report['sites'].items()}
        stores={pc&~511 for pc in hits}
        dots={0x716e00,0x749c00}
        pcs=tuple(sorted([0x401020,*hits,*dots]))
        router=region_router(pcs,indexed=True,front=True,wide=True)
        raw=router+'''extern "C" {
uint32_t run(uint32_t budget);
uint32_t run_watched(uint32_t budget) { return run(1); }
uint32_t run(uint32_t budget) {
    return region(&cpu,target,budget,previous) || dispatch(&cpu,target);
}
}
'''
        header='// shared helpers\n'
        zones=header+''.join(f'bool prefix_zone_{pc:08x}(X86*) {{return true;}}\n' for pc in dots)
        prefix=header+'result=pair_binary<true>();\n'*sum(hits.values())
        driver=single_driver(raw,pcs,zones,dots)
        m=dict(sceneRegions=list(map(hex,pcs)),exports=['run','run_watched'],generator={},
               sources=['driver.cpp','regions.cpp'],files={'regions.cpp':
               'e9ea634060e9ae430f9f8b1112952f7912cba3e1fc50633dfb1af34a8cf76774'})
        with TemporaryDirectory() as tmp:
            src=Path(tmp)
            (src/'driver.cpp').write_text(driver)
            (src/'regions.cpp').write_text(header+single.HEADER)
            (src/'manifest.json').write_text(json.dumps(m))
            with patch.object(paired,'snapshot',return_value=m), \
                    patch.object(paired,'specialize',return_value=(prefix,stores,hits)):
                single.combine(src)
            code=(src/'driver.cpp').read_text()
            actual=json.loads((src/'manifest.json').read_text())
            self.assertEqual(actual['exports'],['run','run_watched'])
            self.assertEqual(actual['sources'],['driver.cpp','regions.cpp'])
            self.assertEqual(actual['files']['driver.cpp'],sha(src/'driver.cpp'))
            self.assertFalse((src/'prefix.cpp').exists())
        self.assertEqual(code.count(header),1)
        self.assertEqual(code.count('uint32_t run(uint32_t budget) {'),1)
        self.assertEqual(code.count('result=pair_binary<'),43)
        self.assertNotIn('run_prefix',code)
        self.assertNotIn('dot_region(',code)
        self.assertIn('return trial_region(&cpu,target,budget,previous) || dispatch(&cpu,target);',code)
        self.assertIn('return run(1);',code)
        self.assertIn(router,code)
        for pc in dots:
            self.assertIn(f'return prefix_zone_{pc:08x}(',code)
        for pc in stores:
            self.assertIn(f'return pair_zone_{pc:08x}(',code)

    def test_refuse_overwrite_and_shape_drift(self):
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            with self.assertRaisesRegex(ValueError,'fresh output'):
                single.generate(root,root/'dot')
            with self.assertRaisesRegex(ValueError,'fresh output'):
                single.generate(root/'dot/sub',root/'dot')
            self.assertFalse(list(root.iterdir()))
        with self.assertRaisesRegex(ValueError,'unexpected dot driver'):
            single.merge('bad','bad','router','header','prefix')
