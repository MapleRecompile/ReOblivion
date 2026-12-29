import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import bitmap_wrappers as bitmap,cold_spike,locked_pair,approach,lock_soak


class BitmapWrappers(unittest.TestCase):
    def test_both_labels_are_required_and_fallback_is_retained(self):
        body=''
        for pc,key in bitmap.WRAPPERS:
            name=f'stack_zone_{pc&~511:08x}'
            body+=f'return {name}(c,va,left,prev);\n__attribute__((noinline)) bool {name}(X86* c,'
            body+=' uint32_t va, uint32_t& left, uint32_t& prev) {\n'
            for i in (0,7,15):
                body+=f'    L_{pc+i:08x}:\n        hot_{pc+i:08x}(c);\n'
            body+='}\n'
        fast=bitmap.transform(body,False)
        counted=bitmap.transform(body,True)
        self.assertNotIn('bitmap_select',fast)
        self.assertEqual(counted.count('++bitmap_hits'),2)
        for pc,key in bitmap.WRAPPERS:
            for code in (fast,counted):
                self.assertLess(code.index(f'absent_bitmap<{pc:#x}u,{key:#x}u>'),code.index(f'hot_{pc:08x}(c)'))
            for i in (0,7,15):
                with self.assertRaises(ValueError):
                    bitmap.transform(body.replace(f'L_{pc+i:08x}:',''),True)
        with self.assertRaises(ValueError):
            bitmap.transform(fast,True)
