from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.trace_pair import group,stitch,ZONE,HEADER


A,B,C=0x401000,0x401200,0x401400
OWN={A:A,B:A,C:C}


def case(pc):
    return f'''    case {pc:#x}u:
    L_{pc:08x}:
        hot_{pc:08x}(c);
        prev={pc:#x}u;
        return true;
'''


def zone(pc):
    return ZONE+f'''{pc:08x}(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {{
    switch (va) {{
'''+case(pc)+'''    default: return false;
    }
}
'''


class TracePair(unittest.TestCase):
    def test_invalid_and_repeated_destinations(self):
        for dst in [[C],[A+1],[B,B]]:
            with self.assertRaises(ValueError):
                stitch(A,case(A),dst,OWN)
        self.assertEqual(stitch(A,case(A),[],OWN),case(A))

    def test_original_local_edge_is_not_double_charged(self):
        existing=case(A).replace('        return true;', '''        if (!left || reob_fault) return true;
        if (c->eip == 0x401010u) { --left; goto L_00401010; }
        return true;''')
        code=stitch(A,existing,[A+16,B],{**OWN,A+16:A})
        self.assertEqual(code.count('--left;'),2)
        self.assertNotIn('prev=0x401010u',code)
        self.assertIn('--left; static_cast<volatile uint32_t&>(prev)=0x401200u; goto L_00401200;',code)
        self.assertEqual(code.count('if (!left || reob_fault)'),1)

    @unittest.skipUnless(shutil.which('clang++'),'requires clang++')
    def test_cycle_fault_trap_and_misses(self):
        head='''#include <cstdint>
#include <cassert>
constexpr unsigned image_base=0x400000,image_size=0x600000,stub_base=0xb00000,return_sentinel=0;
struct X86 { unsigned eip,steps,miss,fault,trap; };
unsigned reob_fault;
'''
        bodies=''
        for p,q in [(A,B),(B,A),(C,A)]:
            bodies+=HEADER+f'''{p:08x}(X86 *c) {{
    ++c->steps;
    if (c->steps==c->trap) throw 1;
    if (c->steps==c->fault) reob_fault=1;
    c->eip=c->steps==c->miss?0x401333u:{q:#x}u;
}}
'''
        router=''.join(f'return zone_{p:08x}(c,va,left,prev);\n' for p in OWN)
        lookup,extra,_=group(head+bodies+''.join(map(zone,OWN)),router,OWN,{A:[B],B:[A]})
        self.assertEqual(lookup.count('return trace_zone_00401000('),2)
        self.assertIn('return zone_00401400(',lookup)
        self.assertNotIn('hot_00401400',extra)
        code=extra+'''
int main() {
  for(unsigned n=1;n<=60;++n) for(unsigned k=1;k<=61;++k) for(int mode=0;mode<3;++mode) {
    unsigned prev=0x401000,left=n-1;
    reob_fault=0;
    X86 c{prev,0,mode==0?k:0,mode==1?k:0,mode==2?k:0};
    bool trap=false;
    try {assert(trace_zone_00401000(&c,c.eip,left,prev));} catch(int){trap=true;}
    unsigned steps=k<n?k:n;
    assert(c.steps==steps && left==n-steps && prev==(steps%2?0x401000:0x401200));
    assert(trap==(mode==2 && k<=n));
    assert(bool(reob_fault)==(mode==1 && k<=n));
    assert((c.eip==0x401333)==(mode==0 && k<=n));
  }
  X86 hole{};
  unsigned prev=0,left=1;
  assert(!trace_zone_00401000(&hole,0x401001,left,prev) && !prev && left==1);
}
'''
        with TemporaryDirectory() as tmp:
            path=Path(tmp)/'sample'
            subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-','-o',path],
                           input=code,text=True,check=True)
            subprocess.run([path],check=True)
