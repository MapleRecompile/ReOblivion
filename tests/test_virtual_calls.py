import unittest

from tests.test_zone_calls import CALLER,CALLEE,P,T,K,R,ROUTER,zone
from tools.perf.virtual_calls import anchor_shifts,select_paths
from tools.perf.zone_calls import direct_zones,specialize

V,U=0x402200,0x402206
ROWS={P:dict(exit='indirect-call',targets=['1005']),K:dict(exit='return'),
      T:dict(exit='branch',targets=['2200','2206']),V:dict(exit='return'),
      U:dict(exit='call',targets=['1000','2200'])}


class VirtualCalls(unittest.TestCase):
    def test_shift_anchor_keeps_the_original_expression(self):
        shift='c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* SHR ECX */'
        raw='other();\n    '+shift+'\n'
        self.assertEqual(anchor_shifts(raw),'other();\n    [[clang::always_inline]] '+shift+'\n')
        with self.assertRaises(ValueError):
            anchor_shifts(raw+'    unexpected = shr32_f(c,a,b);')

    def test_training_selects_without_following_nested_continuation(self):
        obs=[[P,T,256,0],[P,0,64,1000]]
        self.assertEqual(select_paths(ROWS,obs),([(P,T,K,(V,),256,0)],{T:(V,U)}))
        self.assertEqual(select_paths(ROWS,obs+[[P,V,1,0]]),([],{}))
        self.assertEqual(select_paths({**ROWS,V:dict(exit='jump',targets=['2206'])},obs),([],{}))
        self.assertEqual(select_paths({**ROWS,T:dict(exit='return')},obs),
                         ([(P,T,K,(T,),256,0)],{}))

    def test_chained_dispatch_checks_pc_fault_and_budget(self):
        edges,bridges=select_paths(ROWS,[[P,T,400,1]])
        router=ROUTER+'return zone_00402200(c,va,left,prev);\n'
        active=CALLER+CALLEE+zone(V,[(V,None),(U,None)])
        _,prefix=specialize(active,router,edges,bridges)
        _,code=direct_zones(prefix,router)
        order=['hot_00401000(c);','if (c->eip==0x402000u && !(g_watch_len',
               'zone_00402000(c,0x402000u,left,prev);',
               'if (!left || reob_fault || prev!=0x402000u || !(c->eip==0x402200u || c->eip==0x402206u))',
               '--left;','static_cast<volatile uint32_t&>(prev)=c->eip;',
               'zone_00402200(c,c->eip,left,prev);',
               'if (!left || reob_fault || (prev!=0x402200u) || c->eip!=0x401005u)',
               'if (c->eip == 0x401005u) { --left; goto L_00401005; }']
        for marker in order:
            code=code[code.index(marker)+len(marker):]
        with self.assertRaisesRegex(ValueError,'invalid second zone'):
            specialize(active,router,edges,{T:(V,R)})
        with self.assertRaisesRegex(ValueError,'invalid call path'):
            specialize(active,router,edges,{T:(V,V+1)})
