import unittest

from tools.build_client import region_router
from tools.perf.zone_bitmap import HEADER, ZONE, route, specialize


class BitmapTests(unittest.TestCase):
    def setUp(self):
        router=region_router((0x41cd10,0x41cd95,0x716e00),indexed=True,front=True,wide=True)
        self.router=router
        trial=router.replace('bool region(','bool trial_region(').replace('zone_00716e00','prefix_zone_00716e00')
        self.driver=router+trial+'''extern "C" {
uint32_t run(uint32_t budget) {
    return trial_region(&cpu,target,budget,previous) || dispatch(&cpu,target);
}
}
'''
        self.source='// common\n'+HEADER+'0041cd10(X86* c) {}\n'+HEADER+'00716e00(X86* c) {}\n'+ZONE+'''0041cc00() {
        hot_0041cd10(c);
    L_0041cd48:
        hot_0041cd95(c);
}
'''+ZONE+'00716e00() {}\n'

    def test_paired_dispatch_only_affects_alternate(self):
        out=route(self.driver,True)
        self.assertIn(self.router,out)
        self.assertEqual(out.count('return zone_0041cc00('),2)
        self.assertEqual(out.count('return bitmap_zone_0041cc00('),1)
        self.assertEqual(out.count('return prefix_zone_00716e00('),2)
        self.assertIn('return trial_region(&cpu,target,budget,previous)',out)
        self.assertIn('return bitmap_region(&cpu,target,budget,previous)',out)
        self.assertEqual(out.count('uint32_t run_prefix('),1)
        with self.assertRaises(ValueError):
            route(out,True)

    def test_single_dispatch(self):
        out=route(self.driver,False)
        self.assertIn(self.router,out)
        self.assertEqual(out.count('return zone_0041cc00('),1)
        self.assertEqual(out.count('return bitmap_zone_0041cc00('),1)
        self.assertNotIn('run_prefix',out)
        self.assertNotIn('bitmap_region',out)

    def test_keep_unfused_entries_and_charge_next_block(self):
        header,out=specialize(self.source)
        self.assertEqual(header,'// common\n')
        self.assertNotIn('00716e00',out)
        self.assertIn('bitmap_zone_0041cc00(',out)
        self.assertIn('if (prev==0x41cd41u) return true;\n            --left;\n            goto L_0041cd48;',out)
        self.assertIn('hot_0041cd10(c);',out)
        self.assertIn('bitmap_walk(c,left);\n        hot_0041cd95(c);',out)
        for marker in ('L_0041cd48:', 'hot_0041cd10(c);','hot_0041cd95(c);','0041cc00()'):
            with self.assertRaises(ValueError):
                specialize(self.source.replace(marker,''))
