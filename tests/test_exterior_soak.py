from copy import deepcopy
import unittest

from tools.accept_exterior import check, check_soak


class Soak(unittest.TestCase):
    def test_require_complete_windows_and_distinct_presented_frames(self):
        base=dict(cell=0x5e3d,stage=100,frame=0,position=[47000,82000,250],elapsedMs=0,
                  files=9,threads=2,switches=42,objects=100,received=65536,
                  gpu=dict(images=100,depth=200,buffers=10,total=310))
        images=[dict(frame=n,programs=700,visible=100,checked=640*480,returnPC=0x6d22f1,changed=20)
                for n in (599,600)]
        final=dict(base,frame=600,elapsedMs=30000,images=images,waitMs=1,yieldMs=12,
                   timing=dict(fps=20,intervals=600,ms=30000,longestMs=100))
        data=dict(soak=[base,final],clock=dict(seconds=218))
        rss={0:dict(rssKiB=1200000),1:dict(rssKiB=1200010)}
        check_soak(data,rss,30)
        self.assertEqual(final['rssKiB'],1200010)
        for key,value in [('cell',0x5e3e),('stage',99),('frame',601),('elapsedMs',29000),
                          ('position',[46800,82000,250]),('switches',0),('waitMs',29999),
                          ('gpu',dict(base['gpu'],images=101)),
                          ('images',[images[0],dict(images[1],changed=0)])]:
            with self.subTest(key=key),self.assertRaises(ValueError):
                check_soak(dict(data,soak=[base,dict(final,**{key:value})]),rss,30)
        with self.assertRaises(ValueError):
            check_soak(deepcopy(data),{0:rss[0]},30)
        with self.assertRaises(ValueError):
            check_soak(deepcopy(data),rss,60)

    def test_invalid_or_combined_routes_rejected_before_browser_launch(self):
        for options in [dict(soak=s) for s in (-30,1,59,1801,True)]+[dict(soak=60,cross=True),dict(soak=60,returns=1)]:
            with self.assertRaises(ValueError):
                check(None,None,None,**options)
