import unittest

from tools.build_client import region_router
from tools.perf import zone_priority as priority


def zone(name,pcs):
    body=priority.DEF+name+'('+priority.ARGS+') {\n'+priority.SWITCH
    for pc in pcs:
        body+=f'''    case {pc:#x}u:
    L_{pc:08x}:
        hot_{pc:08x}(c);
        prev={pc:#x}u;
        if (!left || reob_fault) return true;
        if (c->eip=={pcs[0]:#x}u) {{ --left; goto L_{pcs[0]:08x}; }}
        return true;
'''
    body+='    default: return false;\n    }\n}\n'
    helpers=''.join(priority.HEADER+f'{pc:08x}(X86* c) {{\n    c->eip={pc+4:#x}u;\n}}\n'
                    for pc in pcs)
    return helpers+body


class ZonePriority(unittest.TestCase):
    def test_train_only_ranking_and_held_coverage(self):
        pcs={z+i for z in [0x400000,0x400200,0x400400,0x400600,0x723e00] for i in range(8)}
        pcs.add(0x400800)
        edges={'return':[(1,0x400002,40,8),(1,0x400001,20,5),(1,0x400003,20,6),
                         (1,0x400004,0,500),(1,0,8000,8000)],
               'indirect-call':[(2,0x400001,20,4),(2,0x400200,99,0),(2,0x400400,100,3),
                                (2,0x400600,39,0),(2,0x400601,40,0),(2,0x400602,21,0),
                                (2,0x723e00,500,1),(2,0x400800,500,2)]}
        chosen,stats=priority.choose(pcs,edges)
        self.assertEqual(chosen,{0x400000:[0x400001,0x400002],0x400400:[0x400400]})
        self.assertEqual(stats,dict(zones=2,entries=3,heldHits=20,heldSelected=526,heldTotal=529))
        with self.assertRaises(ValueError):
            priority.choose(pcs,{'return':[(4,0x400804,1,0)]})

    def setUp(self):
        self.targets={0x400000:[0x400009,0x400000],0x400200:[0x40020a]}
        raw=region_router([0x400000,0x400009,0x400200,0x40020a,0x400600],
                          indexed=True,front=True,wide=True)
        active=raw[raw.index(priority.ROUTER):].replace('bool region(','bool calls_region(')
        active=active.replace('return zone_00400200','return arena_zone_00400200')
        self.kernel='''uint32_t run(uint32_t budget) {
    if (reob_fault) return reob_fault;
    while (budget--) {
        if (!calls_region(&cpu,target,budget,previous) && !dispatch(&cpu,target)) return 3;
    }
    return 0;
}
'''
        self.special=zone('arena_zone_00400200',[0x400200,0x40020a])
        self.driver=raw+active+'extern "C" {\n'+self.kernel+'}\n'+self.special
        self.regions=zone('zone_00400000',[0x400000,0x400009])+zone('zone_00400600',[0x400600])

    def test_only_selected_active_zones_are_copied(self):
        code=priority.transform(self.driver,self.regions,self.targets)
        self.assertEqual(code.count('static constexpr unsigned short ids[]'),
                         self.driver.count('static constexpr unsigned short ids[]'))
        self.assertEqual(code.count('++route_runs[selected]'),1)
        self.assertLess(code.index('++route_runs[selected]'),code.index('if (reob_fault)'))
        for flag in ['true','false']:
            self.assertIn(self.kernel.split('{',1)[1][:-2].replace('budget,previous)',
                          f'budget,previous,{flag})'),code)
        self.assertIn(self.special,code)
        self.assertNotIn('priority_zone_00400600',code)
        self.assertNotIn('hot_00400600',code)
        self.assertIn(' : arena_zone_00400200(c,va,left,prev);',code)
        self.assertIn(' : zone_00400000(c,va,left,prev);',code)
        self.assertEqual(code.count(priority.HEADER),4)
        self.assertEqual(code.count('__asm__ volatile("");'),3)
        head,tail=code.split(priority.DEF+'priority_zone_00400000')[1].split(priority.SWITCH,1)
        self.assertLess(head.index('goto L_00400009;'),head.index('goto L_00400000;'))
        self.assertTrue(tail.startswith(self.regions.split(priority.SWITCH)[1].split(priority.HEADER)[0]))

    def test_reject_changed_route_missing_labels_and_conflicting_helpers(self):
        for targets in [{0x400000:[0x400000]*2},{0x400000:[0x400200]},
                        {0x400000:[0x400004]},{0x400400:[0x400400]}]:
            with self.assertRaises(ValueError):
                priority.transform(self.driver,self.regions,targets)
        for driver in [self.driver.replace('return zone_00400600','return zone_00400000'),
                       self.driver.replace('budget,previous','budget,prev'),
                       self.driver+priority.HEADER+'00400009(X86* c) {\n}\n']:
            with self.assertRaises(ValueError):
                priority.transform(driver,self.regions,self.targets)

    def test_llvm_must_retain_the_ordered_tests_before_the_switch(self):
        code="""   400a: block
 400b: local.get 1
 400c: i32.const 12345
 400f: i32.eq
 4010: br_if 4 # down
 4012: i32.const 111
 4015: local.set 4
 4016: local.get 1
 4018: i32.const 111
 401a: i32.eq
 401b: br_if 1
 401c: br_table 1 0
"""
        priority.check_entry(code,[12345,111])
        for bad in (code.replace('local.get 1','local.get 0'),code.replace('i32.eq','i32.ne'),
                    code.replace('br_if','br'),code.replace('i32.const 111','i32.const 112'),
                    code[code.index(' 4012:'):]):
            with self.assertRaisesRegex(ValueError,'missing priority branch'):
                priority.check_entry(bad,[12345,111])

    def test_late_placement_carries_inline_and_lookup_dependencies(self):
        primary="""alignas(16) static uint8_t arena[GUEST_SIZE];
template<bool Five>
static __attribute__((always_inline)) bool lookup_batch(uint8_t (&arena)[GUEST_SIZE]) {
    return Five;
}
"""+priority.HEADER+"""004d8220(X86* c) {
    c->eip=1;
}
"""+priority.ROUTER+"""inline_zone_004d8200(X86* c,unsigned va,unsigned& left,unsigned& prev) {
    hot_004d8220(c);
    return true;
}
"""
        tail=''.join(priority.DEF+f'priority_zone_{i:08x}() {{}}\n' for i in range(59))
        tail+='''inline_zone_004d8200(c,va,left,prev);
stack_zone_006dfe00(c,va,left,prev);
lookup_batch<true>(arena);
lookup_batch<false>(arena);
'''
        driver,late=priority.late_helpers(primary+tail,'#include "x86.h"\n'+priority.HEADER)
        self.assertIn('alignas(16) uint8_t arena[GUEST_SIZE];',driver)
        self.assertNotIn('priority_zone_',driver)
        self.assertTrue(late.endswith(tail))
        self.assertIn('extern uint8_t arena[GUEST_SIZE];',late)
        self.assertEqual(late.count('template<bool Five>'),1)
        self.assertIn('bool stack_zone_006dfe00('+priority.ARGS+');',late)
        self.assertLess(late.index('void hot_004d8220'),late.index('bool inline_zone_004d8200'))
        for pattern in ('static uint8_t arena','void hot_004d8220','lookup_batch<true>',
                        'inline_zone_004d8200(c,','template<bool Five>'):
            with self.assertRaises(ValueError):
                priority.late_helpers((primary+tail).replace(pattern,'gone'),'')
