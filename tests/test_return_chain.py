from pathlib import Path
import unittest

from tools.perf import return_chain as chain


REGIONS='#include "x86.h"\n'+chain.HEADER+'006d6fa1() {}\n'
KERNEL=Path(chain.__file__).with_suffix('.inc').read_text()
DRIVER=('static uint8_t arena[GUEST_SIZE];\n'+chain.ROUTER+'''calls_region() {
    case 612u: return arena_zone_006d6e00(c,va,left,prev);
}
'''+''.join(chain.HEADER+pc+'(X86 *c) {\n}\n' for pc in ('006d6f80','006d6f8a','006d6fa1'))+
    chain.ZONE+'''006d6e00(X86* c, uint32_t va, uint32_t& left, uint32_t& prev) {
    L_006d6f80:
        hot_006d6f80(c);
    L_006d6f8a:
        hot_006d6f8a(c);
        stack_zone_006dfe00(c,0x6dff70u,left,prev);
        if (c->eip == 0x6d6fa1u) { --left; goto L_006d6fa1; }
    L_006d6fa1:
        hot_006d6fa1(c);
        prev=0x6d6fa1u;
        return true;
}
''')


class ReturnChain(unittest.TestCase):
    def test_preserve_active_virtual_call_and_observed_path(self):
        for enabled in (False,True):
            driver,late=chain.transform(DRIVER,REGIONS,KERNEL,enabled)
            self.assertIn(chain.GUARD+' ? arena_zone_006d6e00(c,va,left,prev) : chain_zone_006d6e00(',driver)
            self.assertIn(DRIVER[DRIVER.index(chain.ZONE):],driver)
            self.assertNotIn('static uint8_t arena',driver)
            self.assertIn('extern uint8_t arena[GUEST_SIZE]',late)
            self.assertIn('bool stack_zone_006dfe00(X86*',late)
            self.assertIn('stack_zone_006dfe00(c,0x6dff70u,left,prev);',late)
            self.assertIn('--left; goto L_006d6fa1;',late)
            entry=late.split(chain.LABEL)[1]
            self.assertLess(entry.index(chain.GUARD),entry.index('return_chain(c,left,prev)'))
            self.assertLess(entry.index('return_chain(c,left,prev)'),entry.index('hot_006d6fa1(c);'))
            self.assertIn('prev=0x6d6fa1u;',entry)
            self.assertEqual('list_disabled ||' in driver,enabled)
            self.assertEqual('list_select' in late,enabled)
            self.assertEqual('list_count' in late,enabled)
            self.assertEqual('++list_groups; list_nodes+=3;' in entry,enabled)
            self.assertEqual('++list_fallback;' in entry,enabled)
            if enabled:
                self.assertLess(entry.index('++list_fallback;'),entry.index('hot_006d6fa1(c);'))

    def test_rejects_stale_route_or_missing_continuation(self):
        for marker in ('return arena_zone_006d6e00(',chain.LABEL,'--left; goto L_006d6fa1;',
                       'hot_006d6f8a(c);','0x6dff70u',chain.HEADER,'static uint8_t arena'):
            with self.subTest(marker=marker),self.assertRaises(ValueError):
                chain.transform(DRIVER.replace(marker,''),REGIONS,KERNEL,True)
        with self.assertRaises(ValueError):
            chain.transform(DRIVER+DRIVER,REGIONS,KERNEL,False)
        with self.assertRaises(ValueError):
            chain.transform(DRIVER,REGIONS,'',False)
