import unittest

from tests.test_long_frames import fixture
from tools.perf.graphics_waits import analyze


class GraphicsWaits(unittest.TestCase):
    def test_separate_wakes_and_checkpoint_costs(self):
        sample=fixture([[(1,80000,0,0)],[(1,100000,0,0),(32,41000,3000,0)]])
        sample['resolution']='1920x1080'
        first,last=sample['soak'][1:]
        first['boundary']=dict(firstMs=80,setupMs=20,readbackMs=0,progressMs=18)
        last['boundary']=dict(firstMs=100,setupMs=50,readbackMs=30,progressMs=20)
        def site(i,symbol,us):
            return dict(index=i,thread=1,symbol=symbol,site=123,reason='io',count=1,
                        totalUs=us,maxUs=us,frame=72)
        last['demand']['wakes']=dict(sites=[site(0,'@com!IDirect3DDevice9#32.GetRenderTargetData',1000),
                                             site(1,'kernel32.dll!ReadFile',2000)])
        result=analyze([sample])
        self.assertEqual(result['graphicsWakeUsPerFrame'],1000/80)
        stats=result['boundary']
        self.assertEqual(stats['windows'],1)
        self.assertEqual(stats['withoutReadback'],dict(medianMs=70,over50=1))
        self.assertEqual(stats['withoutSetup'],dict(medianMs=50,over50=0))
        self.assertEqual(stats['withoutReadbackFps'],40000/(last['timing']['ms']-30))
        first['boundary']['readbackMs']=1
        with self.assertRaisesRegex(ValueError,'initial checkpoint'):
            analyze([sample])

    def test_missing_details_are_not_zero_measurements(self):
        sample=fixture([[]])
        sample['resolution']='1920x1080'
        self.assertNotIn('boundary',analyze([sample]))
        sample['resolution']='1280x720'
        with self.assertRaisesRegex(ValueError,'1080p'):
            analyze([sample])
