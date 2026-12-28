"""Verify the paired budget ABI and range guard without proprietary files."""
from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tests.test_zone_state import BODY, PCS
from tools.build_client import region_router
from tools.perf.value_budget import STOP_CHECKS, fastpath, specialize, specialize_driver

DYNAMIC='uint32_t dynamic_base() { return 0xce0000u; }'
KERNEL='''uint32_t run(uint32_t budget) {
    while (budget--) {
        const uint32_t target = cpu.eip;
'''+STOP_CHECKS+'''        previous = target;
        if (!(((target >= 0x401000u && target < 0x975000u) && region(&cpu,target,budget,previous)) || dispatch(&cpu, target))) return reason = UnmappedPC;
        if (reob_fault) return reason = reob_fault;
    }
    return reason = Budget;
}
'''


class ValueBudget(unittest.TestCase):
    def test_reject_unproven_shortcuts(self):
        with self.assertRaisesRegex(ValueError,'dynamic range'):
            fastpath(DYNAMIC.replace('ce0000','800000'),KERNEL)
        with self.assertRaisesRegex(ValueError,'stop checks'):
            fastpath(DYNAMIC,KERNEL.replace('InvalidPC','Returned'))
        with self.assertRaisesRegex(ValueError,'signatures'):
            specialize(BODY,2)
        with self.assertRaisesRegex(ValueError,'exits'):
            specialize(BODY.replace('return true;','return 1;'),1)
        with self.assertRaisesRegex(ValueError,'run loop'):
            specialize_driver('',KERNEL.replace('budget--','--budget'))

    @unittest.skipUnless(shutil.which('clang++'),'needs clang++')
    def test_fallback_exact_budget_and_fault(self):
        router=region_router(PCS,indexed=True,front=True,wide=True)
        routes,code=specialize_driver(router,fastpath(DYNAMIC,KERNEL))
        zones=specialize(BODY,1).replace('zone_','prefix_zone_')
        source='''#include <stdint.h>
#include <cassert>
#define RECOMP_CTX __restrict
struct X86 { uint32_t eip; } cpu;
constexpr uint32_t return_sentinel=0x20000, stub_base=0xc00000, stub_end=0xc10000;
constexpr uint32_t image_base=0x400000, image_size=0x600000;
enum { Budget,Returned,NeedsHost,UnmappedPC,InvalidPC };
unsigned calls,reason,previous,reob_fault;
bool dispatch(X86*,uint32_t) { ++calls; return false; }
'''+DYNAMIC+zones+routes+code+'''
int main() {
    auto check=[](unsigned pc,unsigned n,unsigned stop,unsigned fallbacks,unsigned last) {
        cpu.eip=pc;
        calls=0;
        previous=123;
        assert(run_prefix(n)==stop && calls==fallbacks && previous==last);
    };
    check(0x401000,0,Budget,0,123);
    check(0x401000,1,Budget,0,0x401000);
    check(0x401000,2,Budget,0,0x401010);
    check(0x401010,0xffffffffu,UnmappedPC,1,0x401030);
    check(0x401001,1,UnmappedPC,1,0x401001);
    check(0x400fff,1,UnmappedPC,1,0x400fff);
    check(0x974fff,1,UnmappedPC,1,0x974fff);
    check(0x975000,1,UnmappedPC,1,0x975000);
    check(return_sentinel,1,Returned,0,123);
    check(stub_base,1,NeedsHost,0,123);
    check(dynamic_base(),1,NeedsHost,0,123);
    check(dynamic_base()+1,1,InvalidPC,0,123);
    check(0xffffffffu,1,InvalidPC,0,123);
    reob_fault=9;
    check(0x401000,2,9,0,0x401000);
    assert(cpu.eip==0x401010);
}
'''
        with TemporaryDirectory() as tmp:
            exe=Path(tmp)/'check'
            subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-','-o',exe],
                           input=source,text=True,check=True)
            subprocess.run([exe],check=True)
