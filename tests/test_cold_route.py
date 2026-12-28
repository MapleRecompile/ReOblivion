"""Validate driver-side dispatch without loading guest memory or a game."""
import json
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.build_client import sha, snapshot
from tools.perf.cold_route import pair, table, slot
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

    def test_standalone_and_paired(self):
        with TemporaryDirectory() as tmp:
            src=Path(tmp)/'src'
            src.mkdir()
            driver='''extern "C" {
uint32_t run(uint32_t budget) {
    return region(&cpu,target,budget,previous) || dispatch(&cpu, target);
}
}
'''
            (src/'driver.cpp').write_text(driver)
            (src/'source-map.json').write_text('{\n"0x00001000":{"guestVA":"0x00401000","entry":"fn_00401000"}\n}\n')
            m=dict(schema=1,profile='test',files={p.name:sha(p) for p in src.iterdir()},
                   sources=['driver.cpp'],generator={},sceneRegions=['0x402000'],
                   exports=['run'],dispatch='pages-4k')
            (src/'manifest.json').write_text(json.dumps(m))
            plan=dict(selection=dict(pcs=['0x401000']),driver=m['files']['driver.cpp'],
                      sourceMap=m['files']['source-map.json'])
            for single in (True,False):
                dst=Path(tmp)/str(single)
                pair(src,dst,plan,single=single)
                self.assertEqual(snapshot(dst)['exports'],['run'] if single else ['run','run_prefix'])
                code=(dst/'driver.cpp').read_text()
                self.assertEqual(code.count('direct(&cpu,target)'),1)
                self.assertEqual(code.count('dispatch(&cpu, target)'),1 if single else 2)
                self.assertEqual(snapshot(src),m)
            with self.assertRaises(ValueError):
                pair(src,Path(tmp)/'bad',{**plan,'driver':'invalid'},single=True)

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
