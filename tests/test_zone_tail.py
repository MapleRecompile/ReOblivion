from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.build_client import region_router
from tools.perf.zone_tail import CHECK, DEF, HEADER, TAIL, inject, route, select, verify

A,B=0x401010,0x401210


def zone(pc,name):
    return DEF+name+'''(X86* c, uint32_t va, uint32_t& left, uint32_t& prev) {
    switch (va) {
'''+f'''    case {pc:#x}u:
    L_{pc:08x}:
        hot_{pc:08x}(c);
        prev={pc:#x}u;
        return true;
    default: return false;
    }}
}}
'''


class Tail(unittest.TestCase):
    def test_select_only_hot_static_transfers(self):
        def row(kind,*pcs):
            return dict(exit=kind,targets=[hex(pc-0x400000) for pc in pcs])
        rows={A:row('call',B,A+1),A+1:row('jump',A),A+2:row('jump',B+1),
              A+3:row('indirect-call',B),B:row('fallthrough',A)}
        counts=[(pc,4,0) for pc in rows]
        counts[-1]=(B,3,999)
        self.assertEqual(select(rows,counts,1),[(A,B,4,0)])
        self.assertEqual(select(rows,counts),[(A,B,4,0),(B,A,3,999)])

    def test_route_preserves_original_and_active_destination(self):
        pcs=(A,B)
        plain=region_router(pcs,indexed=True,front=True,wide=True)
        router=plain.replace('bool region(','bool stack_region(').replace(
            'zone_00401000','stack_zone_00401000').replace('zone_00401200','pair_zone_00401200')
        header='// helpers\n'
        helpers=header+'static inline double dot_product() { return 0; }\n'+HEADER+'00401010(X86* c) {\n}\n'
        driver=plain+router+'''extern "C" {
uint32_t dynamic_base() { return 0xce0000u; }
uint32_t run(uint32_t budget) {
    return stack_region(&cpu,target,budget,previous);
}
}
'''+helpers+zone(A,'stack_zone_00401000')+zone(B,'pair_zone_00401200')
        code,extra=route(driver,header+HEADER,pcs,{A:B},True)
        self.assertIn(router[router.index('static '):],code)
        self.assertIn('run_prefix(',code)
        self.assertIn('[[clang::musttail]] return pair_zone_00401200(',extra)
        self.assertIn('double dot_product(',extra)
        self.assertIn(HEADER+'00401010(',extra)
        single,none=route(driver,header+HEADER,pcs,{A:B},False)
        self.assertIsNone(none)
        self.assertNotIn('run_prefix(',single)
        self.assertIn('return tail_region(',single)
        self.assertIn('[[clang::musttail]] return pair_zone_00401200(',single)
        with self.assertRaisesRegex(ValueError,'target case'):
            route(driver.replace('case 0x401210','case 0x401211'),header+HEADER,pcs,{A:B},True)
        with self.assertRaises(ValueError):
            inject(zone(A,'stack_zone_00401000'),A,A+1,'same')

    @unittest.skipUnless(shutil.which('em++') and shutil.which('node'),'requires emsdk and Node')
    def test_small_link_and_bounded_cycle(self):
        # Two actual Wasm tail calls with a caller-owned budget and prev.
        source=CHECK.split('static_assert')[0]+'''using uint32_t=unsigned;
struct X86 { unsigned eip,miss; };
unsigned reob_fault;
bool tail_zone_00401000(X86*,unsigned,unsigned&,unsigned&);
bool tail_zone_00401200(X86*,unsigned,unsigned&,unsigned&);
void hot_00401010(X86*c) { c->eip=c->miss?0x401211:0x401210; }
void hot_00401210(X86*c) { c->eip=0x401010; }
'''
        for pc,t in ((A,B),(B,A)):
            text=zone(pc,f'tail_zone_{pc&~511:08x}').replace(DEF,TAIL)
            source+=inject(text,pc,t,f'tail_zone_{t&~511:08x}')
        source+='''
extern "C" unsigned test(unsigned budget,unsigned fault,unsigned miss) {
    X86 c{0x401010,miss};
    reob_fault=fault;
    unsigned prev=0;
    if(!tail_zone_00401000(&c,c.eip,budget,prev)) return 0;
    return prev+budget;
}
'''
        with TemporaryDirectory() as tmp:
            path=Path(tmp)
            (path/'trial.cpp').write_text(source)
            subprocess.run(['em++','-std=c++20','-O2','-mbulk-memory','-fno-exceptions',
                            '-mtail-call','-c','trial.cpp','-o','trial.o'],cwd=tmp,check=True)
            ld=subprocess.check_output(['em++','-print-prog-name=wasm-ld'],text=True).strip()
            subprocess.run([ld,'--no-entry','--export=test','trial.o','-o','trial.wasm'],cwd=tmp,check=True)
            self.assertEqual(verify(path/'trial.wasm'),dict(tailZones=2,returnCalls=2))
            subprocess.run(['node','-e','''
const assert=require('node:assert/strict');
const {test}=new WebAssembly.Instance(new WebAssembly.Module(require('node:fs').readFileSync('trial.wasm'))).exports;
assert.equal(test(0,0,0),0x401010);
assert.equal(test(7,1,0),0x401017);
assert.equal(test(7,0,1),0x401017);
assert.equal(test(1000001,0,0),0x401210);
'''],cwd=tmp,check=True)
