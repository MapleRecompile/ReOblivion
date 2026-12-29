import unittest

from tools.perf import constant_chain as engine


class ConstantChain(unittest.TestCase):
    def setUp(self):
        self.driver=('return stack_zone_00933a00(c,va,left,prev);\n'+engine.ZONE+'...) {\n'+
            ''.join(f'    L_{pc}:\n        hot_{pc}(c);\n        prev={int(pc,16):#x}u;\n'
                    for pc in (*engine.HEADS,*engine.DESTS))+'}\n')

    def test_only_insert_before_the_two_returns(self):
        result=engine.transform(self.driver,'kernel')
        self.assertEqual(result.count(engine.FAST),2)
        for pc in engine.HEADS:
            self.assertIn(f'    L_{pc}:\n'+engine.FAST+f'        hot_{pc}(c);',result)
        self.assertEqual(result.replace(engine.DECL+'kernel\n','').replace(engine.FAST,''),self.driver)
        self.assertIn('prev=0x933abcu;\n                goto L_00933ac4;',engine.FAST)
        self.assertIn('prev=0x933af3u;\n            goto L_00933af8;',engine.FAST)
        self.assertNotIn('--left',engine.FAST)

    def test_pin_inline_to_the_expected_function(self):
        kernel='static inline bool constant_chain(X86* c, uint32_t& left) { return false; }'
        self.assertEqual(engine.inline_kernel(kernel),'__attribute__((always_inline)) '+kernel)
        for invalid in [kernel+kernel,'static bool stale() {}']:
            with self.assertRaisesRegex(ValueError,'signature'):
                engine.inline_kernel(invalid)

    def test_fixed_has_no_controls_or_counters(self):
        result=engine.transform(self.driver,'kernel',False)
        self.assertNotIn('chain_enabled',result)
        self.assertNotIn('chain_hits',result)
        self.assertEqual(result.count('if (constant_chain(c,left))'),2)

    def test_reject_ambiguous_sites_and_changed_calls(self):
        for marker in [engine.ZONE,'return stack_zone_00933a00','hot_00933ae5','hot_00933b19',
                       'hot_00933ac4','prev=0x933af8u;']:
            with self.subTest(marker=marker),self.assertRaisesRegex(ValueError,'unexpected chain'):
                engine.transform(self.driver.replace(marker,''),'kernel')
        with self.assertRaisesRegex(ValueError,'unexpected chain'):
            engine.transform(engine.transform(self.driver,'kernel'),'kernel')
