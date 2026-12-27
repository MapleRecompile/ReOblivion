from copy import deepcopy
import unittest

from tools.trace_gear_restore import dungeon_summary


class Dungeon(unittest.TestCase):
    def test_enter_requires_key_reply_exact_destination_and_post_load_hud(self):
        def destination(n,menus):
            return dict(n=n,id='0x22ff6',menus=menus,x=14,y=383,z=133)
        valid=dict(down=1100,up=1102,click=1120,firstFog=1200,fogClears=301,
                   message=dict(n=1120,ref='0x248b2',callback='0x4ae820',buttons=[4],hover=True,focus=1),
                   changes=[dict(n=1100,id='0x1fbb9',menus=[1004]),
                            dict(n=1101,id='0x1fbb9',menus=[1004,1001]),
                            destination(1140,[1004]),destination(1141,[1004,1007]),destination(1250,[1004])],
                   trail=[dict(destination(n,[1004]),back='0x2485c') for n in range(2050,2101,10)])
        def verify(r):
            return dungeon_summary(dict(dungeon=r),dict(door=dict(n=1090)))
        self.assertEqual(verify(valid)['hud'],1250)
        for path,bad in [(('firstFog',),1139),(('fogClears',),0),(('up',),1101),(('message','callback'),0),(('message','hover'),False),
                         (('message','buttons'),[4,5]),(('message','ref'),0x25041),
                         (('changes',0,'id'),0),(('changes',2,'x'),90),(('changes',3,'menus'),[1004]),
                         (('changes',4,'menus'),[1007]),(('trail',5,'back'),0),
                         (('trail',5,'id'),0x1fbb9),(('trail',5,'n'),1650)]:
            altered=deepcopy(valid)
            row=altered
            for k in path[:-1]:
                row=row[k]
            row[path[-1]]=bad
            with self.subTest(path=path),self.assertRaises(ValueError):
                verify(altered)

    def test_stereo_ui_effects_allow_retained_buffers_but_reject_interruption(self):
        from tools.trace_gear_restore import message_effects
        reply=dict(down=1000,click=1016)
        common=dict(type='play',channels=2,rate=44100,bits=16,frequency=44100,volume=-2000,
                    peak=32767,loop=False,offset=0)
        audio=[dict(common,n=1000,id=1,frames='0x1d462',active='0x39dac',ms=10000),
               dict(common,n=1019,id=2,frames='0x15f00',active='0x2b94d',ms=10300)]
        self.assertFalse(message_effects(audio,reply)['message']['endObserved'])
        audio.append(dict(type='stop',id=1,n=1030,ms=10400,remainingFrames=1000))
        with self.assertRaises(ValueError):
            message_effects(audio,reply)

    def test_page_buckets_are_disjoint_including_the_hud_interval(self):
        from tools.trace_gear_restore import dungeon_demand
        build=dict(passage=dict(frames=[dict(n=6)]),
                   pageReuse=dict(firstUse=dict(intervals=[64,32,1,2,4,8,16,32])))
        self.assertEqual(dungeon_demand(build,dict(down=2,entered=4,hud=5)),
                         dict(keyToEntry=6,entryThroughHUD=24,afterHUD=32))
