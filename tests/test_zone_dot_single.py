from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools.build_client import region_router
from tools.perf import zone_dot_single as single


PCS=(0x401001,0x716f30,0x749d40)
SELECTED={0x716e00,0x749c00}
ROUTER=region_router(PCS,indexed=True,front=True,wide=True)
DRIVER=ROUTER+'''extern "C" {
uint32_t run(uint32_t budget);
uint32_t run_watched(uint32_t budget) { return run(1); }
uint32_t run(uint32_t budget) {
    return region(&cpu,target,budget,previous) || dispatch(&cpu,target);
}
}
'''
ZONES=''.join(f'bool prefix_zone_{base:08x}(X86*,uint32_t,uint32_t&,uint32_t&) {{return true;}}\n'
              for base in sorted(SELECTED))


def manifest(**files):
    return dict(objects=[dict(source=k,sha256=v) for k,v in files.items()])


class DotSingle(unittest.TestCase):
    def test_only_run_routes_to_trial(self):
        code=single.single_driver(DRIVER,PCS,ZONES,SELECTED)
        self.assertIn(ROUTER,code)
        self.assertNotIn('run_prefix',code)
        self.assertEqual(code.count('uint32_t run(uint32_t budget) {'),1)
        self.assertIn('return run(1);',code)
        self.assertIn('return dot_region(&cpu,target,budget,previous) || dispatch(&cpu,target);',code)
        trial=code[code.index('bool dot_region('):code.index('extern "C" {')]
        self.assertIn('return zone_00401000(',trial)
        for base in SELECTED:
            self.assertIn(f'return prefix_zone_{base:08x}(',trial)
        self.assertTrue(code.endswith('}\n}\n\n'+ZONES))

    def test_fail_closed(self):
        for driver in (DRIVER+DRIVER,DRIVER.replace('region(&cpu','region(&other'),
                       DRIVER.replace('run_watched','run_prefix')):
            with self.assertRaises(ValueError):
                single.single_driver(driver,PCS,ZONES,SELECTED)
        with self.assertRaises(ValueError):
            single.single_driver(DRIVER,PCS,'',SELECTED)

    def test_only_driver_object_changes(self):
        old=manifest(**{'driver.cpp':'old','regions.cpp':'shared'})
        trial=manifest(**{'driver.cpp':'new','regions.cpp':'shared'})
        single.verify_visits(old,trial)
        for bad in (old,manifest(**{'driver.cpp':'new','regions.cpp':'changed'}),
                    manifest(**{'driver.cpp':'new','regions.cpp':'shared','prefix.cpp':'extra'})):
            with self.assertRaises(ValueError):
                single.verify_visits(old,bad)

    def test_existing_output_and_protected_roots(self):
        with TemporaryDirectory() as tmp,patch.object(single,'ROOT',Path(tmp)):
            for path in ('','generated/sub','build/post/sub','build/obj-cache/sub','visits/sub'):
                with self.assertRaisesRegex(ValueError,'fresh output'):
                    single.generate(Path(tmp)/path,Path(tmp)/'visits')
            self.assertFalse(list(Path(tmp).iterdir()))


    def test_private_build_cleanup_without_compiling(self):
        with TemporaryDirectory() as tmp,patch.object(single,'ROOT',Path(tmp)):
            root=Path(tmp)
            out=root/'candidate'
            old=manifest(**{'driver.cpp':'old','regions.cpp':'shared'})
            def simulate(source,target,jobs,cache):
                self.assertEqual(jobs,1)
                target.mkdir()
                (target/'fixture').write_text('ok')
                return dict(manifest(**{'driver.cpp':'trial','regions.cpp':'shared'}),wasm={'sha256':'hash'})
            with patch.object(single,'measured',return_value=old),patch.object(single,'prepare') as prepare, \
                    patch.object(single,'specialize_visits'),patch.object(single,'compare_objects'), \
                    patch.object(single,'build',side_effect=simulate):
                self.assertEqual(single.generate(out,root/'visits'),'hash')
                self.assertEqual(prepare.call_args.args[2],'visits')
                self.assertEqual(list(root.iterdir()),[out])
                self.assertEqual((out/'fixture').read_text(),'ok')
                with patch.object(single,'verify_visits',side_effect=ValueError('mismatch')):
                    with self.assertRaisesRegex(ValueError,'mismatch'):
                        single.generate(root/'other',root/'visits')
                self.assertEqual(list(root.iterdir()),[out])
