import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.build_client import region_router
from tools.perf.zone_hop import HEADER, ZONE, paired, select, specialize


def row(kind,*targets):
    return dict(exit=kind,targets=[hex(t-0x400000) for t in targets])


A,B,C,D=0x401010,0x401210,0x401410,0x41cd10
ROWS={A:row('call',B,C),B:row('jump',A),C:row('jump',A),D:row('jump',A)}
NAMES={A&~511:'zone_00401000',B&~511:'zone_00401200',
       C&~511:'pair_zone_00401400',D&~511:'zone_0041cc00'}
SOURCE='''using uint32_t=unsigned;
constexpr unsigned image_base=0x400000,image_size=0x700000,stub_base=0xc00000,return_sentinel=0x20000;
struct X86 { unsigned eip; };
unsigned reob_fault;
'''+HEADER+'''00401010(X86* c) { }
'''+HEADER+'''00401210(X86* c) { }
'''+''.join(ZONE+f'''{pc&~511:08x}(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {{
    switch (va) {{
    case {pc:#x}u:
        hot_{pc:08x}(c);
        prev={pc:#x}u;
        return true;
    default: return false;
    }}
}}
''' for pc in (A,B))


class ZoneHop(unittest.TestCase):
    def test_static_edges_and_exclusions(self):
        self.assertEqual(select(ROWS,NAMES),{A:[B],B:[A]})
        for kind in ('indirect-call','switch','ret'):
            self.assertNotIn(A,select({**ROWS,A:row(kind,B)},NAMES))
        self.assertEqual(select({**ROWS,A:row('branch',C,D)},NAMES)[A],[C])
        self.assertNotIn(A,select({**ROWS,A:row('branch',A,B+1)},NAMES))

    def test_original_driver_and_bounded_successor(self):
        router=region_router(tuple(ROWS),indexed=True,front=True,wide=True)
        active=router.replace('bool region(','bool trial_region(').replace('zone_00401400','pair_zone_00401400')
        run='''uint32_t run(uint32_t budget) {
    return trial_region(&cpu,target,budget,previous);
}
'''
        code=router+active+'extern "C" {\nuint32_t dynamic_base() { return 0xce0000u; }\n'+run+'}\n'
        result,extra=paired(code,SOURCE,ROWS)
        self.assertTrue(result.startswith(router+active))
        self.assertIn(run,result)
        self.assertEqual(result.count('return hop_zone_'),2)
        self.assertEqual(result.count('return pair_zone_'),2)
        self.assertEqual(result.count('return zone_0041cc00'),3)
        self.assertNotIn('if (hop_zone_',extra)
        with self.assertRaises(ValueError):
            paired(code.replace('0xce0000u','0x401000u'),SOURCE,ROWS)

    @unittest.skipUnless(shutil.which('c++'),'needs a native C++ compiler')
    def test_budget_fault_mismatch_and_refund(self):
        source=specialize(SOURCE,NAMES,{A:[B]})+'''
unsigned calls;
bool zone_00401200(X86* c,unsigned va,unsigned& left,unsigned& prev) {
    ++calls;
    if (va!=0x401210u || prev!=va || c->eip!=va) __builtin_trap();
    if (!left) return false;
    reob_fault=1;
    return true;
}
int main() {
    for (unsigned n=0;n<5;n++) for (unsigned fault=0;fault<2;fault++) for (unsigned miss=0;miss<2;miss++) {
        unsigned left=n,prev=0;
        reob_fault=fault;
        calls=0;
        X86 c{0x401210u+miss};
        bool ok=hop_zone_00401000(&c,0x401010u,left,prev);
        bool attempt=n && !fault && !miss;
        bool success=attempt && n>1;
        if (!ok || calls!=attempt || left!=n-success || reob_fault!=(fault||success)
            || prev!=(success?0x401210u:0x401010u)) return 1;
    }
}
'''
        with TemporaryDirectory() as tmp:
            binary=Path(tmp)/'check'
            subprocess.run(['c++','-std=c++17','-x','c++','-','-o',binary],input=source,text=True,check=True)
            subprocess.run([binary],check=True)
