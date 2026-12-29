import shutil
import unittest

from tools.analyze.pe import ROOT
from tools.perf import compose_transform as compose


class ComposeTransform(unittest.TestCase):
    def test_only_transform_entry_can_consume_extra_budget(self):
        call = 'return stack_zone_00532400(c,va,left,prev);'
        original = (compose.ROUTER+'calls_region(...) {\n    '+call+'\n}\nextern "C" {\n'+
                    compose.KERNEL+'\n    return 0;\n}\n}\n')
        result = compose.transform(original)
        route = result.split(compose.ROUTER+'calls_region(', 1)[1]
        self.assertEqual(route.count(call), 1)
        indices = [route.index(item) for item in ('va==0x532410u && route_enabled',
                   '++compose_calls', 'compose_transform<GUEST_SIZE>', '++compose_count',
                   'return true;', call)]
        self.assertEqual(indices, sorted(indices))
        self.assertEqual(result.count('route_runs+=route_enabled;'), 1)
        fixed = compose.transform(original, fixed=True)
        self.assertIn('va==0x532410u && compose_transform<GUEST_SIZE>(c,left,prev)', fixed)
        self.assertEqual(fixed.count(call), 1)
        for marker in ('route_enabled', 'route_runs', 'compose_calls', 'compose_count', 'route_select'):
            self.assertNotIn(marker, fixed)
        with self.assertRaises(ValueError):
            compose.transform(fixed, fixed=True)
        with self.assertRaises(ValueError):
            compose.transform(result)
        with self.assertRaises(ValueError):
            compose.transform(original.replace('00532400', '00532800'))

    @unittest.skipUnless((ROOT/'generated/post/regions.cpp').exists() and
                         shutil.which('em++') and shutil.which('node'),
                         'requires the private post translation, emsdk and Node')
    def test_five_blocks_against_generated_wasm(self):
        compose.run()


if __name__ == '__main__':
    unittest.main()
