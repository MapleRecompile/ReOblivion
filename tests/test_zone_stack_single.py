import unittest

from tools.build_client import region_router
from tools.perf.zone_stack import HEADER, ZONE, paired
from tools.perf.zone_stack_single import merge


class SingleStack(unittest.TestCase):
    def test_router_and_matching_bodies(self):
        pcs=(0x402bb0,0x41cd10,0x716f30,0x717040,0x723e00)
        router=region_router(pcs,indexed=True,front=True,wide=True)
        active=router.replace('bool region(','bool trial_region(').replace(
            'zone_00716e00','prefix_zone_00716e00').replace('zone_00717000','pair_zone_00717000')
        header='// shared helpers\n'
        driver=router+active+'''extern "C" {
uint32_t run(uint32_t budget);
uint32_t run_watched(uint32_t budget) { return run(1); }
uint32_t run(uint32_t budget) {
    return trial_region(&cpu,target,budget,previous);
}
}
'''+header+HEADER+'00716f30(X86* c) {}\n'
        body='''(X86* c) {
    {   /* 00402bb0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00402bb1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x402bb6u);
        recomp_call(c, 0x401ec0u);
    }
}
'''
        regions=header+''.join(HEADER+f'{pc:08x}'+body for pc in pcs)
        regions+=''.join(ZONE+f'{pc&~511:08x}(X86* c) {{ hot_{pc:08x}(c); return true; }}\n' for pc in pcs)
        code,extra,counts=paired(driver,regions,'both')
        self.assertEqual(counts,dict(push=1,words=2,entries=1,zones=1))
        single=merge(driver,code,header,extra)
        self.assertTrue(single.startswith(router))
        self.assertTrue(single.endswith(extra[len(header):]))
        self.assertEqual(single.count(header),1)
        self.assertIn('return stack_region(&cpu,target,budget,previous)',single)
        self.assertIn('return stack_zone_00402a00(',single)
        self.assertIn('return prefix_zone_00716e00(',single)
        self.assertIn('return pair_zone_00717000(',single)
        self.assertNotIn("stack_zone_00723e00",single)
        self.assertIn('return run(1);',single)
        self.assertNotIn('run_prefix',single)
        self.assertNotIn('trial_region(',single)
        with self.assertRaises(ValueError):
            merge(driver,code,header,extra.replace('00402bb0','00716f30'))
        with self.assertRaises(ValueError):
            merge(driver,code.replace('run_prefix(','changed('),header,extra)
