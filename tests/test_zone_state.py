"""Unit checks for the private Wasm zone-state experiment."""
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.zone_state import specialize


PCS = (0x401000, 0x401010)
BODY = """__attribute__((noinline)) bool zone_00401000(X86* c, uint32_t va, uint32_t& left, uint32_t& prev) {
    switch (va) {
    case 0x401000u:
        c->eip = 0x401010u;
        prev=0x401000u;
        if (!left || reob_fault) return true;
        if (c->eip == 0x401010u) { --left; goto L_00401010; }
        return true;
    case 0x401010u:
    L_00401010:
        c->eip = 0x401030u;
        prev=0x401010u;
        return true;
    default: return false;
    }
}
"""


class ZoneState(unittest.TestCase):
    def test_scope(self):
        for local in (False, True):
            with self.assertRaisesRegex(ValueError, 'signatures'):
                specialize(BODY, PCS + (0x402000,), local)
            with self.assertRaisesRegex(ValueError, 'signatures'):
                specialize(BODY.replace('X86* c', 'X86* other'), PCS, local)
            # Translated bodies with similar exits precede the zone table.
            prefix = 'static bool helper() { return true; }\n'
            body = specialize(prefix + BODY, PCS, local)
            self.assertTrue(body.startswith(prefix))
            self.assertEqual(body.count('outer = left;'), 3 if local else 0)

    def test_reject_unfamiliar_exits(self):
        with self.assertRaisesRegex(ValueError, 'exits'):
            specialize(BODY.replace('return true;', 'return ok;'), PCS, True)

    @unittest.skipUnless(shutil.which('c++'), 'host C++ compiler not found')
    def test_local_budget_commit(self):
        source = '''#include <stdint.h>
#define RECOMP_CTX __restrict
struct X86 { uint32_t eip; };
unsigned reob_fault;
''' + specialize(BODY, PCS, True) + '''
int main() {
    X86 cpu = {0};
    uint32_t left = 5, prev = 42;
    if (zone_00401000(&cpu, 0x401001, left, prev) || left != 5 || prev != 42 || cpu.eip) return 1;
    for (reob_fault = 0; reob_fault < 2; ++reob_fault) {
        for (unsigned n = 0; n < 3; ++n) {
            left = n;
            const bool linked = n && !reob_fault;
            if (!zone_00401000(&cpu, 0x401000, left, prev)) return 2;
            if (left != n - linked || prev != (linked ? 0x401010 : 0x401000)) return 3;
            if (cpu.eip != (linked ? 0x401030 : 0x401010)) return 4;
        }
    }
}'''
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / 'check.cpp'
            path.write_text(source)
            exe = path.with_suffix('')
            subprocess.run(['c++', '-std=c++20', '-O2', path, '-o', exe], check=True)
            subprocess.run([exe], check=True)
