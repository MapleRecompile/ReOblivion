import unittest

from tools.perf.list_engine import DEF,HEADER,ROUTER,ZONE,transform


DRIVER=('static uint8_t arena[GUEST_SIZE];\n'+ROUTER+'''calls_region() {
    case 616u: return zone_006d7600(c,va,left,prev);
}
extern "C" {
}
''')
REGIONS=('#include "x86.h"\n'+HEADER+'006d7620() {\n}\n'+DEF+ZONE+'''() {
    L_006d7620:
        hot_006d7620(c);
        if (a) { --left; goto L_006d7620; }
        if (b) { --left; goto L_006d762b; }
        if (d) { --left; goto L_006d7642; }
    L_006d762b:
        return true;
    L_006d7642:
        return true;
}
''')
KERNEL='static inline bool list_scan() {return false;}'


class ListEngine(unittest.TestCase):
    def test_private_route_and_charged_continuations(self):
        for control in [False,True]:
            primary,late=transform(DRIVER,REGIONS,KERNEL,control)
            self.assertIn('g_mem!=arena ? zone_006d7600(c,va,left,prev) : list_zone_006d7600(',primary)
            self.assertIn('g_watch_len|g_dirty_count|recomp_frame_watch',primary)
            self.assertNotIn('static uint8_t arena',primary)
            self.assertIn('extern uint8_t arena[GUEST_SIZE]',late)
            self.assertEqual('extern unsigned list_disabled;' in primary,control)
            self.assertEqual('list_groups' in late,control)
            self.assertEqual('list_nodes' in late,control)
            self.assertEqual('list_select' in late,control)
            fast=late.split('if (list_scan(c,left,prev)) {')[1].split('hot_006d7620(c);')[0]
            self.assertEqual(fast.count('--left;'),1)
            self.assertLess(fast.index('if (!left)'),fast.index('--left;'))
            for label in ('006d7620','006d762b','006d7642'):
                self.assertIn('goto L_'+label+';',fast)

    def test_missing_original_edges_and_conflicting_router(self):
        for bad in ['L_006d762b:', '--left; goto L_006d7642;',HEADER,'hot_006d7620(c);']:
            with self.assertRaises(ValueError):
                transform(DRIVER,REGIONS.replace(bad,''),KERNEL,True)
        with self.assertRaises(ValueError):
            transform(DRIVER+DRIVER,REGIONS,KERNEL,False)
