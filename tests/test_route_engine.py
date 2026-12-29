from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf import route_engine as route


SAMPLE="""#include <stdint.h>
#include <cassert>
static constexpr unsigned image_base=0x400000u,image_size=7704576u;
static constexpr unsigned return_sentinel=0x20000u,stub_base=0xc00000u,stub_end=stub_base+3632u;
struct CPU { unsigned eip; } cpu;
enum Stop:unsigned {Budget,Returned,NeedsHost,UnmappedPC,InvalidPC} reason;
unsigned reob_fault,previous,cold,hot;
bool dispatch(CPU*,unsigned va) {
    assert(previous==va);
    ++cold;
    if (va==0x974e00) {reob_fault=10;return true;}
    return va==image_base;
}
bool calls_region(CPU*,unsigned va,unsigned& left,unsigned& prev) {
    assert(prev==va);
    unsigned i=(va>>9)-8200u;
    if(i>=11167u) return false;
    ++hot;
    if(va==0x401001) {reob_fault=9;return true;}
    if(va!=0x401000) return false;
    if(left) {--left;prev=0x401008;}
    cpu.eip=stub_base;
    return true;
}
// case 1u: return zone_00401000(c,va,left,prev);
// case 1439u: return zone_00974c00(c,va,left,prev);
extern "C" {
uint32_t dynamic_base() { return 0xce0000u; }
uint32_t run(uint32_t budget) {
    if (reob_fault) return reob_fault;
    while (budget--) {
        unsigned target=cpu.eip;
        if(target==return_sentinel) return reason=Returned;
        if(!(target&15) && ((target>=stub_base && target<stub_end) ||
            (target>=dynamic_base() && target<dynamic_base()+65536u))) return reason=NeedsHost;
        if(target-image_base>=image_size) return reason=InvalidPC;
        previous=target;
        if(!((target>=0x401000 && target<0x975000 && calls_region(&cpu,target,budget,previous)) ||
             dispatch(&cpu,target))) return reason=UnmappedPC;
        if(reob_fault) return reason=Stop(reob_fault);
    }
    return reason=Budget;
}
}
"""

TEST="""
struct Result {
    unsigned result,pc,last,status,fault,slow,fast;
    bool operator==(const Result&) const=default;
};
Result check(unsigned pc,unsigned budget,bool fast,unsigned fault=0) {
    previous=0x1234;
    reason=UnmappedPC;
    reob_fault=fault;
    cpu.eip=pc;
    hot=cold=0;
    route_select(fast);
    unsigned number=route_count();
    unsigned code=run(budget);
    assert(route_count()==number+unsigned(fast));
    return {code,cpu.eip,previous,reason,reob_fault,cold,hot};
}
int main(){
    // Both ends of every 512-byte bucket up to and beyond dynamic imports.
    for(unsigned pc=0;pc<=0xd00000;pc+=512)
        for(unsigned k: {0u,511u}) assert(check(pc+k,1,false)==check(pc+k,1,true));
    for(unsigned pc:{0xffffffffu,0x401000u,0x401001u,0x974e00u,0x974fffu,
                     stub_end-16,stub_end-1,stub_end,0x400000u,image_base+image_size-1})
        for(unsigned n=0;n<5;n++){
            assert(check(pc,n,false)==check(pc,n,true));
            assert(check(pc,n,false,11)==check(pc,n,true,11));
        }
    assert(check(0x401000,3,true).last==0x401008);
}
"""


class RouteEngine(unittest.TestCase):
    def test_fixed_route_has_no_counting_or_fallback_loop(self):
        body=route.transform(SAMPLE,False)
        self.assertEqual(body.count('while (budget--)'),1)
        self.assertNotIn('route_runs',body)
        for marker in ['0xce0000u','-8200u','case 1439u:','calls_region(&cpu']:
            with self.assertRaises(ValueError):
                route.transform(SAMPLE.replace(marker,'changed'),True)

    @unittest.skipUnless(shutil.which('c++'),'requires a C++20 compiler')
    def test_all_bucket_boundaries_and_fault_publication(self):
        with TemporaryDirectory() as tmp:
            exe=Path(tmp)/'routes'
            code='#include <initializer_list>\n'+route.transform(SAMPLE,True)+route.CONTROL+TEST
            subprocess.run(['c++','-std=c++20','-O2','-x','c++','-','-o',exe],
                           input=code,text=True,check=True)
            subprocess.run([exe],check=True)
