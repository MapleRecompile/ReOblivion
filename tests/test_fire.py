from copy import deepcopy
import unittest

from tools.trace_fire import crossing


class FireDetour(unittest.TestCase):
    def test_every_frame_matters_even_after_reaching_the_final_point(self):
        path=[[11,2100,1400,-290],[225,2400,1400,-290],[65,3100,1400,-290]]
        rows=[dict(n=n,x=2100+min(1000,2*(n-100)),y=1400,z=-290,id=0x380bd,
                   hud=True,cg=30,mq=82,dead=0,fire=0,rolling=0) for n in range(100,1051)]
        leg=dict(keys=[[100,True],[600,False]],polls=500,trail=rows,
                 reached=[dict(n=250,node=225),dict(n=600,node=65)])
        self.assertEqual(crossing(leg,path)['samples'],951)
        for change in [dict(fire=1),dict(rolling=1),dict(dead=1),dict(hud=False),
                       dict(n=317),dict(x=2536,y=1664)]:
            altered=deepcopy(leg)
            altered['trail'][218].update(change)
            with self.subTest(change=change),self.assertRaises(ValueError):
                crossing(altered,path)
        for change in [dict(polls=499),dict(reached=leg['reached'][:1]),dict(keys=[[100,True]])]:
            with self.subTest(change=change),self.assertRaises(ValueError):
                crossing(dict(leg,**change),path)
