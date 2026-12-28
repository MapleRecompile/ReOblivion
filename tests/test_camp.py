import unittest

from tools.trace_camp import combat, spell_effect, travel, tutorials


def play(n,key=1,death=False):
    frames,active,peak=(43903,43863,32616) if death else (142450,0x224fe,31270)
    return dict(id=key,n=n,type='play',loop=False,volume=-100,rate=44100,bits=16,
                channels=1,frames=frames,peak=peak,active=active,offset=0)


class Camp(unittest.TestCase):
    def test_explicit_guest_stop_differs_from_release_with_unplayed_frames(self):
        audio=[play(108),dict(type='stop',n=128,id=1,remainingFrames=12345),
               dict(type='dispose',n=128,id=1,remainingFrames=0)]
        self.assertFalse(spell_effect(audio,108,None)['naturalEnd'])
        self.assertIsNone(spell_effect(audio,100,None))
        for changes in (dict(n=150),dict(id=2),dict(remainingFrames=3)):
            with self.assertRaises(ValueError):
                spell_effect(audio[:2]+[dict(audio[2],**changes)],108,None)
        with self.assertRaises(ValueError):
            spell_effect([audio[0],audio[2]],108,None)

    def test_camp_spell_cancel_after_exact_notice_resume(self):
        notice=dict(opened=120,closed=180)
        resume=dict(play(180),offset=2000)
        events=[play(100),dict(type='stop',id=1,n=120,remainingFrames=140450),resume,
                dict(type='stop',id=1,n=190,remainingFrames=121111),
                dict(type='dispose',id=1,n=190,remainingFrames=0)]
        result=spell_effect(events,100,notice)
        self.assertEqual((result['resumeOffset'],result['guestStop']),(2000,190))
        for field,value in [('offset',2001),('peak',9),('n',183),('id',2),('volume',-10000)]:
            with self.subTest(field=field),self.assertRaises(ValueError):
                spell_effect(events[:2]+[dict(resume,**{field:value})]+events[3:],100,notice)

    def test_upper_camp_requires_each_engagement_kill_and_matching_sound(self):
        changes=[]
        audio=[play(120),dict(n=168,type='ended',id=1,remainingFrames=0)]
        for n,dead in [(100,[0,0,0,0]),(170,[1,0,0,0]),(210,[2,1,0,0]),
                       (250,[2,2,1,0]),(290,[2,2,2,0])]:
            changes.append(dict(n=n,dead=dead,kills=14+sum(bool(v) for v in dead),id=0x380bd,cg=30,
                                mq=82,playerState=0,menus=[1004]))
            if 170<=n<=250:
                audio.extend([play(n-1,n,death=True),dict(n=n+18,type='ended',id=n,remainingFrames=0)])
        leg=dict(changes=changes,notices=[],castPolls=3,casts=[dict(n=120,id=0x3b543,range=300)],
                 attacks=[dict(n=190,id=0x3b52f,range=110),dict(n=230,id=0x3b52e,range=130)])
        self.assertEqual(combat(leg,audio)['killDelta'],3)
        muted=[dict(audio[0],volume=-10000),*audio[1:]]
        self.assertTrue(spell_effect(muted,120,None)['mutedAtStart'])
        muted[0]['firstNonMuted']=dict(n=130,volume=-450)
        self.assertEqual(spell_effect(muted,120,None)['firstNonMuted']['n'],130)
        muted[0]['firstNonMuted']['n']=171
        with self.assertRaisesRegex(ValueError,'volume change'):
            spell_effect(muted,120,None)
        del muted[0]['firstNonMuted']
        with self.assertRaisesRegex(ValueError,'no camp spell audio'):
            combat(leg,muted)
        for obj,field,value in [(changes[-1],'kills',18),(changes[-1],'dead',[2,2,1,0]),
                                (audio[-2],'peak',42),(leg['attacks'][0],'id',0x3b541),
                                (leg,'castPolls',0),(changes[2],'playerState',1)]:
            old=obj[field]
            obj[field]=value
            with self.subTest(field=field),self.assertRaises(ValueError):
                combat(leg,audio)
            obj[field]=old

    def test_destination_requires_xtel_landing_reverse_door_and_fog_clear(self):
        def row(n,menus):
            return dict(n=n,id=0x22288,x=3200,y=3203,z=-761,kills=18,playerState=0,menus=menus,back=0x2485c)
        leg=dict(door=dict(x=4484,y=6144,z=60,id=0x3816c,n=3000,range=100),down=3000,up=3002,
                 reached=[dict(n=2997)],changes=[dict(kills=18)],firstFog=3013,fogClears=17,
                 travel=[row(3001,[1004]),row(3002,[1007]),row(3020,[1004])],
                 trail=[row(n,[1004]) for n in range(4350,4401,10)])
        self.assertEqual(travel(leg)['hud'],3020)
        for obj,field,value in [(leg['door'],'id',0x3816d),(leg['travel'][0],'z',-480),
                                (leg['travel'][1],'menus',[]),(leg['trail'][-1],'back',0),(leg,'firstFog',3040)]:
            old=obj[field]
            obj[field]=value
            with self.subTest(field=field),self.assertRaises(ValueError):
                travel(leg)
            obj[field]=old


    def test_separate_low_magicka_health_and_fatigue_notices(self):
        rows=[dict(n=100,menus=[1004],stages=[82])]
        notices=[]
        for index,stage in enumerate([73,72,74]):
            n=200+index*100
            stages=rows[-1]['stages']+[stage]
            rows.extend([dict(n=n,menus=[1004,1011],stages=stages),dict(n=n+50,menus=[1004],stages=stages)])
            prompt=dict(n=n,active=0x1e723,callback=0,arg=0,stages=stages)
            notices.append(dict(stage=stage,prompt=prompt,closed=n+50,clicks=[[n+20,320,298]],button=1,payloadMatches=True))
        leg=dict(changes=rows,notices=notices)
        self.assertEqual([item['stage'] for item in tutorials(leg)],[73,72,74])
        for obj,key,value in [(notices[0],'stage',72),(notices[1]['prompt'],'callback',1),
                              (notices[2],'closed',440),(notices[2],'button',2),(rows[0],'stages',[73,82])]:
            old=obj[key]
            obj[key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                tutorials(leg)
            obj[key]=old

    def test_subterrane_continue_needs_matching_quicksave_and_reverse_door(self):
        from copy import deepcopy
        from tools.trace_dungeon_restore import dungeon_restore
        from tests.test_gear_restore import continuation
        previous,current=continuation()
        before,b=previous['build'],current['build']
        state=dict(n=6905,id='0x22288',back='0x2485c',cg=30,mq=82,stages=[52,76,80,82],
                   kills=17,items=[dict(id=0x9310,count=1,equipped=False)],player=[3200,3203,-761],menus=[1004])
        before['camp']=dict(save=dict(samples=[state]))
        b['saveProbe']=dict(before=[3,8],after=[3,8],recovered=0)
        b['passage']['samples']=[dict(deepcopy(state),n=n) for n in (0,25,100)]
        b['playerResult']=dict(gate=dict(stages=[dict(n=0,cg=30,mq=82)],audio=[
            dict(n=0,type='play',loop=True,active=80,volume=-500)]))
        self.assertEqual(dungeon_restore(previous,current,from_subterrane=True)['quicksaveReadBytes'],140)
        for field,value in [('id',0x380bd),('back',0),('kills',14),('player',[3200,3203,-764]),
                            ('stages',[52,76]),('items',[]),('menus',[1004,1007])]:
            copy=deepcopy(current)
            copy['build']['passage']['samples'][1][field]=value
            with self.subTest(field=field),self.assertRaises(ValueError):
                dungeon_restore(previous,copy,from_subterrane=True)

    def test_healing_checks_inventory_counts_and_visible_clicks_before_moving(self):
        from tools.trace_camp import healing
        clicks=[dict(n=n,id=1014,form=0x9310,center=[130,310]) for n in (180,204)]
        heal=dict(keys=[[110,'Tab'],[224,'Tab']],counts=[[100,3],[183,2],[207,1]],clicks=clicks,leave=224,hud=258)
        leg=dict(heal=heal,keys=[[261,True]])
        self.assertEqual(healing(leg)['clicks'],[180,204])
        for row,key,value in [(heal,'counts',[[100,3],[183,1]]),(clicks[1],'form',0x47abf),
                              (clicks[1],'center',[130,480]),(clicks[1],'n',209),(heal,'hud',265)]:
            old=row[key]
            row[key]=value
            with self.subTest(field=key),self.assertRaises(ValueError):
                healing(leg)
            row[key]=old

    def test_two_drinks_require_matching_samples_and_complete_audio(self):
        from tools.trace_camp import drinking_sounds
        clicks=[224,244]
        plays=[dict(play(227,1),frames=16146,active=13195,peak=21323),
               dict(play(247,2),frames=16040,active=13159,peak=22343)]
        audio=[plays[0],dict(n=247,id=1,type='ended',remainingFrames=0),plays[1],
               dict(n=270,id=2,type='ended',remainingFrames=0)]
        self.assertEqual([s['n'] for s in drinking_sounds(clicks,audio)],[227,247])
        for events in [audio[:-1],audio[2:],[dict(plays[0],peak=0),*audio[1:]],
                       [dict(plays[0],offset=10),*audio[1:]]]:
            with self.assertRaises(ValueError):
                drinking_sounds(clicks,events)
