import json
import unittest
from unittest.mock import patch

from tools.accept_save_scene import check_gate, check_contact, check_pickup, check_perspective, check_quicksave, check_reads, check_resume, verify


class SaveScene(unittest.TestCase):
    def run_pair(self,*,gap=0,digest='same',warm_engine=0,variation=True,closed=None,offset=72,distance=0,inventory=None):
        meta={'engine':{'encodedBytes':7},'restored':False}
        manifests=[('catalog',2)]
        if closed is not None:
            meta['player']=True
        if inventory is not None:
            meta['inventory']=True
        def browser(*args,restart,**kwargs):
            common=dict(after=[1],frames=120,menus=[1004],saveBytes=10,saveOpens=[{'result':9}],
                        last=dict(frame=120,checked=640*480,changed=20))
            if closed is not None:
                common['player']=dict(quest=dict(closed=closed,controlsAt=closed,button=1,selected=True,
                                                 payloadMatches=True),forward=35,before=[0,0,0])
                common['frames']=common['last']['frame']=closed+offset
                if inventory is not None:
                    common['player']['inventory']={'keys':{'Tab':[75,76,135,136],'F2':[95,96]}}
                    common['inventoryFrame']=dict(dict(frame=closed+126,checked=640*480,changed=10,draws=139),**inventory)
            cold=dict(common,resume=False,before=[],entry=0x51e6e0,digest='same',
                      previews=[dict(variation=variation)],io=dict(arrived=dict(bytes=12)),
                      saveIO=dict(writes=1,events=[dict(tes4Signature=True)]))
            restart(json.dumps(cold),[('/engine/e',0,7),('/assets/a',0,3)])
            self.assertTrue(meta['restored'])
            self.assertFalse(manifests)
            manifests.append(('catalog',2))
            ok=dict(result=1,handle=9)
            warm=dict(common,resume=True,before=[1],entry=0x45ea00,digest=digest,
                      io=dict(arrived=dict(bytes=2+warm_engine)),
                      saveIO=dict(writes=0,events=[
                          dict(ok,op='ReadFile',at=0,bytes=4),dict(ok,op='ReadFile',at=4+gap,bytes=6-gap),
                          dict(ok,op='CloseHandle')]))
            if closed is not None:
                warm['player']=dict(quest=dict(controlsAt=120,resumedHUD=True),forward=66,before=[distance,0,0])
                warm['frames']=warm['last']['frame']=192
                if inventory is not None:
                    warm['player']['inventory']=common['player']['inventory']
                    warm['inventoryFrame']=dict(common['inventoryFrame'],frame=246)
                    warm['frames']=warm['last']['frame']=282
            return json.dumps(warm),[('/engine/e',0,warm_engine)] if warm_engine else []
        with patch('tools.accept_save_scene.check_browser',browser):
            return verify(None,{}, {},meta,manifests)

    def test_player_frames_follow_prompt_closure(self):
        pair=self.run_pair(closed=156,distance=0.25)
        self.assertEqual(pair['first']['frames'],228)
        self.assertEqual(pair['reopened']['frames'],192)
        self.assertEqual(pair['reopened']['positionDelta'],0.25)
        with self.assertRaisesRegex(ValueError,'position'):
            self.run_pair(closed=156,distance=2)
        for kwargs in [dict(closed=156,offset=71),dict(closed=410)]:
            with self.assertRaises(ValueError):
                self.run_pair(**kwargs)

    def test_inventory_requires_pixels_from_the_open_menu(self):
        result=self.run_pair(closed=121,offset=162,inventory={})
        self.assertEqual(result['first']['inventoryFrame']['frame'],247)
        for invalid in [dict(frame=246),dict(checked=0),dict(changed=0),dict(draws=0)]:
            with self.subTest(invalid=invalid),self.assertRaisesRegex(ValueError,'inventory capture'):
                self.run_pair(closed=121,offset=162,inventory=invalid)

    def test_gate_requires_audible_voice_and_effects_and_full_render_after_seek(self):
        events=[dict(type='play',id=i,n=n,rate=44100,frequency=44100,bits=16,volume=-300,
                     frames=length,offset=10,channels=1,active=length-100)
                for i,(n,length) in enumerate([(0,1000),(99,658944),(105,2000)])]
        clips=[dict(id=e['id'],frames=e['frames']-10,rate=e['rate'],
                    channels=[dict(active=900,peak=0.2,rms=0.1) for _ in range(2)]) for e in events]
        shots=[dict(frame=120+n,checked=640*480,programs=10) for n in (72,120,210)]
        result=dict(player=dict(gate=dict(audio=events,forwardPolls=125)),webAudio=clips,gateFrames=shots)
        self.assertEqual(check_gate(result,120),430)
        for obj,field,value in [(clips[1],'frames',658944),(clips[1],'channels',[dict(active=0)]*2),
                                (events[1],'volume',-10000),(events[0],'n',99),(events[2],'n',0),
                                (clips[0],'id',8),(shots[2],'programs',0)]:
            with self.subTest(field=field),patch.dict(obj,{field:value}),self.assertRaises(ValueError):
                check_gate(result,120)

    def test_dialogue_checks_every_choice_frame_before_condensing_the_report(self):
        clicks=[1280,1400,1550,1720]
        replies=[dict(click=n,clips=[dict(n=n+5,frames=115200,offset=0,peak=12000)]) for n in clicks]
        events=[dict(type='play',id=i,n=n,rate=44100,frequency=44100,bits=16,volume=-393,
                     frames=length,offset=0,channels=1,active=length-100)
                for i,(n,length) in enumerate([(0,1024),(99,658944)]+[(n+5,115200) for n in clicks])]
        clips=[dict(id=e['id'],frames=e['frames'],rate=e['rate'],
                    channels=[dict(active=900,peak=0.2,rms=0.1)]*2) for e in events]
        shots=[dict(frame=121+n,checked=640*480,programs=10,changed=21000)
               for n in [72,120,210]+[c+1 for c in clicks]]
        gate=dict(audio=events,forwardPolls=125,states=[],party=[dict(n=1875)],
                  dialogue=dict(replies=replies,guardInside=1875))
        result=dict(player=dict(gate=gate),menus=[1004],webAudio=clips,gateFrames=shots)
        for row,fields in [(shots[5],dict(changed=0)),(shots[6],dict(frame=999)),
                           (replies[1],dict(clips=[])),(result,dict(menus=[1004,1009]))]:
            with self.subTest(fields=fields),patch.dict(row,fields),self.assertRaises(ValueError):
                check_gate(result,121,True)
            self.assertIn('webAudio',result)
        self.assertEqual(check_gate(result,121,True),1999)
        self.assertEqual(gate['playCount'],6)
        self.assertEqual(gate['audioFrames'],sum(e['frames'] for e in events))
        self.assertNotIn('webAudio',result)
        self.assertNotIn('audio',gate)
        self.assertEqual(gate['party'],[dict(n=1875)])

    def test_pickup_needs_target_before_activation_and_exactly_one_new_cup(self):
        ticks=[72,106,136]
        samples=[dict(n=n,model=n!=136,selected=0x1fc19 if n==106 else 0,count=1 if n==136 else 0)
                 for n in ticks]
        frames=[dict(frame=120+n,programs=50,checked=640*480,changed=420) for n in ticks]
        route=dict(keys=[106,107],reference=0x1fc19,form=0x1f1dc,moves=[[75,700,300]],states=samples)
        run=dict(player=dict(pickup=route),pickupFrames=frames[:-1],last=frames[-1])
        self.assertEqual(check_pickup(run,120),256)
        for row,key,bad in [(route,'moves',[]),(route,'keys',[106]),(route,'form',0x1f1e3),
                            (samples[1],'selected',0),(samples[1],'count',1),(samples[2],'count',2),
                            (samples[2],'model',True),(frames[1],'changed',0),(frames[2],'checked',0)]:
            with self.subTest(field=key),patch.dict(row,{key:bad}),self.assertRaises(ValueError):
                check_pickup(run,120)

    def test_contact_requires_separation_and_paired_readbacks(self):
        ticks=[72,175,194,210,245]
        samples=[dict(n=n,ground=True) for n in ticks]
        for sample in samples[1:3]:
            sample['wall']=dict(layer=1)
        frames=[dict(frame=120+n,programs=45,checked=640*480,changed=0 if n==194 else 1000)
                for n in ticks]
        route=dict(forwardPolls=120,backPolls=20,approach=180,spread=0.5,retreat=60,
                   firstContact=120,samples=samples)
        run=dict(player=dict(contact=route),contactFrames=frames[:-1],last=frames[-1])
        self.assertEqual(check_contact(run,120),365)
        for row,key,bad in [(route,'forwardPolls',119),(route,'backPolls',0),(route,'spread',12),
                            (route,'retreat',0),(route,'firstContact',180),(samples[1],'wall',{}),
                            (samples[-1],'wall',dict(layer=1)),(samples[-1],'ground',False),
                            (frames[2],'frame',293),(frames[3],'checked',0),(frames[1],'changed',0)]:
            with self.subTest(field=key),patch.dict(row,{key:bad}),self.assertRaises(ValueError):
                check_contact(run,120)

    def test_perspective_readbacks_follow_both_model_swaps(self):
        frames=[]
        states=[]
        for i,n in enumerate([75,110,150,185,210]):
            frames.append(dict(frame=120+n,programs=50,checked=640*480,changed=150000))
            states.append(dict(n=n,third=i%2,bodyCulled=1-i%2,armsCulled=i%2,freeLook=0))
        route=dict(keys=[75,115],wheel=[[150,-120],[190,1200]],states=states)
        run=dict(player=dict(perspective=route),perspectiveFrames=frames[:-1],last=frames[-1])
        self.assertEqual(check_perspective(run,120),330)
        for row,field,value in [(route,'keys',[]),(route,'wheel',[]),(frames[2],'frame',269),
                                (frames[3],'programs',0),(frames[4],'changed',0),
                                (states[1],'bodyCulled',1),(states[3],'freeLook',1)]:
            with self.subTest(field=field),patch.dict(row,{field:value}),self.assertRaises(ValueError):
                check_perspective(run,120)

    def test_restart_evidence(self):
        self.assertEqual(self.run_pair()['reopened']['readCoverage'],10)
        for change in [dict(gap=1),dict(digest='other'),dict(warm_engine=1),dict(variation=False)]:
            with self.subTest(change=change),self.assertRaises(ValueError):
                self.run_pair(**change)

    def test_quick_requires_post_movement_write_and_same_quest(self):
        first=dict(quest=dict(controlsAt=120,selected=True,activeForm='0x1e723'),
                   polls=dict(f5=2),before=[1,2,3],atSave=[50,2,3])
        opened=dict(quick=True,swap=194,result='0x62000030')
        io=dict(events=[dict(quick=True,tes4Signature=True)])
        check_quicksave(first,io,[opened])
        for invalid in [dict(quick=False),dict(swap=193),dict(result='0xffffffff')]:
            with self.subTest(invalid=invalid),self.assertRaises(ValueError):
                check_quicksave(first,io,[dict(opened,**invalid)])
        resume=dict(quest=dict(resumedHUD=True,activeForm='0x1e723'),before=[50.5,2,3])
        self.assertAlmostEqual(check_resume(first,resume,True),0.5)
        with self.assertRaisesRegex(ValueError,'position'):
            check_resume(first,dict(resume,before=first['before']),True)
        for wrong in [None,'0x1e724']:
            with self.assertRaisesRegex(ValueError,'quest'):
                check_resume(first,dict(resume,quest=dict(resume['quest'],activeForm=wrong)),True)

    def test_read_coverage_is_specific_to_the_quicksave(self):
        opens=[dict(result=8,quick=False),dict(result=9,quick=True)]
        def events(h,quick,n):
            return [dict(handle=h,result=1,quick=quick,op='ReadFile',at=0,bytes=n),
                    dict(handle=h,result=1,quick=quick,op='CloseHandle')]
        auto,quick=events(8,False,19),events(9,True,'0x13')
        self.assertEqual(check_reads(dict(writes=0,events=auto+quick),opens,19,True),19)
        for wrong in [[],events(9,True,18),quick[:-1],events(9,False,19)]:
            with self.assertRaisesRegex(ValueError,'incomplete'):
                check_reads(dict(writes=0,events=auto+wrong),opens,19,True)
