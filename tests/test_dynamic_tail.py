from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_zone_tail import A, B, zone
from tools.perf.dynamic_tail import ARGS, CALL, CASE, DEF, HEADER, ROUTER, choose, inject, transform
from tools.perf.zone_tail import verify


def fixture(control):
    driver = '''using uint32_t=unsigned;
constexpr unsigned image_base=0x400000, image_size=0x600000, stub_base=0xa00000, return_sentinel=0;
struct X86 { unsigned eip,miss; } cpu;
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault,previous;
bool stack_zone_00401000(X86*,unsigned,unsigned&,unsigned&);
bool zone_00401200(X86*,unsigned,unsigned&,unsigned&);
''' + ROUTER + 'calls_region(' + ARGS + ''') {
    switch (va>>9) {
    case 8200: return stack_zone_00401000(c,va,left,prev);
    case 8201: return zone_00401200(c,va,left,prev);
    default: return false;
    }
}
extern "C" {
uint32_t dynamic_base() { return 0xce0000u; }
uint32_t run(uint32_t budget) {
    unsigned target=cpu.eip;
    previous=target;
    if (!''' + CALL + ''') return 0;
    return previous + budget;
}
unsigned test(unsigned left,unsigned miss,unsigned fault,unsigned watch) {
    cpu={0x401010,miss};
    g_watch_len=watch;
    reob_fault=fault;
    return run(left);
}
}
''' + HEADER + '''00401010(X86* c) {
    c->eip=c->miss ? 0x401211 : 0x401210;
}
''' + zone(A, 'stack_zone_00401000')
    regions = HEADER + '''00401210(X86* c) {
    c->eip=0x401010;
}
''' + zone(B, 'zone_00401200')
    code, stats = transform(driver, regions, {A:dict(exit='indirect-call'), B:dict(exit='return')},
                            {A:{B:11}, B:{A:17}}, control)
    return code + zone(B, 'zone_00401200'), stats


class DynamicTail(unittest.TestCase):
    def test_training_ignores_validation_and_non_hot_targets(self):
        rows = {A:dict(exit='return'), A+1:dict(exit='jump', targets=[hex(B-0x400000)]),
                **{b:dict(exit='return') for b in range(B,B+4)}}
        sampled = {'return':[(A,0,300,8), (A,A+1,90,1), (A,B+1,20,3), (A,B,20,2),
                             (A,B+2,17,9000), (A,B+3,15,30000)]}
        self.assertEqual(choose(rows, sampled, [(A+1,16,1)]), {A:{B:2,B+1:3}, A+1:{B:1}})

    def test_exact_targets_and_original_exit(self):
        case = CASE.search(zone(A, 'stack_zone_00401000')).group()
        changed = inject(case, A, [B,B+1], {B & ~511:'target_zone'}, True)
        self.assertLess(changed.index('!left || reob_fault'),changed.index('c->eip=='))
        self.assertEqual(changed.count('[[clang::musttail]]'),2)
        self.assertEqual(changed.count('static_cast<volatile uint32_t&>(prev)'),2)
        self.assertTrue(changed.endswith('++dynamic_tail_misses;\n        return true;\n'))
        with self.assertRaisesRegex(ValueError, 'invalid hot target'):
            inject(case, A, [A+1], {}, False)

    def test_fixed_has_no_probe(self):
        code, stats = fixture(False)
        self.assertEqual(stats['zones'],2)
        self.assertEqual(stats['heldSamples'],{'indirect-call':11,'return':17})
        self.assertNotIn('dynamic_tail_',code)
        self.assertIn('return tail_zone_00401200(c,0x401210u,left,prev)',code)
        self.assertIn(DEF+'stack_zone_00401000',code)

    @unittest.skipUnless(shutil.which('em++') and shutil.which('node'), 'requires emsdk and Node')
    def test_control_and_long_cycle(self):
        code, _ = fixture(True)
        with TemporaryDirectory() as folder:
            path = Path(folder)
            (path/'test.cpp').write_text(code)
            subprocess.run(['em++','-std=c++20','-O2','-mtail-call','-fno-exceptions',
                            '-c','test.cpp','-o','test.o'], cwd=path, check=True)
            ld = subprocess.check_output(['em++','-print-prog-name=wasm-ld'], text=True).strip()
            subprocess.run([ld,'--no-entry','--export=test','--export=dynamic_tail_select',
                            '--export=dynamic_tail_count','test.o','-o','test.wasm'], cwd=path, check=True)
            self.assertEqual(verify(path/'test.wasm'),dict(tailZones=2,returnCalls=2))
            subprocess.run(['node','-e','''
const assert=require("node:assert/strict")
const {test,dynamic_tail_select:select,dynamic_tail_count:count}=
    new WebAssembly.Instance(new WebAssembly.Module(require("node:fs").readFileSync("test.wasm"))).exports
assert.equal(test(0,0,0,0),0x401010)
assert.equal(test(7,0,1,0),0x401017)
assert.equal(test(7,0,0,1),0x401017)
select(0)
assert.equal(test(7,0,0,0),0x401017)
assert.deepEqual([count(0),count(1)],[0,0])
select(1)
assert.equal(test(7,1,0,0),0x401017)
assert.equal(test(1000001,0,0,0),0x401210)
assert.deepEqual([count(0),count(1),count(2)],[1000001,1,0])
'''], cwd=path, check=True)
