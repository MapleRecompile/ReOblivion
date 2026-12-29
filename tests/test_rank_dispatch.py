import json
import unittest
from unittest.mock import patch

from tools.build_client import region_router, sha
from tools.perf import rank_dispatch as trial


class RankDispatch(unittest.TestCase):
    def test_train_only_with_ties_and_unseen_zones(self):
        pcs={0x400000,0x400200,0x400201,0x400400,0x400600,0x400800}
        edges={'return':[(1,0,500,900),(2,0x400000,0,100),(2,0x400400,5,1)],
               'indirect-call':[(3,0x400200,3,4),(4,0x400201,2,3),(5,0x400800,6,0)]}
        order,stats=trial.rank(pcs,edges)
        self.assertEqual(order,[8196,8193,8194,8192,8195])
        self.assertEqual(stats['heldKnown'],108)
        for target,a,b in [(0x400202,1,0),(0x400200,-1,1),(0x400400,0,-1)]:
            with self.assertRaises(ValueError):
                trial.rank(pcs,{'return':[(1,target,a,b)]})

    def test_profile_and_holdout(self):
        self.assertEqual(sha(trial.PROFILE),trial.DIGEST)
        groups=json.loads(trial.PROFILE.read_bytes())['edges']
        known={pc for group in groups.values() for _,pc,_,_ in group if pc}
        order,stats=trial.rank(known,groups)
        self.assertEqual([z<<9 for z in order[:3]],[0x6dfe00,0x6d8000,0x6d6400])
        self.assertEqual(stats['heldKnown'],294476)
        self.assertEqual(stats['heldFirst128'],260622)
        with patch.object(trial,'DIGEST','changed'),self.assertRaisesRegex(ValueError,'profile'):
            trial.rewrite(None,True)

    def setUp(self):
        self.order=[8198,8193,8192,8196,8195]
        raw=region_router([z<<9 for z in self.order],indexed=True,front=True,wide=True)
        active=raw[raw.index(trial.ROUTER):].replace('bool region(','bool calls_region(')
        for address,tag in [('00400000','prefix'),('00400200','stack'),
                            ('00400600','arena'),('00400800','pair')]:
            active=active.replace('return zone_'+address,'return '+tag+'_zone_'+address)
        self.before=raw
        self.after='extern "C" {\n'+trial.cold_spike.CALL+'\n}\n'
        self.driver=self.before+active+self.after

    def test_single_switch_exact_targets_and_holes(self):
        out=trial.transform(self.driver,self.order)
        self.assertTrue(out.startswith(self.before) and out.endswith(self.after))
        active=out[len(self.before):-len(self.after)]
        self.assertIn('ids[]={3,2,0,5,4,0,1};',active)
        self.assertEqual(active.count('switch('),1)
        names=['zone_00400c00','stack_zone_00400200','prefix_zone_00400000',
               'pair_zone_00400800','arena_zone_00400600']
        for index,name in enumerate(names,1):
            self.assertIn(f'case {index}u: return {name}(c,va,left,prev);',active)
        self.assertEqual(trial.transform(out,sorted(self.order)),self.driver)

    def test_invalid_order_or_router(self):
        for order in [self.order[:-1],self.order*2,[],self.order+[8194]]:
            with self.assertRaises(ValueError):
                trial.transform(self.driver,order)
        for old,new in [('1,2,0,3,4,0,5','1,2,3,0,4,0,5'),('1,2,0,3','1,2,6,3'),
                        ('case 2u','case 1u'),('va>>9','va>>8'),('i>=','i>'),
                        ('default: return false','default: return true'),
                        ('arena_zone_00400600','arena_zone_00400601')]:
            bad=self.before+self.driver[len(self.before):].replace(old,new)
            with self.subTest(old=old),self.assertRaises(ValueError):
                trial.transform(bad,self.order)
