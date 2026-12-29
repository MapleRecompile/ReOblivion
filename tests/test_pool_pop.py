import shutil
import unittest

from tools.analyze.pe import ROOT
from tools.perf import pool_pop


class PoolPop(unittest.TestCase):
    def test_only_post_enter_dispatch_is_patched(self):
        call = pool_pop.CALL
        kernel = pool_pop.route_engine.KERNEL
        router = pool_pop.ROUTER+'calls_region(...) {\n    case 5u: '+call+'\n}\n'
        source = router+'extern "C" {\n'+kernel+'\n    return 0;\n}\n}\n'
        code = pool_pop.transform(source)
        self.assertEqual(code.count('route_runs+=route_enabled;'), 1)
        self.assertEqual(code.count(call), 1)
        self.assertIn(pool_pop.TRY+call, code)
        self.assertIn('va==0x401a67u && route_enabled', code)
        self.assertNotIn('0x401d11', code)
        for invalid in (source.replace(call, ''), source.replace(call, call*2),
                        source.replace(kernel, ''), code):
            with self.assertRaises(ValueError):
                pool_pop.transform(invalid)

    @unittest.skipUnless((ROOT/'generated/post/regions.cpp').is_file() and
                         shutil.which('em++') and shutil.which('node'),
                         'requires private post translation, emsdk and Node')
    def test_original_zones_against_fused_allocation(self):
        pool_pop.run()


if __name__ == '__main__':
    unittest.main()
