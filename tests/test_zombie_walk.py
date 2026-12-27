import unittest
from copy import deepcopy

from tools.trace_dungeon_restore import hall_summary, ramp_summary, zombie_summary


def sample():
    points=[(1080,340,130),(1110,760,125),(1115,1320,-40),(1110,1840,-70),(1030,2160,-60),
            (475,2176,-80),(-155,2176,-70),(-160,2560,-122),(-160,3060,-260)]
    reached=[dict(n=710+i*100,x=x,y=y,z=z) for i,(x,y,z) in enumerate(points)]
    # The runner has fled and the zombie alone has died. A creature kill
    # statistic by itself cannot prove or disprove a zombie death.
    rows=[dict(n=n,dead=[dead,0,0,0,0,0,0],kills=3,cg=30,playerState=0)
          for n,dead in ((651,0),(1100,1),(1150,2))]
    trail=[dict(n=1050,target='0x491fc'),dict(n=2200,target=0,x=-160,y=3060,z=-260)]
    strikes=[dict(n=n,id='0x491fc',range=120) for n in (1030,1060,1080)]
    route=dict(keys=[[660,True],[1010,False],[1101,True],[1510,False]],polls=759,
               changes=rows,attacks=strikes,trail=trail,reached=reached)
    sound=dict(type='play',n=1099,id=1,offset=0,frames=64640,active=62145,peak=31631,
               loop=False,volume=-400,rate=44100,bits=16,channels=1)
    end=dict(type='ended',n=1140,id=1,remainingFrames=0)
    return dict(zombie=route,playerResult=dict(gate=dict(audio=[sound,end])))


class ZombieWalk(unittest.TestCase):
    def test_ramp_requires_movement_target_and_observed_death(self):
        valid=sample()
        def verify(b):
            return ramp_summary(b,zombie_summary(b,dict(kills=3)))
        self.assertEqual(verify(valid)['arrival'],1510)
        for path,bad in [(('changes',0,'kills'),4),(('changes',2,'dead',0),1),
                         (('changes',2,'playerState'),1),(('polls',),758),(('attacks',0,'range'),300),
                         (('attacks',2,'n'),1100),(('trail',0,'target'),0),(('trail',1,'n'),2190),
                         (('trail',1,'x'),-500),(('reached',5,'x'),700),(('reached',8,'z'),-70),
                         (('reached',6,'n'),1150)]:
            altered=deepcopy(valid)
            row=altered['zombie']
            for k in path[:-1]:
                row=row[k]
            row[path[-1]]=bad
            with self.subTest(path=path),self.assertRaises(ValueError):
                verify(altered)

    def test_death_audio_checks_both_variants_and_rejects_injured_or_interrupted(self):
        b=sample()
        play,end=b['playerResult']['gate']['audio']
        play.update(frames=77440,active=74467,peak=31801)
        self.assertTrue(zombie_summary(b,dict(kills=3))['effect']['naturalEnd'])
        end.update(type='stop',remainingFrames=50)
        with self.assertRaisesRegex(ValueError,'interrupted'):
            zombie_summary(b,dict(kills=3))
        play.update(frames=77979,active=77899,peak=31630)
        with self.assertRaisesRegex(ValueError,'death sound'):
            zombie_summary(b,dict(kills=3))

    def test_hall_requires_corner_stairs_live_hud_and_separate_fight_evidence(self):
        b=sample()
        z=b['zombie']
        points=[(-160,3490),(-130,3990),(-180,4410),(-410,4540),(-783,4625),(-904,4696),
                (-1039,4761),(-1183,4737),(-1298,4776),(-1430,4793),(-1583,4805),(-1761,4803),
                (-1967,4669),(-2198,4680),(-2404,4458),(-2401,4225),(-2406,4024)]
        z['hall']=[dict(n=2300+i*75,x=x,y=y,z=-260 if i<11 else -389)
                   for i,(x,y) in enumerate(points)]
        z['trail'].append(dict(n=4200,target=0,x=-2406,y=4024,z=-388))
        z['keys']+=[[2202,True],[3500,False]]
        z['polls']+=1298
        for s in z['changes']:
            s.update(dead=s['dead']+[0]*3,menus=[1004])
        z['attacks'].append(dict(n=2415,id=0x38172,range=100))
        dead=[2,0,0,0,2,0,0,0,0,0]
        z['changes'].append(dict(n=2420,dead=dead,kills=4,cg=30,playerState=0,menus=[1004]))
        audio=b['playerResult']['gate']['audio']
        audio.extend([dict(audio[0],n=2419,id=2,frames=21445,active=20962,peak=32768),
                      dict(audio[1],n=2431,id=2)])
        def verify(build):
            fight=zombie_summary(build,dict(kills=3))
            ramp_summary(build,fight,True)
            self.assertEqual(fight['killsAfter'],3)
            return hall_summary(build)
        self.assertEqual(verify(b)['killDelta'],1)
        z.update(prompt=dict(n=3550,active=0x1e723,callback=0,arg=0,stages=[52,72]),
                 clicks=[[3570,320,298]],closed=3574,button=1,payloadMatches=True)
        z['changes']+=[dict(z['changes'][-1],n=n,menus=m,mq=72)
                       for n,m in ((3550,[1004,1011]),(3574,[1004]))]
        self.assertEqual(verify(b)['lowHealth']['closed'],3574)
        for path,bad in [(('hall',6,'y'),4584),(('hall',9,'z'),-390),(('hall',16,'z'),-260),
                         (('changes',-1,'menus'),[1004,1011]),(('changes',-1,'kills'),3),
                         (('attacks',-1,'id'),0x38173),(('trail',-1,'x'),-1900),
                         (('prompt','active'),0),(('closed',),3569),(('button',),2)]:
            altered=deepcopy(b)
            row=altered['zombie']
            for k in path[:-1]:
                row=row[k]
            row[path[-1]]=bad
            with self.subTest(path=path),self.assertRaises(ValueError):
                verify(altered)
        audio[-1]['remainingFrames']=77
        with self.assertRaisesRegex(ValueError,'interrupted'):
            verify(b)
