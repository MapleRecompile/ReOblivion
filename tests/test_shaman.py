import unittest
from copy import deepcopy

from tools.trace_gear_restore import shaman_summary


def sample():
    rows=[dict(n=650,dead=0,corpse=2,kills=2,stages=[28],menus=[1004]),
          dict(n=730,dead=0,corpse=2,kills=2,stages=[28,52],menus=[1004]),
          dict(n=950,dead=2,corpse=2,kills=3,stages=[28,52],menus=[1004])]
    loot=dict(button=32,probe=dict(direction=1,actor='0x15985a'),click=1130,
              changes=[dict(n=1101,count=0,source=1,menus=[1008]),
                       dict(n=1134,count=1,source=0,menus=[1008]),
                       dict(n=1155,count=1,source=0,menus=[1004])])
    route=dict(prompt=dict(n=700,active='0x1e723',callback=0,arg=0),clicks=[[720,320,298]],
               closed=730,button=1,payloadMatches=True,ready=738,changes=rows,
               keys=[[750,True],[900,False],[1170,True],[1200,False]],polls=180,attacks=[913,938],
               aim=dict(target='0x15985a',range=130),activate=1100,container=1101,loot=loot,leave=1155,
               door=dict(n=1200,x=2120,y=2945,z=-859,ref='0x248b2',range=120))
    audio=[]
    for n,frames,active,peak in [(1100,32594,30232,23197),(1132,43705,42911,30512)]:
        audio.extend([dict(type='play',n=n,id=n,loop=False,volume=-800,frames=frames,
                           active=active,peak=peak,channels=1,bits=16,rate=44100,offset=0),
                      dict(type='dispose',n=n+36,id=n,remainingFrames=0)])
    return dict(shaman=route,playerResult=dict(gate=dict(audio=audio)))


class Shaman(unittest.TestCase):
    def test_corridor_requires_confirmed_prompt_kill_key_transfer_door_and_audio(self):
        valid=sample()
        def verify(b):
            return shaman_summary(b,dict(stage52=700))
        self.assertEqual(verify(valid)['loot']['key'],'0x00159826')
        for path,bad in [(('prompt','active'),1),(('prompt','callback'),99),(('button',),2),
                         (('changes',2,'dead'),1),(('changes',2,'kills'),2),
                         (('polls',),182),(('attacks',0),722),(('aim','target'),0x26be1),
                         (('loot','changes',0,'count'),1),(('loot','changes',2,'count'),0),
                         (('loot','probe','actor'),0x26be1),(('door','n'),1110),
                         (('door','ref'),0x25041),(('door','x'),1740)]:
            altered=deepcopy(valid)
            row=altered['shaman']
            for part in path[:-1]:
                row=row[part]
            row[path[-1]]=bad
            with self.subTest(path=path),self.assertRaises(ValueError):
                verify(altered)
        valid['playerResult']['gate']['audio'][-1]['remainingFrames']=1
        with self.assertRaises(ValueError):
            verify(valid)

    def test_wandering_rat_requires_no_attack_or_kill_and_stays_out_of_reach(self):
        valid=sample()
        route=valid['shaman']
        route['attacks']=[]
        route['trail']=[dict(n=850,x=1400,y=3030,z=-870,rat=[1850,2700,-870])]
        route['changes'][-1].update(dead=0,kills=2)
        self.assertIsNone(shaman_summary(valid,dict(stage52=700))['dead'])
        route['trail'][0]['rat']=[1400,3040,-870]
        with self.assertRaises(ValueError):
            shaman_summary(valid,dict(stage52=700))

    def test_death_animation_can_end_after_loot_but_kill_must_precede_activation(self):
        build=sample()
        rows=build['shaman']['changes']
        rows.insert(-1,dict(rows[-1],dead=1))
        rows[-1]['n']=1175
        self.assertEqual(shaman_summary(build,dict(stage52=700))['dead'],1175)
        for key,value in [('n',1100),('kills',2)]:
            altered=deepcopy(build)
            altered['shaman']['changes'][-2][key]=value
            with self.assertRaises(ValueError):
                shaman_summary(altered,dict(stage52=700))
        rows[-1]['n']=1201
        with self.assertRaises(ValueError):
            shaman_summary(build,dict(stage52=700))

    def test_rat_may_reach_the_player_before_the_first_step(self):
        b=sample()
        route=b['shaman']
        route['attacks']=[745,913,938]
        nearby=dict(n=740,x=1,y=2,z=3,rat=[60,0,0])
        route['trail']=[nearby]
        self.assertEqual(shaman_summary(b,dict(stage52=700))['dead'],950)
        for point in [dict(nearby,n=739),dict(nearby,rat=[1000,0,0])]:
            route['trail']=[point]
            with self.assertRaisesRegex(ValueError,'close encounter'):
                shaman_summary(b,dict(stage52=700))
