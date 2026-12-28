import unittest

from tools.build_client import region_router
from tools.perf.zone_split import ROUTER, SITE, generate, rank


class ZoneSplit(unittest.TestCase):
    pcs=(0x400002,0x400007,0x400404,0x400600,0x400800)
    order=[0x2003,0x2002,0x2004,0x2000]
    kernel='uint32_t run(uint32_t budget) {\n    while (budget--) {\n        '+SITE+';\n    }\n    return 0;\n}\n'

    def driver(self):
        raw=region_router(self.pcs,indexed=True,front=True,wide=True)
        router=raw[raw.index(ROUTER):].replace('bool region(','bool stack_region(')
        for offset,kind in [('400400','stack'),('400600','pair'),('400800','prefix')]:
            router=router.replace('return zone_00'+offset,'return '+kind+'_zone_00'+offset)
        return raw+router+'extern "C" {\n'+self.kernel+'}\n'

    def test_call_continuation_and_holdout(self):
        rows={0x400002:dict(exit='call',targets=['7','a']),
              0x400007:dict(exit='jump',targets=['400']),
              0x40000a:dict(exit='return',targets=[]),
              0x400400:dict(exit='branch',targets=['404','400']),
              0x400404:dict(exit='return',targets=[]),
              0x400600:dict(exit='return',targets=[])}
        counts=[[0x400007,100,5],[0x40000a,9,2],[0x400400,200,300],[0x400600,8,500]]
        order,stats=rank(rows,counts,1)
        self.assertEqual(order,[0x2000,0x2003,0x2002])
        self.assertEqual(stats['train'],dict(eligibleSamples=17,hotSamples=9))
        self.assertEqual(stats['held'],dict(eligibleSamples=502,hotSamples=2))

    def test_single_mapping_preserves_specializations(self):
        code,prefix=generate(self.driver(),self.pcs,self.order,2,False)
        self.assertEqual(prefix,'')
        self.assertIn('split_ids[5]={4,0,2,1,3}',code)
        self.assertNotIn('stack_region(',code)
        cold,hot=code.split(ROUTER+'split_region(')
        self.assertIn('noinline',cold)
        self.assertIn('if (i>=5u) return false;',hot)
        self.assertIn('case 0u: return false;',hot)
        self.assertIn('default: return split_rest(c,va,left,prev,id);',hot)
        for i,name in enumerate(['pair_zone_00400600','stack_zone_00400400',
                                 'prefix_zone_00400800','zone_00400000'],1):
            self.assertIn(f'case {i}u: return {name}(c,va,left,prev);',hot if i<=2 else cold)

    def test_paired_keeps_original_run_and_initializes_once_before_loop(self):
        code,prefix=generate(self.driver(),self.pcs,self.order,2,True)
        self.assertIn(self.kernel,code)
        self.assertIn('extern unsigned short split_ids[5];',code)
        self.assertIn('unsigned short split_ids[5];',prefix)
        self.assertIn('volatile unsigned short* out=split_ids;',prefix)
        self.assertNotIn('out[1]',prefix)
        for i,b in enumerate(self.order,1):
            self.assertIn(f'out[{b-0x2000}]={i};',prefix)
        trial=code.split('uint32_t run_prefix(')[1]
        self.assertIn('if (budget && !split_ids[0]) fill_split();\n    while (budget--)',trial)
        self.assertNotIn(SITE,trial)

    def test_bad_table_rank_or_cutoff(self):
        source=self.driver()
        for driver,order,hot in [(source.replace('return pair_zone_00400600','return zone_00400800'),
                                  self.order,2),(source,self.order[:-1]+self.order[:1],2),
                                 (source,self.order,0),(source,self.order,4)]:
            with self.assertRaises(ValueError):
                generate(driver,self.pcs,order,hot,True)
