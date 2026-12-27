import unittest
from copy import deepcopy

from tools.trace_sanctum import checkpoint, encounter, movement, route_audio, transition


def approach():
    changes=[]
    for n,cg,party,group in [
            (100,50,[0]*3,[2,0,0,5,5,5]),(300,50,[0]*3,[2,1,1,5,5,5]),
            (350,50,[0]*3,[2,2,2,0,0,0]),(800,50,[0]*3,[2,2,2,1,1,1]),
            (840,50,[0]*3,[2]*6),(1000,52,[0]*3,[2]*6),(1001,54,[0]*3,[2]*6),
            (1100,54,[None]*3,[2]*6)]:
        changes.append(dict(n=n,x=768,y=6600,z=-1184,id=0x22288,cg=cg,mq=82,kills=17,playerState=0,menus=[1004],dead=party+group))
    path=[[71,768,7000,-1184],[135,768,6900,-1184],[175,768,6800,-1184],[275,768,6403,-1184]]
    trail=[dict(n=n,x=768,y=6600,z=-1184,actors=[None,None,[800,6700,-1184]],target=0x226a2)
           for n in range(100,4201,10)]
    steps=[dict(n=n,node=i,x=x,y=y,z=z) for n,(i,x,y,z) in zip((250,600,1300),path[1:])]
    return dict(changes=changes,trail=trail,reached=steps,keys=[[102,True],[1300,False]],polls=1198),path


def entered():
    leg,_=approach()
    leg['door']=dict(down=1302,up=1304,id=0x226a2,cg=54,space=[1302],x=768,y=6403,z=-1184,range=100)
    leg.update(firstFog=1330,fogClears=48)
    for n,id,cg,menus in [(1305,0x22288,54,[1007]),(1320,0x22282,56,[1007]),(1340,0x22282,58,[1004])]:
        leg['changes'].append(dict(n=n,id=id,cg=cg,mq=82,menus=menus,kills=17,playerState=0,dead=[0]*3,
                                   x=2812,y=7464,z=-1184))
    for r in leg['trail']:
        if r['n']>=1340:
            r.update(id=0x22282,back=0x1cb91,escort=[0x32a16,0x32a17,0x32a18],x=2812,y=7464,z=-1186)
    return leg


class Sanctum(unittest.TestCase):
    def test_every_waypoint_and_poll_is_required(self):
        leg,path=approach()
        self.assertEqual(movement(leg,path)['arrival'],1300)
        for key,value in [('polls',1197),('trail',leg['trail'][:-1]),('reached',leg['reached'][1:])]:
            with self.subTest(key=key),self.assertRaises(ValueError):
                movement(dict(leg,**{key:value}),path)

    def test_escort_requires_proximity_and_survival_through_both_fights(self):
        leg,_=approach()
        self.assertEqual(encounter(leg)['stages'][54],1001)
        for i,field,v in [(2,'dead',[None,0,0]+[2]*6),(3,'dead',[0]*3+[2]*6),
                          (4,'playerState',1),(5,'kills',18),(7,'cg',52)]:
            case=deepcopy(leg)
            case['changes'][i][field]=v
            with self.subTest(i=i),self.assertRaises(ValueError):
                encounter(case)
        leg['changes'][6]['emperor']=[1800,6700,-1184]
        with self.assertRaisesRegex(ValueError,'out of reach'):
            encounter(leg)

    def test_regroup_does_not_require_killing_the_rear_pair(self):
        leg,_=approach()
        for r in leg['changes'][2:]:
            r['dead'][-2:]=[0,0]
        result=encounter(leg)
        self.assertIsNone(result['assassins'][-1]['dead'])
        self.assertEqual(result['assassins'][-1]['final'],0)

    def test_shared_fog_does_not_prove_door_travel(self):
        leg=entered()
        self.assertEqual(transition(leg)['hud'],1340)
        for prop,value in [('id',0x22288),('back',0x2485c),('escort',[0x32a16,0,0x32a18]),('x',768)]:
            case=deepcopy(leg)
            case['trail'][-1][prop]=value
            with self.subTest(prop=prop),self.assertRaises(ValueError):
                transition(case)
        leg['door']['space']=[]
        with self.assertRaisesRegex(ValueError,'activation'):
            transition(leg)

    def test_minimum_volume_must_be_explicitly_cancelled_and_never_counts_as_heard(self):
        play=dict(n=103,type='play',id=1,volume=-10000,channels=1,loop=False,bits=16,offset=0,
                  rate=44100,frames=11520,active=11400,peak=30800)
        stop=dict(n=104,id=1,type='stop',remainingFrames=10240)
        release=dict(n=104,id=1,type='dispose',remainingFrames=0)
        speech=[dict(play,n=120,id=2,volume=-150),dict(n=130,id=2,type='ended',remainingFrames=0)]
        audio=route_audio([play,stop,release]+speech)
        self.assertEqual((audio['count'],audio['naturalEnds'],len(audio['cancelledAtMinimumGain'])),(1,1,1))
        for events in [[play],[play,stop],[play,dict(stop,n=108),dict(release,n=108)]]:
            with self.assertRaisesRegex(ValueError,'muted voice'):
                route_audio(events+speech)

    def test_tenth_save_keeps_the_birthsign_gear_and_task_history(self):
        expected=dict(items=[dict(id=0x9310,count=3)],stages=[76,80,82])
        pos=[2812,7464,-1186]
        rows=[dict(n=n,id=0x22282,back=0x1cb91,sign=0x1fd91,cg=68,mq=82,kills=17,menus=[1004],
                   player=pos,**expected) for n in [4205,4250,4350]]
        b=dict(sanctum=dict(changes=[dict(cg=68)],save=dict(down=4205,up=4207,samples=rows)),
               passage=dict(samples=[expected]),saveStats=dict(writers=0),
               slots=[dict(quick=True,bytes=711999),dict(quick=False,bytes=697000)])
        arrival=dict(finalPosition=pos)
        self.assertEqual(checkpoint(b,arrival)['bytes'],711999)
        for k,v in [('back',0x2485c),('id',0x22288),('sign',0),('items',[]),('stages',[82]),
                    ('cg',54),('player',[1555,5051,-930]),('menus',[1004,1007])]:
            copy=deepcopy(b)
            copy['sanctum']['save']['samples'][1][k]=v
            with self.subTest(field=k),self.assertRaisesRegex(ValueError,'invalid Sanctum'):
                checkpoint(copy,arrival)
