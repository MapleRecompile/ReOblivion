from copy import deepcopy
import unittest

from tools.trace_gear_restore import breach_summary, container_summary, thief_summary


def sample():
    points=[(160,3200),(400,3200),(730,3200),(1050,3280),(1370,3440),(1386,3675)]
    route=dict(start=101,down=107,up=600,polls=493,
               reached=[dict(n=n,x=x,y=y,z=-840) for n,(x,y) in zip(range(150,601,90),points)],
               trail=[dict(n=101,x=0,y=3200,menus=[1004]),dict(n=205,x=412,y=3210,menus=[1004])])
    route.update(aim=[[610,117,0,0,'0x26be1']],activate=610,container=611)
    route['trail'].append(dict(n=620,x=1386,y=3675,menus=[1004,1008],target='0x26be1'))
    audio=[dict(n=210,type='play',loop=False,active=9180,volume=-1300),
           dict(n=610,id=9,type='play',loop=False,active=30232,volume=-1300,frames=32594,offset=0,
                channels=1,bits=16,rate=44100,peak=23197,ms=51000),
           dict(n=611,id=9,type='dispose',remainingFrames=0,ms=51750)]
    return dict(breach=route,playerResult=dict(gate=dict(audio=audio)))


class Breach(unittest.TestCase):
    def test_crossing_requires_all_points_real_walk_and_audio(self):
        valid=sample()
        self.assertEqual(breach_summary(valid)['polls'],493)
        for path,bad in [(('breach','reached',3,'x'),0),(('breach','reached',4,'z'),-75),
                         (('breach','reached',2,'n'),200),(('breach','trail',1,'y'),2100),
                         (('breach','trail',1,'menus'),[1004,1011]),(('breach','polls'),0),
                         (('breach','aim',0,4),'0x159857'),(('breach','container'),610),
                         (('playerResult','gate','audio',2,'remainingFrames'),10),
                         (('playerResult','gate','audio',0,'volume'),-10000)]:
            altered=deepcopy(valid)
            row=altered
            for k in path[:-1]:
                row=row[k]
            row[path[-1]]=bad
            with self.subTest(path=path),self.assertRaises(ValueError):
                breach_summary(altered)

    def test_take_all_requires_thief_target_inventory_delta_prompt_and_complete_effect(self):
        valid=sample()
        gate=valid['playerResult']['gate']
        gate['stages']=[dict(n=682,mq=52)]
        gate['audio']+=[
            dict(n=634,id=10,type='play',loop=False,volume=-500,frames=43705,offset=0,
                 active=42911,peak=30512,bits=16,rate=44100,channels=1),
            dict(n=665,id=10,type='dispose',remainingFrames=0)]
        valid['thief']=dict(click=631,button=32,probe=dict(direction=1,actor='0x26be1'),
                            changes=[dict(n=611,source=1,count=2,menus=[1008]),
                                     dict(n=635,source=0,count=3,menus=[1008]),
                                     dict(n=648,source=0,count=3,menus=[1004]),
                                     dict(n=682,source=0,count=3,menus=[1004,1011])])
        self.assertEqual(thief_summary(valid)['after'],3)
        for path,bad in [(('probe','direction'),0),(('probe','actor'),'0x32a15'),
                         (('click',),636),(('button',),33),(('changes',0,'source'),0),
                         (('changes',1,'count'),2),(('changes',2,'count'),4),
                         (('changes',3,'menus'),[1004]),(('changes',3,'source'),1)]:
            altered=deepcopy(valid)
            row=altered['thief']
            for k in path[:-1]:
                row=row[k]
            row[path[-1]]=bad
            with self.subTest(path=path),self.assertRaises(ValueError):
                thief_summary(altered)
        gate['audio'][-1]['remainingFrames']=1
        with self.assertRaises(ValueError):
            thief_summary(valid)

    def test_profile_is_scoped_to_the_activation_and_accounts_for_all_calls(self):
        valid=sample()
        profile=valid['containerProfile']=dict(activate=610,container=611,ms=500,waitMs=12,
            waits=2,slices=31,period=128,samples='0x10000',distinct=5,blocks=[],pages=[],
            calls=dict(total='0x10010',top=[dict(name='GetLastError',count='0x10000')],other=16))
        self.assertEqual(container_summary(valid)['calls']['total'],65552)
        for key,value in [('activate',605),('container',613),('waitMs',600),('slices',1)]:
            with self.subTest(key=key),self.assertRaises(ValueError):
                container_summary(dict(valid,containerProfile=dict(profile,**{key:value})))
        profile['calls']['other']=15
        with self.assertRaises(ValueError):
            container_summary(valid)
