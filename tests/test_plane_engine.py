import unittest

from tools.perf import plane_engine as engine


class PlaneEngine(unittest.TestCase):
    def setUp(self):
        self.driver=('return stack_zone_00708800(c,va,left,prev);\n'+engine.ZONE+'...) {\n'+
                     engine.LABEL+'        hot_007088f0(c);\n'+engine.MERGE+
                     '        if (!left || reob_fault) return true;\n'
                     '        if (pass) { --left; goto L_00708964; }\n'
                     '        if (reject) { --left; goto L_0070896c; }\n}\n')

    def test_preserve_both_exits_and_head_charge(self):
        result=engine.transform(self.driver,'kernel')
        self.assertEqual(result.count('plane_scan(c,left,prev)'),1)
        self.assertEqual(result.count('++plane_hits;'),1)
        self.assertIn(engine.LABEL+engine.SCAN+'        hot_007088f0(c);',result)
        self.assertIn(engine.MERGE+'    plane_done:\n        if (!left || reob_fault)',result)
        self.assertEqual(result.replace(engine.SCAN,'').replace('    plane_done:\n','')
                         .replace(engine.CONTROL+'kernel\n',''),self.driver)

    def test_refuse_unknown_routes(self):
        for marker in [engine.ZONE,engine.LABEL,engine.MERGE,'goto L_0070896c;',
                       'goto L_00708964;','if (!left || reob_fault)','return stack_zone_00708800']:
            with self.subTest(marker=marker),self.assertRaisesRegex(ValueError,'unexpected clipping'):
                engine.transform(self.driver.replace(marker,''),'kernel')

    def test_link_only_controls_in_the_final_object(self):
        code=engine.transform(self.driver,'kernel')
        driver,final=engine.late_controls(code,'scan_pairs() {}\n')
        for field in ('bool plane_enabled;', 'unsigned plane_hits;'):
            self.assertIn('extern '+field,driver)
            self.assertIn('\n'+field,final)
        self.assertIn(engine.SCAN,driver)
        self.assertNotIn('plane_select(',driver)
        self.assertNotIn('plane_count(',driver)
        self.assertGreater(final.index('plane_select('),final.index('scan_pairs('))
        self.assertEqual(final.count('plane_count('),1)
        with self.assertRaisesRegex(ValueError,'controls'):
            engine.late_controls(driver,final)
