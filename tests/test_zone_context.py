import unittest

from tests.test_zone_priority import zone
from tools.perf import zone_context as ctx


class ZoneContext(unittest.TestCase):
    def setUp(self):
        self.name='arena_zone_00400200'
        self.body=ctx.DEF+self.name+zone(self.name,[0x400200,0x400220]).split(ctx.DEF+self.name)[1]

    def test_wraps_the_exact_active_body(self):
        code=ctx.specialize(self.name,self.body)
        self.assertIn(self.body.split(self.name,1)[1],code)
        self.assertIn('uint32_t ctx_arena_zone_00400200(uint32_t va,uint32_t left)',code)
        self.assertIn('local_arena_zone_00400200(&cpu,va,left,previous) ? left : ~uint32_t(0)',code)
        self.assertNotIn('static X86',code)

    def test_keeps_trap_regressions_and_address_tables_out(self):
        for pc in (0x7c6536,0x87c8c9,0x57f25f,0x57f260,0x723e00,0x7ff000,0x974c00):
            self.assertIn(pc&~511,ctx.KEEP)
        self.assertEqual(len(ctx.KEEP),6)

    def test_unknown_miss_and_wrong_target_rejected(self):
        for body in (self.body.replace('return false;', 'return true;'),
                     self.body.replace('return true;', 'return false;',1),
                     self.body.replace(self.name,'stack_zone_00400200')):
            with self.assertRaises(ValueError):
                ctx.specialize(self.name,body)
