import unittest
from copy import deepcopy

from tools.trace_ambush import movement, encounter, voices


def descent():
    nodes=[0,1,2,5,6,7,9,11,12,15,17,18,21,27,30,33,39,41,44,85,286,69,82,83]
    path=[[node,1650,4670,(-565 if i<=10 else -736 if i<14 else -674 if i<19 else -864)]
          for i,node in enumerate(nodes)]
    steps=[dict(n=100+i*30,node=node,x=x,y=y,z=z) for i,(node,x,y,z) in enumerate(path) if 0<i<=18]
    trail=[dict(n=n,x=1650,y=4670,z=-565 if n<430 else -736 if n<520 else -674 if n<690 else -864)
           for n in range(100,3301,10)]
    rows=[dict(n=n,id=0x22288,cg=cg,mq=82,playerState=0,kills=17,menus=[1004],
               dead=[a,b,0,0,0],x=1650,y=4670,z=-710)
          for n,cg,a,b in [(100,30,0,0),(412,32,0,0),(440,34,0,0),(490,34,1,0),
                            (520,34,2,1),(560,34,2,2),(681,40,2,2),(750,42,2,2)]]
    return dict(keys=[[102,True],[681,False]],polls=579,trail=trail,reached=steps,changes=rows),path


class Ambush(unittest.TestCase):
    def test_trigger_can_stop_steering_before_touchdown_but_cannot_replace_it(self):
        leg,path=descent()
        route=movement(leg,path)
        self.assertEqual(route['drops'][1]['land'],690)
        self.assertEqual(encounter(leg,route)['escortSurvivors'],3)
        for key,value in [('polls',578),('reached',leg['reached'][:-1]),
                          ('trail',[dict(p,z=-674) for p in leg['trail']])]:
            with self.subTest(key=key),self.assertRaises(ValueError):
                movement(dict(leg,**{key:value}),path)

    def test_reject_dead_guard_missing_death_or_skipped_ambush(self):
        leg,path=descent()
        route=movement(leg,path)
        for index,key,value in [(2,'cg',40),(4,'dead',[2,1,1,0,0]),(3,'dead',[0]*5),
                                (7,'kills',18),(5,'playerState',1),(1,'id',0x380bd)]:
            change=deepcopy(leg)
            change['changes'][index][key]=value
            with self.subTest(index=index),self.assertRaises(ValueError):
                encounter(change,route)

    def test_played_voice_must_be_audible_and_explicitly_stopped_before_early_release(self):
        play=dict(n=120,id=1,type='play',rate=44100,bits=16,channels=1,frames=11520,
                  volume=-50,active=10000,peak=25000,offset=0,loop=False)
        end=dict(n=140,id=1,type='ended',remainingFrames=0)
        stop=dict(n=155,id=2,type='stop',remainingFrames=550)
        drop=dict(n=155,id=2,type='dispose',remainingFrames=0)
        seq=[play,end,dict(play,n=150,id=2),stop,drop]
        self.assertEqual(voices(seq,100)[1]['remaining'],550)
        for bad in [seq[:-1],seq[:-2]+[stop|dict(type='dispose')],[play|dict(offset=3),end],
                    [play|dict(volume=-10000),end],[play|dict(active=0),end]]:
            with self.assertRaises(ValueError):
                voices(bad,100)
