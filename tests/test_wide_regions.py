"""Bounds and full-address checks for more than 255 hot zones."""
from pathlib import Path
import json
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.build_client import region_router


class WideZones(unittest.TestCase):
    def test_reject_invalid_modes_and_ranges(self):
        pcs=tuple(0x401000+i*512 for i in range(256))
        with self.assertRaisesRegex(ValueError,'too large'):
            region_router(pcs,indexed=True,front=True)
        for indexed,front in [(False,False),(False,True),(True,False)]:
            with self.assertRaisesRegex(ValueError,'requires driver'):
                region_router(pcs,indexed=indexed,front=front,wide=True)
        with self.assertRaisesRegex(ValueError,'too large'):
            region_router((0,65536*512),indexed=True,front=True,wide=True)

    @unittest.skipUnless(shutil.which('c++'),'host C++ compiler not found')
    def test_wide_ids_and_cold_misses(self):
        pcs=tuple(0x401000+i*1024 for i in range(723))
        code=['#include <stdint.h>','struct X86 {};',region_router(pcs,indexed=True,front=True,wide=True)]
        for pc in pcs:
            code.append(f'bool zone_{pc:08x}(X86*,uint32_t va,uint32_t& left,uint32_t& prev) {{'
                        f'if(va!={pc}u) return false; --left; prev=va; return true;}}')
        code.append('''int main() {
            uint32_t start=0x401000u,left=723,prev=0;
            for(unsigned i=0;i<723;i++){
                const uint32_t va=start+1024*i;
                if(!region(nullptr,va,left,prev)||prev!=va||left!=722-i)return 1;
                if(region(nullptr,va+1,left,prev)||region(nullptr,va+512,left,prev))return 2;
            }
            if(left || region(nullptr,start-1,left,prev)||region(nullptr,0xffffffffu,left,prev))return 3;
            return 0;
        }''')
        with TemporaryDirectory() as tmp:
            path=Path(tmp)/'test.cpp'
            path.write_text('\n'.join(code))
            exe=path.with_suffix('')
            subprocess.run(['c++','-std=c++20','-O1',path,'-o',exe],check=True)
            subprocess.run([exe],check=True)

    def test_selection_and_paired_windows(self):
        from tools.export.regions import EXPANDED_PCS, WALK_PCS
        reports=Path(__file__).resolve().parents[1]/'reports/tes4-1.0.228-cb6aa2fb'
        old=json.loads((reports/'walk-steady.json').read_bytes())
        new=json.loads((reports/'walk-wide.json').read_bytes())
        timings=json.loads((reports/'walk-wide-times.json').read_bytes())
        self.assertEqual(old['sourceMap'],new['sourceMap'])
        self.assertEqual(new['wasm'],timings['A'])
        existing=set(EXPANDED_PCS+WALK_PCS)
        existing.update(int(pc,16) for pc in old['selection']['added'])
        added=[int(pc,16) for pc in new['selection']['added']]
        self.assertTrue(existing.isdisjoint(added))
        self.assertEqual(added,sorted(set(added)))
        self.assertEqual(len(added),new['selection']['extraBlocks'])
        self.assertEqual(len({pc>>9 for pc in existing.union(added)}),723)
        self.assertLessEqual(new['selection']['extraHeldOut'],new['coverage']['missing'][1])
        self.assertEqual([r['order'] for r in timings['runs']],['ABBA','BAAB','BAAB','ABBA'])
        for r in timings['runs']:
            self.assertEqual(len(r['frames']),44)
            self.assertTrue(all(t>0 and n>0 and draws>0 for t,n,draws in r['frames']))
