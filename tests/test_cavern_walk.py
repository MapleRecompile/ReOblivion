from copy import deepcopy
import unittest

from tools.trace_cavern import travel_summary, walk_summary, tutorial_summary, encounters, door_audio


def trip():
    path=[[145,0,0,0],[241,-5035,2909,-382],[319,-2049,903,-452]]
    walk=dict(keys=[[111,True],[900,False]],polls=789,
              reached=[dict(n=400,node=241,x=-5020,y=2940,z=-380),dict(n=900,node=319,x=-2080,y=894,z=-452)],
              down=906,up=908,door=dict(n=906,ref=0x381b8,range=82,x=-2080,y=894,z=-452),
              firstFog=948,fogClears=105)
    walk['changes']=[dict(n=n,id=id,menus=menus,playerState=0,cg=30,kills=9,x=-366,y=-13,z=44)
                     for n,id,menus in [(100,0x22ff6,[1004]),(912,0x22ff6,[1007]),
                                        (945,0x380bd,[1007]),(963,0x380bd,[1004])]]
    walk['trail']=[dict(n=n,id=0x380bd,x=-366,y=-13,z=43,back=0x2485c) for n in range(4450,4501,10)]
    return dict(cavern=walk),path


class CavernWalk(unittest.TestCase):
    def test_grid_and_loading_require_motion_and_destination_proof(self):
        b,path=trip()
        def verify(build):
            return travel_summary(build,walk_summary(build,path))
        self.assertEqual(verify(b)['entered'],945)
        # On the original entrance the cell changes one frame before
        # the loading menu appears. That first HUD isn't a completed load.
        swapped=deepcopy(b)
        rows=swapped['cavern']['changes']
        rows[1].update(id=0x380bd,menus=[1004])
        self.assertEqual(verify(swapped)['hud'],963)
        skipped=deepcopy(b)
        for row in skipped['cavern']['changes']:
            row['menus']=[1004]
        with self.assertRaisesRegex(ValueError,'destination'):
            verify(skipped)
        for keys,value in [(('reached',0,'node'),240),(('reached',1,'z'),-250),
                           (('keys',0,0),200),(('keys',1,1),True),(('polls',),790),
                           (('up',),911),(('door','ref'),0x25041),(('door','x'),-2500),
                           (('changes',1,'n'),900),(('changes',2,'x'),-320),
                           (('changes',3,'id'),0x22ff6),(('changes',3,'menus'),[1004,1011]),
                           (('firstFog',),944),(('fogClears',),0),(('trail',-1,'back'),0),
                           (('trail',-1,'z'),-100)]:
            altered=deepcopy(b)
            node=altered['cavern']
            for key in keys[:-1]:
                node=node[key]
            node[keys[-1]]=value
            with self.subTest(keys=keys),self.assertRaises(ValueError):
                verify(altered)

    def test_hotkey_warning_requires_stage_owner_and_actual_response(self):
        leg=dict(down=3320,changes=[dict(n=2904,mq=76,menus=[1004,1011]),
                                   dict(n=2926,mq=76,menus=[1004])],
                 hotkeys=dict(prompt=dict(n=2904,stages=[52,76],active=0x1e723,arg=0,callback=0),
                              clicks=[[2924,320,298]],closed=2926,button=1,payloadMatches=True))
        self.assertEqual(tutorial_summary(leg)[0]['closed'],2926)
        for key,value in [('button',2),('payloadMatches',False),('closed',2925),('clicks',[])]:
            altered=deepcopy(leg)
            altered['hotkeys'][key]=value
            with self.assertRaises(ValueError):
                tutorial_summary(altered)
        leg['hotkeys']['prompt']['active']=0x2466e
        with self.assertRaises(ValueError):
            tutorial_summary(leg)

    def test_corridor_audio_tracks_the_correct_rat_and_complete_buffer(self):
        rows=[dict(n=n,id=0x22ff6,dead=[d,0,0],kills=10+int(bool(d)))
              for n,d in [(100,0),(876,1),(948,2)]]
        leg=dict(changes=rows,attacks=[dict(n=864,id=0x159838,range=110)])
        audio=[dict(type='play',id=1,n=875,frames=34056,active=33066,peak=32579,
                    loop=False,volume=-1000,channels=1,bits=16,rate=44100,offset=0),
               dict(type='ended',id=1,n=904,remainingFrames=0)]
        b=dict(cavern=leg,playerResult=dict(gate=dict(audio=audio)))
        self.assertTrue(encounters(b,3000)['rats'][0]['effect']['naturalEnd'])
        extended=deepcopy(b)
        extra=extended['cavern']
        extra['actorRefs']=[0x159838,0x38174,0x159832,0x38172,0x38173,0x38171,0x38175,0x38176,0x38818]
        extra['attacks'][0]['id']=0x38818
        for row in extra['changes']:
            row['dead']=[0,0,0,2,2,2,2,2,row['dead'][0]]
        last=[2]*9+[0]
        extended['zombie']=dict(changes=[dict(dead=last)])
        self.assertEqual(encounters(extended,3000)['rats'][0]['ref'],'0x00038818')
        last[-1]=2
        with self.assertRaisesRegex(ValueError,'pursuers'):
            encounters(extended,3000)
        audio[-1]['remainingFrames']=1000
        with self.assertRaisesRegex(ValueError,'interrupted'):
            encounters(b,3000)
        leg['attacks'][0]['id']=0x38174
        with self.assertRaisesRegex(ValueError,'fight'):
            encounters(b,3000)

    def test_wood_door_does_not_accept_partial_playback(self):
        audio=[dict(type='play',id=1,n=3924,frames=62080,active=59996,peak=23197,
                    loop=False,volume=-1054,channels=1,bits=16,rate=44100,offset=0),
               dict(type='ended',id=1,n=4015,remainingFrames=0)]
        build=dict(playerResult=dict(gate=dict(audio=audio)))
        travel=dict(down=3924,entered=3926,hud=4020)
        with self.assertRaisesRegex(ValueError,'missing'):
            door_audio(build,travel)
        audio.insert(1,dict(audio[0],n=3970,id=2,frames=24870,active=24452,peak=22932))
        audio.append(dict(audio[-1],id=2))
        self.assertTrue(door_audio(build,travel)['open']['naturalEnd'])
        audio[-1].update(type='stop',remainingFrames=15)
        with self.assertRaisesRegex(ValueError,'interrupted'):
            door_audio(build,travel)

    def test_cavern_quicksave_requires_fifth_revision_and_stable_destination(self):
        from tests.test_dungeon_save import checkpoint
        from tools.trace_passage import dungeon_rotation
        from tools.trace_cavern import save_summary
        a,b=checkpoint()
        b['cavern']=b.pop('dungeon')
        with self.assertRaisesRegex(ValueError,'F5'):
            dungeon_rotation(a,b,cavern=True)
        b['saveProbe'].update(before=[2,4],after=[2,5])
        self.assertEqual(dungeon_rotation(a,b,cavern=True),140)
        final=dict(cg=30,mq=76,kills=13,stages=[52,72,76])
        b['cavern']['changes']=[final]
        rows=[dict(final,n=n,id=0x380bd,back=0x2485c,player=[-366,-13,37],items=[1],menus=[1004])
              for n in (4505,4550,4650)]
        b['cavern']['save'].update(down=4505,up=4507,samples=rows)
        self.assertEqual(save_summary(b)['bytes'],140)
        for key,value in [('mq',72),('menus',[1004,1011]),('id',0x22ff6),('items',[]),
                          ('player',[-366,-13,40]),('back',0)]:
            changed=deepcopy(b)
            changed['cavern']['save']['samples'][1][key]=value
            with self.subTest(key=key),self.assertRaises(ValueError):
                save_summary(changed)

    def test_door_ranges_match_first_use_counts_and_locked_files(self):
        from tools.trace_cavern import door_ranges
        counts=dict(keyToEntry=1,entryThroughHUD=1,afterHUD=9)
        def verify(ranges):
            return door_ranges(dict(pageReuse=dict(pageBytes='0x10000'),cavern=dict(doorRanges=ranges)),counts)
        name='data/oblivion - meshes.bsa'
        self.assertEqual(verify([[name,3,2]]),[[name,3,2]])
        for rows in [[[name,3,1]],[[name,3,1],[name,3,1]],[[name,-1,2]],[[name,999999,2]],
                     [['quicksave.ess',0,2]],[['oblivion.exe',0,2]]]:
            with self.subTest(rows=rows),self.assertRaises(ValueError):
                verify(rows)

    def test_door_predictions_never_train_on_a_different_destination(self):
        from tools.perf.door_demand import pages,compare
        name='data/oblivion - meshes.bsa'
        report=dict(travel=dict(door='0x0003816C',cell='0x00022288'),logicalDemand=dict(pageBytes=65536),
                    doorPages=dict(keyToEntry=1,entryThroughHUD=1),doorRanges=[[name,5,2]])
        self.assertEqual(pages(report,'subterrane'),[(name,5),(name,6)])
        with self.assertRaisesRegex(ValueError,'wrong transition'):
            pages(report)
        other=dict(report,travel=dict(door='0x000381B8',cell='0x000380BD'))
        with self.assertRaisesRegex(ValueError,'wrong transition'):
            compare(None,report,other,transition='subterrane')
