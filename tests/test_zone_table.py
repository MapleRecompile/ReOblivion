from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.build_client import region_router
from tools.perf.zone_table import ROUTER, table


class ZoneTable(unittest.TestCase):
    pcs=(0x400002,0x400007,0x400404,0x400600)

    def router(self):
        raw=region_router(self.pcs,indexed=True,front=True,wide=True)
        return raw[raw.index(ROUTER):].replace('bool region(','bool stack_region(').replace(
            'return zone_00400400','return stack_zone_00400400').replace(
            'return zone_00400600','return pair_zone_00400600')

    def test_refuse_wrong_slot_or_unexpected_target(self):
        r=self.router()
        for bad in [r.replace('400400','400600'),r.replace('1,0,2','1,1,2'),r.replace('va,left','va,prev')]:
            with self.assertRaisesRegex(ValueError,'hot router'):
                table(bad,self.pcs,True)

    @unittest.skipUnless(shutil.which('clang++'),'requires clang++')
    def test_order_holes_and_arguments_in_paired_and_single_modes(self):
        code=r"""
#include <cstdint>
#include <cassert>
struct X86 {uint32_t x;};
bool zone_00400000(X86* c,uint32_t va,uint32_t& left,uint32_t& prev){
    if (va!=0x400002 && va!=0x400007) return false;
    c->x=42; prev=va; --left; return true;
}
bool stack_zone_00400400(X86*,uint32_t va,uint32_t&,uint32_t& prev){prev=va;return true;}
bool pair_zone_00400600(X86*,uint32_t,uint32_t&,uint32_t& prev){prev=123;return true;}
"""
        main=r"""
int main(){
    X86 c{};
    uint32_t n=9,p=0;
    fill_routes();
    assert(!table_region(&c,0x3fffff,n,p));
    assert(!table_region(&c,0x400008,n,p));
    assert(!table_region(&c,0x400200,n,p));
    assert(!table_region(&c,0x400800,n,p));
    assert(!table_region(&c,0xffffffff,n,p));
    assert(!p && n==9 && !c.x);
    assert(table_region(&c,0x400007,n,p) && p==0x400007 && n==8 && c.x==42);
    assert(table_region(&c,0x400404,n,p) && p==0x400404 && n==8);
    assert(table_region(&c,0x400600,n,p) && p==123 && n==8);
}
"""
        with TemporaryDirectory() as tmp:
            root=Path(tmp)
            (root/'layout.h').touch()
            (root/'x86.h').write_text('#include <cstdint>\nstruct X86 {uint32_t x;};\n')
            for paired in (False,True):
                lookup,prefix=table(self.router(),self.pcs,paired)
                (root/'driver.cpp').write_text(code+lookup+main)
                (root/'prefix.cpp').write_text(prefix)
                subprocess.run(['clang++','-std=c++17','driver.cpp','prefix.cpp','-o','probe'],cwd=tmp,check=True)
                subprocess.run([root/'probe'],check=True)
