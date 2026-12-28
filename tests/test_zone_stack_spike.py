import unittest

from tools.perf.zone_dot import HEADER
from tools.perf.zone_spike import limits, router
from tools.perf.zone_stack_spike import SPIKE, helpers, merge


A,B,C,D,E=0x401010,0x401030,0x401210,0x401410,0x403110
HOT=(A,C,D)
ADDED=(B,E)
NAMES={D&~511:'pair_'}
BEFORE=router(HOT,NAMES,'trial_region')
AFTER=router((*HOT,*ADDED),{**NAMES,A&~511:'spike_',E&~511:'spike_'},'spike_region')
HEAD='// checked headers\n'
RUN='uint32_t run(uint32_t budget) {\n    return '+limits(HOT)+' && stack_region(&cpu,target,budget,previous);\n}\n'


def helper(pc,guard=False):
    return HEADER+f'{pc:08x}(X86* c) {{\n    '+('guarded' if guard else 'regular')+'(c);\n}\n'


STACK=BEFORE.replace('trial_region(','stack_region(').replace('return zone_','return stack_zone_')
DRIVER=STACK+'extern "C" {\n'+RUN+'}\n'+HEAD+helper(A,True)+helper(C,True)
PREFIX=HEAD+helper(A)+helper(B)+helper(E)+SPIKE+'00401000(...);\n'+SPIKE+'00403000(...);\n'


class StackSpike(unittest.TestCase):
    def test_standalone_has_one_kernel_and_reuses_guarded_helpers(self):
        driver,extra,count=merge(DRIVER,HOT,ADDED,BEFORE,AFTER,PREFIX,False)
        self.assertIsNone(extra)
        self.assertEqual(count,1)
        self.assertEqual(driver.count(HEAD),1)
        self.assertEqual(driver.count(helper(A,True)),1)
        self.assertNotIn(helper(A),driver)
        self.assertIn(helper(B)+helper(E),driver)
        self.assertNotIn('run_prefix',driver)
        self.assertNotIn('stack_region(',driver)
        self.assertIn(limits((*HOT,*ADDED)),driver)
        self.assertIn('return stack_zone_00401200(',driver)
        self.assertIn('return pair_zone_00401400(',driver)
        self.assertEqual(driver.count('return spike_zone_'),2)

    def test_pair_retains_original_and_copies_identical_stack_body(self):
        driver,extra,count=merge(DRIVER,HOT,ADDED,BEFORE,AFTER,PREFIX,True)
        self.assertEqual(count,1)
        self.assertEqual(extra,PREFIX.replace(helper(A),helper(A,True)))
        self.assertIn(STACK,driver)
        self.assertIn(RUN+'uint32_t run_prefix(',driver)
        self.assertEqual(driver.count('return stack_zone_00401200('),2)
        self.assertEqual(driver.count('return pair_zone_00401400('),2)
        self.assertEqual(driver.count('return stack_zone_00401000('),1)

    def test_no_unexpected_helper_or_kernel_changes(self):
        for raw in (DRIVER.replace(HEAD,''),DRIVER+helper(A),DRIVER+helper(B),
                    DRIVER.replace(helper(A,True),''),DRIVER.replace(limits(HOT),'true'),
                    DRIVER.replace('stack_region(&cpu','other_region(&cpu')):
            with self.assertRaises(ValueError):
                merge(raw,HOT,ADDED,BEFORE,AFTER,PREFIX,True)
        for p in (PREFIX.replace(helper(A),''),PREFIX.replace(helper(A),helper(A)*2)):
            with self.assertRaises(ValueError):
                helpers(DRIVER,p,{A},False)
