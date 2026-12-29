import unittest

from tools.perf.driver_coverage import exposure,profiles


class DriverCoverage(unittest.TestCase):
    def test_weight_changes_by_address_in_each_window(self):
        rates=profiles()
        pcs={row[0] for rate in rates for row in rate['zones']}
        name=lambda p:f'arena_zone_{p:08x}'
        old={name(p):b'bb' for p in pcs}
        first,second=rates[0]['zones'][:2]
        new={**old,name(first[0]):b'cc',name(second[0]):b'a','run':b'ignored'}
        data=exposure(old,new,rates)
        self.assertEqual((data['changed'],data['resized']),(2,1))
        for i,window in enumerate(data['windows']):
            counts={p:n[i%2] for p,*n in rates[i//2]['zones']}
            self.assertEqual(window['resized'],counts.get(second[0],0))
            self.assertEqual(window['changed'],counts.get(first[0],0)+window['resized'])

    def test_reject_ambiguous_or_mismatched_inventory(self):
        old={'zone_00400000':b'a'}
        with self.assertRaisesRegex(ValueError,'ambiguous'):
            exposure(old,{**old,'prefix_zone_00400000':b'b'},[])
        with self.assertRaisesRegex(ValueError,'inventory'):
            exposure(old,{'prefix_zone_00400000':b'a'},[])
        with self.assertRaisesRegex(ValueError,'unknown zones'):
            exposure(old,old,profiles())
