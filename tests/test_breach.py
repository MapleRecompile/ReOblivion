from copy import deepcopy
import unittest

from tools.trace_gear_restore import breach_summary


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
