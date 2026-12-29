import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.perf import entry_hash as h


def fixture():
    head = '''using uint32_t = unsigned;
struct X86 { unsigned eip; };
unsigned misses;
bool zone_00401000(X86*,unsigned,unsigned&,unsigned&);
'''
    driver = head + h.ROUTER + 'calls_region(' + h.ARGS + ''') {
    ++misses;
    if ((va>>9)==(0x401000u>>9)) return zone_00401000(c,va,left,prev);
    return false;
}
extern "C" {}
'''
    regions = h.HEADER + '''00401000(X86* c) {
    c->eip=0x401004;
}
''' + h.DEF + 'zone_00401000(' + h.ARGS + ''') {
    switch (va) {
    case 0x401000u:
    L_00401000:
        hot_00401000(c);
        prev=0x401000;
        if (!left) return true;
        --left;
        goto L_00401004;
    case 0x401004u:
    L_00401004:
        prev=0x401004;
        c->eip=0x401008;
        return true;
    default: return false;
    }
}
'''
    return driver, regions


class EntryHash(unittest.TestCase):
    def test_training_and_exact_holdout(self):
        a = 0x401000
        b = next(p for p in range(a+512, a+8192) if h.slot(p) == h.slot(a))
        edges = {'return': [(1,a,12,1), (2,b,11,5), (1,a+4,0,50), (1,0,99,7),
                            (a,a,100,8), (2,a+8,99,9), (3,0x723e01,100,6)]}
        skip = {(2,a+8)}
        slots = h.choose(edges, skip, 2)
        self.assertEqual(slots, {h.slot(a):a})
        counts = h.coverage(edges, skip, slots)['return']
        self.assertEqual(counts, dict(exact=1, collision=5, empty=56, local=8,
                                      paired=9, unknown=7, total=86))
        self.assertEqual(h.slot(0xffffffff), 391)

    def test_reject_missing_or_misindexed_label(self):
        driver, regions = fixture()
        for pc in (0x401001, 0x402000):
            with self.assertRaises(ValueError):
                h.transform(driver, regions, {h.slot(pc):pc})
        with self.assertRaises(ValueError):
            h.transform(driver, regions, {h.slot(0x401000)^1:0x401000})

    def test_scoped_checks_stay_within_the_original_route(self):
        driver, regions = fixture()
        slots = {h.slot(p):p for p in (0x401000, 0x401004)}
        code = h.transform(driver, regions, slots, scoped=True)
        self.assertNotIn('va*', code)
        self.assertIn('if ((va>>9)==(0x401000u>>9)) { '
                      'if (va==0x401000u) return fixed_pc_00401000(c,va,left,prev); '
                      'if (va==0x401004u) return fixed_pc_00401004(c,va,left,prev); '
                      'return zone_00401000(c,va,left,prev); }', code)

    def test_active_driver_overrides_ordinary_zone(self):
        driver, regions = fixture()
        code = h.transform(driver.replace('zone_', 'arena_zone_') +
                           regions.replace('zone_', 'arena_zone_').replace('0x401008', '0x401009'),
                           regions, {h.slot(0x401000):0x401000})
        self.assertEqual(code.count('c->eip=0x401009'), 2)
        self.assertNotIn('c->eip=0x401008', code)

    @unittest.skipUnless(shutil.which('clang++'), 'requires clang++')
    def test_native_exact_collision_holes_budget_and_high_addresses(self):
        driver, regions = fixture()
        code = h.transform(driver, regions, {h.slot(0x401000):0x401000})
        # Compile the two translation units separately, as in the private build.
        main = '''
int main() {
    for (unsigned i=0; i<8192; ++i) {
        unsigned pc=i<4096 ? 0x401000+i : 0xffffffff-i;
        for (unsigned budget=0; budget<=2; ++budget) {
            X86 a{pc}, b{pc};
            unsigned left=budget, ref=budget, prev=77, last=77;
            misses=0;
            bool ok=calls_region(&a,pc,left,prev);
            bool expected=zone_00401000(&b,pc,ref,last);
            if (misses!=(pc!=0x401000) || ok!=expected || left!=ref ||
                prev!=last || a.eip!=b.eip) return 1;
        }
    }
}
'''
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root/'driver.cpp').write_text(code + main)
            (root/'regions.cpp').write_text(driver.split(h.ROUTER)[0].replace(
                'unsigned misses;', '') + regions)
            subprocess.run(['clang++', '-std=c++17', '-O2', 'driver.cpp', 'regions.cpp',
                            '-o', 'probe'], cwd=root, check=True)
            subprocess.run([root/'probe'], check=True)
            # The scoped check happens after the fixture's misses counter.
            scoped = h.transform(driver, regions, {h.slot(0x401000):0x401000}, scoped=True)
            (root/'driver.cpp').write_text(scoped + main.replace('misses!=(pc!=0x401000)', 'misses!=1'))
            subprocess.run(['clang++', '-std=c++17', '-O2', 'driver.cpp', 'regions.cpp',
                            '-o', 'scoped'], cwd=root, check=True)
            subprocess.run([root/'scoped'], check=True)


if __name__ == '__main__':
    unittest.main()
