"""Validate driver-side dispatch without loading guest memory or a game."""
import json
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.cold_route import table, slot
from tools.perf.walk_cpu import select

ROOT=Path(__file__).resolve().parents[1]


class ColdRoute(unittest.TestCase):
    def test_refuse_collisions_and_bad_addresses(self):
        p=0x401000
        collision=next(k for k in range(p+1,p+50000) if slot(p)==slot(k))
        self.assertNotEqual(p,collision)
        for rows in ([],[0],[1<<32],[p,p],[p,collision]):
            with self.assertRaises(ValueError):
                table(rows)
        choice=select([[p,0,5,0],[collision,0,4,6000]],set())
        self.assertEqual(choice['pcs'],[hex(p)])
        self.assertEqual(choice['heldHits'],0)

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_compiled_routes_on_entire_guest_interval(self):
        report=json.loads((ROOT/'reports/tes4-1.0.228-cb6aa2fb/walk-cpu.json').read_bytes())
        pcs=list(map(lambda p:int(p,16),report['selection']['pcs']))
        self.assertEqual(len(pcs),512)
        source='''#include <stdint.h>
#include <assert.h>
struct X86 { uint32_t target; };
''' +table(pcs)
        source+=''.join(f'void fn_{p:08x}(X86* c) {{c->target={p}u;}}\n' for p in pcs)
        source+='static const uint32_t hits[]={'+','.join(map(str,sorted(pcs)))+'};\n'
        source+='''
int main() {
    uint32_t pos=0;
    for(uint32_t pc=0x401000;pc<=0x9dd94b;pc++) {
        X86 state{};
        bool match=pos<512 && pc==hits[pos];
        assert(direct(&state,pc)==match);
        assert(state.target==(match?pc:0u));
        if(match) ++pos;
    }
    assert(pos==512);
    X86 end{};
    assert(!direct(&end,0) && !direct(&end,0xffffffffu) && !end.target);
}
'''
        with TemporaryDirectory() as tmp:
            output=Path(tmp)/'trial'
            subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-','-o',output],
                           input=source,text=True,check=True)
            subprocess.run([output],check=True)
