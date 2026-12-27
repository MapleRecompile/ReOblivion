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

    def test_birthsign_requires_same_form_confirmed_by_guest_and_return_to_hud(self):
        from tools.trace_ambush import birthsign
        sign=dict(clicks=[dict(n=n,kind=k,id=i) for n,k,i in
                          [(224,'select',99),(244,'done',4),(268,'confirm',5)]],
                  opened=200,forms=list(range(0x1fd91,0x1fd9e)),chosen=0x1fd91,selected=0x1fd91,
                  applied=dict(n=271,id=0x1fd91),callback=0x5c6470)
        rows=[dict(n=245,cg=44,menus=[1001,1032]),dict(n=280,cg=45,menus=[1004])]
        fight=dict(stages={44:200})
        leg=dict(sign=sign,changes=rows)
        self.assertEqual(birthsign(leg,fight)['form'],'0x0001FD91')
        for obj,key,value in [(sign,'selected',0x1fd92),(sign['applied'],'id',0x1fd92),
                              (sign,'callback',0),(sign,'forms',sign['forms'][:-1]),
                              (rows[0],'menus',[1032]),(rows[1],'cg',44)]:
            old=obj[key]
            obj[key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                birthsign(leg,fight)
            obj[key]=old

    def test_post_sign_dialogue_needs_all_four_choices_and_eleven_completed_clips(self):
        from tools.trace_ambush import after_sign
        events=[dict(type='menu',n=110,speaker=0x32a18),
                *[dict(type='click',n=n,count=count,id=101)
                  for n,count in zip((210,310,410,510),(1,2,1,1))],
                dict(type='closed',n=610,cg=45)]
        leg=dict(sign=dict(applied=dict(n=100),events=events))
        fight=dict(stages={45:300,50:620})
        clips=[dict(n=start+j*20,at=start+j*20+15,end='ended',remaining=0,frames=11520)
               for start,size in zip((110,210,310,410,510),(1,1,3,4,2)) for j in range(size)]
        self.assertEqual(after_sign(leg,fight,clips)['escortStage50'],620)
        for record,key,value in [(events[0],'speaker',0x32a17),(events[2],'count',1),
                                 (clips[3],'end','stop'),(clips[8],'remaining',9),(fight['stages'],50,600)]:
            old=record[key]
            record[key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                after_sign(leg,fight,clips)
            record[key]=old
        with self.assertRaises(ValueError):
            after_sign(leg,fight,clips[1:])

    def test_ninth_quicksave_requires_birthsign_and_menu_teardown(self):
        from tools.trace_ambush import sign_checkpoint
        state=dict(id=0x22288,cg=52,mq=82,stages=[52,76,80,82],kills=17,menus=[1004],items=[],
                   sign=0x1fd91,back=0x2485c,player=[1566,5055,-930])
        rows=[dict(state,n=n) for n in (8205,8250,8350)]
        leg=dict(save=dict(down=8205,up=8207,samples=rows),sign=dict(applied=dict(id=0x1fd91)),changes=[state])
        build=dict(ambush=leg,saveStats=dict(writers=0),slots=[dict(quick=True,bytes=140),dict(quick=False,bytes=135)])
        self.assertEqual(sign_checkpoint(build)['bytes'],140)
        for key,value in [('sign',0x1fd92),('menus',[1004,1009]),('cg',45),('player',[1600,5010,-930])]:
            old=rows[1][key]
            rows[1][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                sign_checkpoint(build)
            rows[1][key]=old

    def test_baurus_needs_replies_complete_speech_and_moving_escort(self):
        from tools.trace_ambush import guard_summary
        guard=dict(opened=100,closed=250,clicks=[dict(n=140,id=101,kind='reply'),dict(n=240,id=3,kind='goodbye')],
                   events=[dict(n=n,state=state,speaker=0x32a17,count=2,topics=2,exit=True)
                           for n,state in [(100,2),(135,1),(150,2),(231,1)]])
        leg=dict(guard=guard,sign=dict(events=[dict(n=90)]),
                 changes=[dict(n=100,cg=50,menus=[1009]),dict(n=250,cg=50,menus=[1004])],
                 trail=[dict(n=n,actors=[[x,0,0]]*5) for n,x in [(100,0),(850,600)]])
        clips=[dict(n=n,frames=frames,end='ended',at=n+30,remaining=0)
               for n,frames in [(100,200448),(145,173952),(190,137088)]]
        self.assertEqual(guard_summary(leg,clips)['escortDisplacements'],[600]*3)
        for obj,key,value in [(guard['events'][0],'speaker',0x32a18),(guard['clicks'][1],'id',101),
                              (clips[2],'remaining',3),(clips[1],'frames',137088),
                              (leg['trail'][1],'actors',[[0,0,0]]*5)]:
            old=obj[key]
            obj[key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                guard_summary(leg,clips)
            obj[key]=old
