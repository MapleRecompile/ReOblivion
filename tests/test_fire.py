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

    def test_log_activation_requires_crosshair_dust_and_completed_effects(self):
        from tools.trace_fire import log_summary
        changes=[dict(n=n,rolling=r,destroyed=bool(r),dust=d,run=a,dead=dead,kills=14)
                 for n,r,d,a,dead in [(100,0,0,0,[0,0]),(501,1,0,0,[0,0]),(511,1,2,0,[0,0]),
                                   (521,1,3,1,[0,0]),(530,1,3,1,[1,1]),(560,1,3,1,[2,2]),(610,2,3,1,[2,2])]]
        log=dict(down=500,up=502,space=[500,501],changes=changes,
                 aim=[dict(n=500,target=0x3b49e,range=124)],
                 positions=[dict(n=i,actors=[[i,0,0],[i,2,0]]) for i in (100,540)])
        leg=dict(logs=log,trail=changes,reached=[{}]*7+[dict(n=499),dict(n=698)])
        play=dict(type='play',id=1,n=504,loop=False,volume=-500,channels=1,offset=0,
                  rate=44100,bits=16,frames=253873,peak=32768,active=248221)
        audio=[play,dict(play,id=2,n=530,frames=43903,peak=32616,active=43863),
               dict(type='ended',id=2,n=550,remainingFrames=0),dict(type='ended',id=1,n=609,remainingFrames=0)]
        build=dict(fire=leg,playerResult=dict(gate=dict(audio=audio)))
        self.assertEqual(log_summary(build)['completedOneShots'],2)
        for obj,key,value in [(log,'space',[500]),(log['aim'][0],'target',0x51d72),(changes[2],'dust',0),
                              (changes[1],'destroyed',False),(audio[2],'remainingFrames',5),(changes[-1],'kills',15)]:
            old=obj[key]
            obj[key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                log_summary(build)
            obj[key]=old

    def test_chest_loops_match_every_paused_buffer(self):
        from tools.trace_fire import chest_loops
        play=dict(n=0,id=1,type='play',loop=True,volume=-500,rate=44100,channels=1,bits=16,
                  offset=100,frames=5000,active=4000,peak=31000,positionOrigin=dict(method='SetCurrentPosition'))
        audio=[play,dict(play,id=2),dict(n=12,id=1,type='stop'),dict(n=12,id=2,type='stop'),
               dict(play,n=35,offset=0),dict(play,id=2,n=35,offset=4200,volume=-10000)]
        self.assertEqual(chest_loops(audio,12,35),dict(paused=2,resumed=2,audible=1))
        prior=[dict(play,n=4110),dict(play,n=4300,id=3),dict(n=4400,id=3,type='dispose')]
        self.assertEqual(chest_loops(audio[1:],12,35,prior_audio=prior),
                         dict(paused=2,resumed=2,audible=1,carried=1))
        with self.assertRaises(ValueError):
            chest_loops(audio[1:4]+audio[5:],12,35,prior_audio=prior)
        for fields in [dict(id=3),dict(offset=5000),dict(active=5000),dict(n=36),dict(n=34),
                       dict(loop=False),dict(positionOrigin={})]:
            with self.subTest(fields=fields),self.assertRaises(ValueError):
                chest_loops(audio[:-1]+[dict(audio[-1],**fields)],12,35)

    def test_only_an_immediate_death_voice_can_interrupt_an_injury(self):
        from tools.trace_fire import death_replacement
        sound=dict(type='play',n=877,id=7,loop=False,frames=41803,active=41745,peak=32142)
        stop=dict(n=887,id=7,type='stop',remainingFrames=20208)
        release=dict(n=887,id=7,type='dispose')
        death=dict(sound,n=887,id=8,frames=50127,active=49365,peak=32768)
        fallen=[dict(dying=888)]
        def check():
            return death_replacement([sound,stop,release,death],0,stop,fallen)
        self.assertTrue(check())
        for obj,k,v in [(sound,'frames',41802),(stop,'type','dispose'),(release,'id',8),
                        (death,'id',7),(death,'n',889),(death,'peak',1250),(fallen[0],'dying',890)]:
            before=obj[k]
            obj[k]=v
            self.assertFalse(check())
            obj[k]=before

    def test_survivor_requires_melee_credit_and_its_own_complete_voice(self):
        from tools.trace_fire import chest_defense
        logs=dict(playerKills=15,survivors=['0x0003B518'])
        row=dict(cg=30,mq=82,playerState=0,stages=[76,80,82],menus=[1004],kills=15)
        changes=[dict(row,n=1631,dead=[0,2]),dict(row,n=1798,dead=[1,2],kills=16),
                 dict(row,n=1840,dead=[2,2],kills=16)]
        attack=dict(n=1782,id=0x3b518,range=99)
        leg=dict(chest=dict(closed=1631),guard=dict(changes=changes,notices=[],attacks=[attack]))
        audio=[dict(type='play',id=1,n=1797,loop=False,volume=-500,channels=1,offset=0,
                    rate=44100,bits=16,frames=43903,peak=32616,active=43863),
               dict(type='ended',id=1,n=1825,remainingFrames=0)]
        self.assertEqual(chest_defense(leg,audio,logs)['playerKills'],16)
        for obj,k,v in [(attack,'id',0x3b51a),(attack,'range',175),(changes[0],'dead',[0,0]),
                        (changes[-1],'kills',15),(audio[-1],'remainingFrames',20),(audio[0],'n',1850)]:
            before=obj[k]
            obj[k]=v
            with self.subTest(k=k),self.assertRaises(ValueError):
                chest_defense(leg,audio,logs)
            obj[k]=before
