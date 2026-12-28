import unittest

from tools.perf.lookup_batch_pair import insert


class LookupBatchPair(unittest.TestCase):
    def test_charge_head_and_epilogue_once(self):
        zone='    L_006d8100:\n        --left; goto L_006d813b;\n    L_006d813b:\n'
        code=insert(zone,0x6d8100,0x6d813b,'false')
        self.assertIn('unsigned remaining=left+1;',code)
        self.assertIn('if (!left) return true;\n                --left;\n                goto L_006d813b;',code)
        self.assertTrue(code.endswith(zone.split('\n',1)[1]))
        for changed in (zone+zone,zone.replace('--left; ',''),zone.replace('    L_006d813b:','')):
            with self.assertRaises(ValueError):
                insert(changed,0x6d8100,0x6d813b,'false')
