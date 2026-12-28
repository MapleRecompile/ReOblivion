import unittest

from tools.perf.zone_arena import ARENA, DECL, FIXED, START, accessors, transform
from tools.perf.zone_dot import HEADER, ZONE


PCS=(0x401010,0x401214,0x401410,0x401610)
NAMES=('','stack_','prefix_','pair_')
HEAD='#include "x86.h"\n'
RUN='uint32_t run(uint32_t budget) {\n    return stack_region(&cpu,target,budget,previous);\n}\n'


def helper(pc,name):
    return HEADER+f'{pc:08x}() {{ {name}body(); }}\n'


def zone(pc,name):
    return ZONE.replace('zone_',name+'zone_')+f'{pc&~511:08x}() {{ hot_{pc:08x}(); }}\n'


REGIONS=HEAD+''.join(helper(p,'') for p in PCS)+''.join(zone(p,'') for p in PCS)
ACTIVE=HEAD+''.join(helper(p,n)+zone(p,n) for p,n in zip(PCS,NAMES) if n)
ROUTER=START+'...) {\n'+''.join(f'return {n}zone_{p&~511:08x}();\n' for p,n in zip(PCS,NAMES))+'}\n'
DRIVER=HEAD+ARENA+'\nuint8_t *g_mem = arena;\n'+ROUTER+'extern "C" {\n'+RUN+'}\n'+ACTIVE


class Arena(unittest.TestCase):
    def test_all_active_helpers_preserved(self):
        both,trial=transform(DRIVER,REGIONS,PCS,True)
        one,other=transform(DRIVER,REGIONS,PCS,False)
        self.assertIn(DECL,both)
        self.assertIn(ROUTER,both)
        self.assertIn(RUN+'uint32_t run_prefix(',both)
        self.assertNotIn(FIXED,both)
        self.assertIsNone(other)
        self.assertNotIn('run_prefix',one)
        self.assertNotIn(START,one)
        self.assertIn(trial.replace(FIXED,'#include "x86.h"'),one)
        for code in [one,trial]:
            self.assertEqual(code.count(FIXED),1)
            self.assertEqual(code.count(HEADER),4)
            for p,n in zip(PCS,NAMES):
                self.assertIn(helper(p,n),code)
                self.assertIn(zone(p,'arena_'),code)

    def test_missing_or_duplicate_body_rejected(self):
        for changed in (DRIVER.replace(helper(PCS[1],'stack_'),''),DRIVER+helper(PCS[2],''),
                        DRIVER.replace('return zone_','return stack_zone_'),DRIVER.replace(ARENA,'')):
            with self.assertRaises(ValueError):
                transform(changed,REGIONS,PCS,True)

    def test_addresses_are_wrapped_as_integers(self):
        raw='RECOMP_GUEST_BASE[a]\n'*2+'RECOMP_GUEST_BASE + a\n'*21
        result=accessors(raw)
        self.assertEqual(result.count('uintptr_t(RECOMP_GUEST_BASE)+a'),23)
        self.assertEqual(result.count('*reinterpret_cast'),2)
        self.assertNotIn('RECOMP_GUEST_BASE + a',result)
        with self.assertRaises(ValueError):
            accessors(raw+'RECOMP_GUEST_BASE[a]')
