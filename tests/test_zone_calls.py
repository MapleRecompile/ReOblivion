from pathlib import Path
import shutil
import subprocess
from tempfile import TemporaryDirectory
import unittest

from tools.perf.zone_calls import DEF, HEADER, START, direct_zones, generate, inject, select, single_helpers, specialize


def zone(base,pcs):
    text=DEF+f'arena_zone_{base:08x}(X86* c,uint32_t va,uint32_t& left,uint32_t& prev) {{\n    switch(va) {{\n'
    for pc,nxt in pcs:
        text+=f'''    case {pc:#x}u:
    L_{pc:08x}:
        hot_{pc:08x}(c);
        prev={pc:#x}u;
'''
        if nxt:
            text+=f'''        if (!left || reob_fault) return true;
        if (c->eip == {nxt:#x}u) {{ --left; goto L_{nxt:08x}; }}
'''
        text+='        return true;\n'
    return text+'    default: return false;\n    }\n}\n'


P,T,K,R=0x401000,0x402000,0x401005,0x402004
CALLER=zone(P,[(P,K),(K,None)])
CALLEE=zone(T,[(T,R),(R,None)])
EDGE=(P,T,K,(R,),20,10)
ROUTER='return stack_zone_00401000(c,va,left,prev);\nreturn zone_00402000(c,va,left,prev);\n'


class ZoneCalls(unittest.TestCase):
    def test_single_entry_reuses_exact_helpers_only(self):
        common=HEADER+'00401000(X86* c) {\n    shared(c);\n}\n'
        other=HEADER+'00402000(X86* c) {\n    ordinary(c);\n}\n'
        _,prefix=specialize(common+other+CALLER+CALLEE,ROUTER,[EDGE])
        extra=single_helpers(common,prefix)
        self.assertNotIn(common,extra)
        self.assertIn(other,extra)
        self.assertIn('bool leaf_00402000(',extra)
        self.assertIn('bool arena_zone_00401000(',extra)
        direct=single_helpers(common,prefix,ROUTER)
        self.assertNotIn('leaf_',direct)
        self.assertIn('zone_00402000(c,0x402000u,left,prev);',direct)
        self.assertIn('bool arena_zone_00401000(',direct)
        with self.assertRaisesRegex(ValueError,'missing original'):
            single_helpers(common,prefix,'')
        with self.assertRaisesRegex(ValueError,'ambiguous'):
            single_helpers(common,prefix,ROUTER+ROUTER)
        specialized=single_helpers(common,prefix,ROUTER.replace('return zone_','return pair_zone_'))
        self.assertIn('pair_zone_00402000(c,0x402000u,left,prev);',specialized)
        with self.assertRaisesRegex(ValueError,'conflicting'):
            single_helpers(common.replace('shared','different'),prefix)

    def test_direct_pair_routes_to_existing_symbol_without_changing_original(self):
        head='#include "x86.h"\n'
        caller=''.join(HEADER+f'{pc:08x}(X86*) {{\n}}\n' for pc in (P,K))
        callee=''.join(HEADER+f'{pc:08x}(X86*) {{\n}}\n' for pc in (T,R))
        regions=head+caller+callee+(CALLER+CALLEE).replace('arena_zone_','zone_')
        active=head+caller+CALLER.replace('arena_zone_','stack_zone_')
        kernel='uint32_t run(uint32_t budget) {\n return stack_region(&cpu,target,budget,previous);\n}\n'
        router=START+'stack_region() {\n'+ROUTER+'}\n'
        driver=router+'extern "C" {\nuint32_t dynamic_base() { return 0xce0000u; }\n'+kernel+'}\n'+active
        both,prefix=generate(driver,regions,[P,K,T,R],[EDGE],direct=True)
        self.assertIn(router,both)
        self.assertIn(kernel,both)
        self.assertIn('uint32_t run_prefix(',both)
        self.assertIn('bool zone_00402000(X86*,uint32_t,uint32_t&,uint32_t&);',prefix)
        self.assertIn('zone_00402000(c,0x402000u,left,prev);',prefix)
        self.assertNotIn('leaf_',prefix)

    def test_overlapping_target_always_uses_original_router(self):
        _,prefix=specialize(CALLER+CALLEE,ROUTER,[EDGE])
        decl,code=direct_zones(prefix+CALLEE,ROUTER)
        self.assertIn('bool zone_00402000(',decl)
        self.assertIn('bool arena_zone_00402000(',code)
        self.assertIn('zone_00402000(c,0x402000u,left,prev);',code)
        self.assertNotIn('arena_zone_00402000(c,0x402000u,left,prev);',code)
        with self.assertRaisesRegex(ValueError,'missing original'):
            direct_zones(prefix+CALLEE,ROUTER.replace('return zone_', 'return arena_zone_'))

    def test_inline_only_shared_target_uses_unmodified_body(self):
        _,prefix=specialize(CALLER+CALLEE,ROUTER,[EDGE])
        decl,code=direct_zones(prefix+CALLEE,ROUTER,inline_shared=True)
        self.assertEqual(decl,'')
        self.assertIn(CALLEE.replace(DEF+'arena_zone_',
                      'static __attribute__((always_inline)) bool inline_zone_'),code)
        self.assertIn('inline_zone_00402000(c,0x402000u,left,prev);',code)
        self.assertIn(CALLEE,code)
        self.assertNotIn('leaf_',code)
        with self.assertRaisesRegex(ValueError,'missing shared'):
            direct_zones(prefix,ROUTER,inline_shared=True)

    def test_train_only_and_reject_nested_calls(self):
        rows={P:dict(exit='call',targets=['2000','1005']),K:dict(exit='return'),
              T:dict(exit='branch',targets=['2004','3000']),R:dict(exit='return'),
              P+8:dict(exit='call',targets=['2000','1005'])}
        counts=[[P+8,1,500],[P,20,10]]
        self.assertEqual(select(rows,counts,1),[EDGE])
        for kind in ['call','indirect-call','iat-call','jump']:
            rows[T]=dict(exit=kind,targets=['3000'])
            self.assertFalse(select(rows,counts))

    def test_reject_missing_continuation_or_missing_case(self):
        with self.assertRaises(ValueError):
            inject(CALLER,P,T,K+1,(R,))
        with self.assertRaises(ValueError):
            specialize(CALLER+CALLEE.replace('case 0x402004','case 0x402006'),ROUTER,[EDGE])

    @unittest.skipUnless(shutil.which('clang++'),'requires clang++')
    def test_budget_fault_watch_side_exit_and_redirected_return(self):
        router,trial=specialize(CALLER+CALLEE,ROUTER,[EDGE])
        self.assertIn('return arena_zone_00401000(',router)
        self.assertIn('return zone_00402000(',router)
        self.assertNotIn('arena_zone_00402000(',trial)
        code=r"""
#include <cassert>
#include <cstdint>
constexpr unsigned image_base=0x400000,image_size=0x600000,stub_base=0xa00000,return_sentinel=0;
struct X86 { unsigned eip,sp,slot,mask,events; bool operator==(const X86&)const=default; };
unsigned reob_fault,g_watch_len,g_dirty_count,recomp_frame_watch,leaf_hits;
unsigned* published;
void hot_00401000(X86* c){
    --c->sp; c->slot=0x401005; c->eip=0x402000;
    if(c->mask&1)reob_fault=1;
}
void hot_00402000(X86* c){
    assert(*published==0x402000);
    if(c->mask&2)reob_fault=2;
    if(c->mask&4)c->slot=0x401008;
    c->eip=(c->mask&8)?0x403000:0x402004;
}
void hot_00402004(X86* c){
    c->eip=c->slot; ++c->sp; if(c->mask&16)reob_fault=3;
}
void hot_00401005(X86* c){assert(*published==0x401005); ++c->events; c->eip=0x403000;}
"""+CALLER.replace('arena_zone_','base_zone_')+CALLEE+trial.replace(
            'leaf_00402000(c,','++leaf_hits; leaf_00402000(c,')+r"""
struct Result { X86 cpu; unsigned left,prev,fault; bool operator==(const Result&)const=default; };
Result run(bool opt,unsigned budget,unsigned mask) {
    X86 c{0x401000,8,0,mask,0};
    unsigned prev=0;
    published=&prev;
    reob_fault=leaf_hits=0;
    g_watch_len=mask&32; g_dirty_count=mask&64; recomp_frame_watch=mask&128;
    while(budget && !reob_fault && c.eip!=0x403000 && c.eip!=0x401008) {
        --budget; prev=c.eip;
        auto fn=prev>=0x402000?arena_zone_00402000:(opt?arena_zone_00401000:base_zone_00401000);
        assert(fn(&c,c.eip,budget,prev));
    }
    return {c,budget,prev,reob_fault};
}
int main(){
    for(unsigned n=0;n<=6;++n) for(unsigned m=0;m<256;++m) {
        auto a=run(false,n,m);
        auto b=run(true,n,m);
        assert(a==b);
        assert(leaf_hits==unsigned(n>1 && !(m&1) && m<32));
    }
}
"""
        with TemporaryDirectory() as folder:
            exe=Path(folder)/'test'
            subprocess.run(['clang++','-std=c++20','-O2','-x','c++','-','-o',exe],
                           input=code,text=True,check=True)
            subprocess.run([exe],check=True)
