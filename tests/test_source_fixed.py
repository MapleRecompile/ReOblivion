from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_zone_tail import A, B, zone
from tools.perf import source_fixed as sf


def fixture():
    driver = '''using uint32_t=unsigned;
constexpr unsigned image_base=0x400000, image_size=0x600000, stub_base=0xa00000, return_sentinel=0;
struct X86 { unsigned eip,dest; } cpu;
unsigned g_watch_len,g_dirty_count,recomp_frame_watch,reob_fault,previous,routes,fail;
bool stack_zone_00401000(X86*,unsigned,unsigned&,unsigned&);
bool zone_00401200(X86*,unsigned,unsigned&,unsigned&);
''' + sf.ROUTER + 'calls_region(' + sf.ARGS + ''') {
    ++routes;
    switch (va>>9) {
    case 8200: return stack_zone_00401000(c,va,left,prev);
    case 8201: return zone_00401200(c,va,left,prev);
    default: return false;
    }
}
extern "C" {
uint32_t dynamic_base() { return 0xce0000u; }
uint32_t run(uint32_t budget) {
    while (budget--) {
        unsigned target=cpu.eip;
        if (!target) return 2;
        previous=target;
        if (!''' + sf.CALL + ''') return 3;
        if (reob_fault) return 4;
    }
    return 1;
}
unsigned test(unsigned budget,unsigned dest,unsigned flags) {
    cpu={0x401010,dest};
    routes=previous=reob_fault=0;
    g_watch_len=flags&1;
    g_dirty_count=flags&2;
    recomp_frame_watch=flags&4;
    fail=flags;
    return run(budget);
}
unsigned last() { return previous; }
unsigned pc() { return cpu.eip; }
unsigned entries() { return routes; }
}
''' + sf.HEADER + '''00401010(X86* c) {
    c->eip=c->dest;
    if (fail&8) reob_fault=1;
}
''' + zone(A, 'stack_zone_00401000')
    regions = sf.HEADER + '''00401210(X86* c) {
    if (fail&16) __builtin_trap();
    c->eip=0x401010;
}
''' + zone(B, 'zone_00401200')
    return sf.transform(driver, regions, {A:{B:10}, B:{A:10}}) + zone(B, 'zone_00401200')


class SourceFixed(unittest.TestCase):
    def test_training_only(self):
        edges = {'indirect-call':[(A, B, 200, 2), (A, B+1, 300, 3)],
                 'indirect-jump':[(A+1, B, 127, 10000), (A+1, 0, 200, 500)],
                 'return':[(A+2, B, 128, 1), (A+2, B+1, 128, 9),
                           (A+2, B+2, 128, 14), (A+2, B+3, 900, 1)]}
        slots = {1:B, 2:B+1, 3:B+2}
        self.assertEqual(sf.choose(slots, edges, {(A,B)}), {A+2:{B:1,B+1:9}})
        with self.assertRaises(ValueError):
            sf.choose(slots, dict(edges, call=[]), set())

    def test_local_jump_precedes_probe_and_nested_call_rejected(self):
        case = sf.CASE.search(zone(A, 'stack_zone_00401000')).group()
        local = '        if (c->eip == 0x401010u) { --left; goto L_00401010; }\n'
        changed = sf.inject(case.removesuffix(sf.END) + sf.GUARD + local + sf.END, A, [B])
        self.assertLess(changed.index(local), changed.index('return fixed_pc_'))
        self.assertEqual(changed.count(sf.GUARD), 1)
        with self.assertRaises(ValueError):
            sf.inject(case, A, [A+1])
        with self.assertRaises(ValueError):
            sf.inject(case.removesuffix(sf.END)+'        leaf_zone_00401200(c,va,left,prev);\n'+sf.END,
                      A, [B])

    def test_original_targets_never_chain(self):
        code = fixture()
        original, sources = code.split(sf.DEF+'source_zone_', 1)
        self.assertNotIn('return fixed_pc_', original)
        self.assertEqual(original.count(sf.DEF+'fixed_pc_'), 2)
        self.assertEqual(sources.count('return fixed_pc_'), 2)
        self.assertEqual(code.count('route_enabled!=0'), 1)

    @unittest.skipUnless(shutil.which('em++') and shutil.which('node'), 'requires emsdk and Node')
    def test_wasm_control_budget_fault_trap_and_fallback(self):
        with TemporaryDirectory() as tmp:
            path = Path(tmp)
            (path/'test.cpp').write_text(fixture())
            subprocess.run(['em++', '-std=c++20', '-O2', '-fno-exceptions', '-c', 'test.cpp',
                            '-o', 'test.o'], cwd=path, check=True)
            ld = subprocess.check_output(['em++', '-print-prog-name=wasm-ld'], text=True).strip()
            exports = ['test', 'last', 'pc', 'entries', 'route_count', 'route_select']
            subprocess.run([ld, '--no-entry', *('--export='+k for k in exports), 'test.o',
                            '-o', 'test.wasm'], cwd=path, check=True)
            subprocess.run(['node', '-e', '''
const assert=require('node:assert/strict');
const w=new WebAssembly.Instance(new WebAssembly.Module(require('node:fs').readFileSync('test.wasm'))).exports;
const a=0x401010,b=0x401210;
function run(budget,dest=b,mode=0){
    return [w.test(budget,dest,mode),w.last(),w.pc(),w.entries()];
}
assert.deepEqual(run(2),[1,b,a,2]);
assert.equal(w.route_count(),0);
w.route_select(1);
assert.deepEqual(run(0),[1,0,a,0]);
assert.deepEqual(run(1),[1,a,b,1]);
assert.deepEqual(run(2),[1,b,a,1]);
assert.deepEqual(run(1000001),[1,a,b,500001]);
assert.deepEqual(run(2,b+1),[3,b+1,b+1,2]);
assert.deepEqual(run(2,0),[2,a,0,1]);
for (const watch of [1,2,4]) assert.deepEqual(run(2,b,watch),[1,b,a,2]);
assert.deepEqual(run(2,b,8),[4,a,b,1]);
assert.throws(()=>run(2,b,16),WebAssembly.RuntimeError);
assert.equal(w.last(),b);
assert.equal(w.entries(),1);
assert.equal(w.route_count(),11);
w.route_select(0);
assert.deepEqual(run(2),[1,b,a,2]);
assert.equal(w.route_count(),11);
'''], cwd=path, check=True)


if __name__ == '__main__':
    unittest.main()
