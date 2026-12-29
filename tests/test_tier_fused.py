from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.build_client import page_dispatch
from tools.perf.tier_fused import activate,generate


class FusedPage(unittest.TestCase):
    keys=[0x401000,0x402013,0x4020ff,0x404fff]
    dispatch=page_dispatch(keys,0x4050c1)
    pcs=(0x402012,0x402100,0x402902,0x404ffe)
    rows={pc:dict(guestVA=hex(pc),entry=f'fn_{pc:08x}',targets=[]) for pc in pcs}
    rows[0x402012]['targets']=['0x2902','0x4ffe']

    def test_reject_changed_layout_and_unknown_entries(self):
        for code in (self.dispatch+' ',self.dispatch.replace('unit_00402013','unknown')):
            with self.assertRaises(ValueError):
                generate(code,self.pcs,self.rows)
        for pcs in ((),self.pcs[::-1],(*self.pcs,0x406000)):
            with self.assertRaises(ValueError):
                generate(self.dispatch,pcs,self.rows)
        with self.assertRaises(ValueError):
            activate('|| dispatch(&cpu, target)')

    @unittest.skipUnless(shutil.which('clang++'),'requires clang++')
    def test_both_sides_of_unaligned_units_budget_and_side_exits(self):
        body=generate(self.dispatch,self.pcs,self.rows)
        units='\n'.join(f'bool unit_{k:08x}(X86* c,uint32_t) {{ ++calls; c->unit={k}; return false; }}'
                        for k in self.keys)
        blocks='\n'.join(f'void fn_{p:08x}(X86* c) {{ ++calls; c->unit={p}; c->eip=next; }}'
                         for p in self.pcs)
        check=r"""
int main(){
    X86 c{};
    for(uint32_t va=0x400fff;va<=0x4050c2;va++) {
        uint32_t prev=va,left=10;
        calls=0; c.unit=0;
        bool ok=tier_execute(&c,va,left,prev);
        bool in=va>=0x401000 && va<=0x4050c1;
        bool hot=va==0x402012 || va==0x402100 || va==0x402902 || va==0x404ffe;
        unsigned cold=va>=0x404fff?0x404fff:va>=0x4020ff?0x4020ff:va>=0x402013?0x402013:0x401000;
        assert(calls==unsigned(in) && ok==hot && prev==va && left==10);
        assert(c.unit==(hot?va:in?cold:0));
    }
    assert(tier_count(0)==4 && tier_count(1)==4 && tier_count(2)==0x4050c3-0x400fff-4);
    for (int mode=0;mode<4;mode++) {
        unsigned prev=0x402012,left=mode==1?0:1;
        reob_fault=mode==2; next=mode==3?0x404ffe:0x402902;
        calls=0;
        assert(tier_execute(&c,prev,left,prev));
        assert(calls==(mode?1:2) && left==unsigned(mode>=2));
        assert(prev==(mode?0x402012:0x402902));
    }
}
"""
        with TemporaryDirectory() as name:
            root=Path(name)
            (root/'layout.h').write_text('#include <stdint.h>\n#include <assert.h>\n')
            (root/'x86.h').write_text('struct X86 {unsigned unit,eip;};\nunsigned calls,next,reob_fault;\n')
            subprocess.run(['clang++','-std=c++17','-x','c++','-','-o','check'],text=True,
                           input=body+units+'\n'+blocks+check,cwd=root,check=True)
            subprocess.run([root/'check'],check=True)
