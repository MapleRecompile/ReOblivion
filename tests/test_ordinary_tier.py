import unittest
from tools.perf.ordinary_tier import screen


class OrdinaryTier(unittest.TestCase):
    def test_excludes_hot_held_only_calls_and_cross_group_targets(self):
        rows={}
        counts=[]
        # Only the first source links to a selected entry in the same group.
        for i,(offset,kind,target) in enumerate([
            (0,'branch',4),(4,'call',0),(8,'jump',512),(12,'jump',16),
            (16,'jump',0),(20,'jump',24),(24,'jump',0),(512,'return',None)
        ]):
            pc=0x401000+offset
            counts.append([pc,int(offset!=16),i+1])
            rows[pc]=dict(entry=f'fn_{pc:08x}',exit=kind,
                          targets=[] if target is None else [hex(0x1000+target)])
        windows=[dict(start=t,end=t+15000,frames=128,skipped=0,entries=300,samples=n)
                 for t,n in ((5000,7),(35000,36))]
        record=dict(period=512,threshold=80000,windows=windows,counts=counts)
        hot={0x401018}
        result=screen(record,hot,rows,1)
        self.assertEqual(result,dict(minimum=1,blocks=6,groups=2,maxGroup=5,coldHeld=29,
                                     held=24,linkEligible=1,estimatedBlocksPerFrame=96,
                                     nsForTwoMs=20833.33))
        for invalid in (0,False,2):
            with self.assertRaises(ValueError):
                screen(record,hot,rows,invalid)
        rows[0x401000]['entry']='wrong'
        with self.assertRaisesRegex(ValueError,'cold body'):
            screen(record,hot,rows,1)
