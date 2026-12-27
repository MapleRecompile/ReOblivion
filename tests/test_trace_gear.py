import unittest
from copy import deepcopy

from tools.trace_passage import gear_summary, gear_sound


class Gear(unittest.TestCase):
    def setUp(self):
        def row(n,top=0,owned=False,worn=False):
            active=top==1
            return dict(n=n,menus=[top] if top else [1004],stages=[15,18,20,22],
                        ui=dict(mode=2 if top else 1,top=top,active=active,visible=2 if active else 1),
                        weapons=[dict(id='0x47abf',source=int(not owned),count=int(owned),equipped=worn)])
        self.action=dict(clicks=[dict(n=20,id=32,kind='take'),
                                 dict(n=90,id=1004,kind='equip',form='0x47abf')],
                         changes=[row(10,1008),row(23,0,True),row(80,1,True),
                                  row(94,1,True,True),row(120,0,True,True)],
                         taken=23,journal=65,equipped=94,leave=110,hud=120)

    def test_gear_requires_matching_transfer_and_retained_equipment(self):
        report=gear_summary(dict(pitGear=self.action))
        self.assertEqual((report['form'],report['equipped'],report['returnedToHUD']),('0x00047ABF',94,120))
        for index,field,value in [(0,'source',0),(0,'count',1),(1,'count',0),(1,'source',1),
                                  (2,'equipped',True),(3,'equipped',False),(4,'equipped',False),
                                  (4,'id','0x66c44')]:
            action=deepcopy(self.action)
            action['changes'][index]['weapons'][0][field]=value
            with self.assertRaises(ValueError):
                gear_summary(dict(pitGear=action))

    def test_gear_requires_ordered_clicks_in_matching_menus(self):
        for index,key,value in [(0,'menus',[]),(2,'stages',[15,18,20]),(2,'menus',[1011]),
                                (4,'menus',[1008]),(3,'n',80)]:
            action=deepcopy(self.action)
            action['changes'][index][key]=value
            with self.assertRaises(ValueError):
                gear_summary(dict(pitGear=action))
        for change in [dict(equipped=0),dict(hud=0),dict(clicks=[]),dict(taken=91)]:
            with self.assertRaises(ValueError):
                gear_summary(dict(pitGear=self.action|change))

    def test_gear_effect_requires_uninterrupted_matching_clip(self):
        play=dict(n=11,id=4,type='play',frames=123,active=111,peak=321,volume=-500,
                  loop=False,rate=44100,bits=16,channels=1,offset=0)
        stop=dict(n=29,id=4,type='dispose',remainingFrames=0)
        def check(*events):
            return gear_sound(events,10,20,(123,111,321))
        self.assertEqual(check(play,stop|dict(id=8),stop)['endedAt'],29)
        for bad in [dict(volume=-10000),dict(loop=True),dict(peak=32),dict(n=9),dict(n=20),
                    dict(offset=10),dict(channels=2),dict(rate=22050)]:
            with self.assertRaises(ValueError):
                check(play|bad,stop)
        for tail in [[],[stop|dict(id=2)],[stop|dict(remainingFrames=1),stop],
                     [play,stop],[play|dict(type='seek'),stop]]:
            with self.assertRaises(ValueError):
                check(play,*tail)
