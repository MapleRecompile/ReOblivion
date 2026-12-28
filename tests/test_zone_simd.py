import unittest

from tools.perf.zone_arena import START
from tools.perf.zone_dot import HEADER, ZONE
from tools.perf.zone_simd import counts, transform


class Simd(unittest.TestCase):
    def test_count_only_instructions_inside_selected_functions(self):
        code=b"""  1: i64x2.add
  f: i8x16.shuffle
 10: v128.store 12
 12: i32.store 0
 14: i32x4.add
 16: f32x4.mul
 20: f64x2.splat
 22: v128.load32_splat
 40: v128.const
"""
        self.assertEqual(counts(code,[(16,20),(22,25),(32,40),(41,45)]),dict(
            zones=4,vectorized=3,instructions=4,
            ops={'v128.store':1,'f32x4.mul':1,'f64x2.splat':1,'v128.load32_splat':1}))

    def test_original_dispatch_retains_thunks_and_registers(self):
        pcs=(0x401010,0x401210,0x7ff050,0x974c08)
        head='#include "x86.h"\n'
        funcs=[HEADER+f'{pc:08x}() {{ ordinary(); }}\n' for pc in pcs]
        zones=[ZONE+f'{pc&~511:08x}() {{ hot_{pc:08x}(); }}\n' for pc in pcs]
        regions=head+''.join(funcs+zones)
        active=head+funcs[1].replace('ordinary','stack')+zones[1].replace('zone_','stack_zone_')
        router=START+'...) {\n'+''.join(f'return zone_{pc&~511:08x}();\n' for pc in pcs)+'}\n'
        router=router.replace('zone_00401200','stack_zone_00401200')
        kernel='uint32_t run(uint32_t budget) {\n    return stack_region(&cpu,target,budget,previous);\n}\n'
        driver=head+router+'extern "C" {\n'+kernel+'}\n'+active
        both,trial=transform(driver,regions,pcs)
        self.assertIn(kernel,both)
        self.assertIn('return simd_region(&cpu,target,budget,previous);',both)
        self.assertIn('return simd_zone_00401200(',both)
        self.assertEqual(both.count('return zone_007ff000('),2)
        self.assertEqual(both.count('return zone_00974c00('),2)
        self.assertIn('void hot_00401210() { stack(); }',trial)
        self.assertIn('#ifndef __wasm_simd128__',trial)
        self.assertNotIn('__wasm_simd128__',both)
        single,none=transform(driver,regions,pcs,False)
        self.assertIsNone(none)
        self.assertNotIn('run_prefix',single)
        self.assertNotIn('stack_region(',single)
        self.assertEqual(single.count('uint32_t run('),1)
        self.assertIn(kernel.replace('stack_region','simd_region'),single)
        self.assertIn('return zone_007ff000(',single)
        self.assertTrue(single.endswith('}\n'+trial))
        with self.assertRaises(ValueError):
            transform(driver.replace('return zone_00974c00','return stack_zone_00974c00'),regions,pcs)
