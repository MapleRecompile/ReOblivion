import copy
import hashlib
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from tools import trace_continuous as route

from tools.trace_continuous import (before_next_segment,camp_arrival,cell_transition,entry_samples,handoff,
                                    page_demand,patrol_save,route_stop,through,FLAGS,STEPS,includes)


class PrivateCapture(unittest.TestCase):
    def test_recheck_matches_the_build_and_keeps_diagnostics_local(self):
        with TemporaryDirectory() as work, patch.object(route,'ROOT',Path(work)), \
                patch.object(route.subprocess,'run') as launch:
            base=Path(work)/'build/post'
            base.mkdir(parents=True)
            (base/'oblivion.wasm').write_bytes(b'fixture')
            sha=hashlib.sha256(b'fixture').hexdigest()
            (base/'objects.json').write_text(json.dumps(dict(wasm=dict(sha256=sha))))
            trace=dict(build=dict(wasmSha256=sha,sceneSwaps=124),stop=dict(reason='unmapped',pc=1234))
            raw=json.dumps(trace).encode()
            first=route.keep_trace(raw)
            second=route.keep_trace(raw)
            self.assertNotEqual(first,second)
            self.assertEqual(first.parent,base.parent)
            self.assertEqual(first.stat().st_mode&0o077,0)
            with self.assertRaisesRegex(ValueError,'unmapped.*124'):
                route.check_trace(first)
            trace['stop']['reason']='player route collected'
            second.write_text(json.dumps(trace))
            with patch.object(route,'verify',return_value={'ok':True}) as verify:
                self.assertEqual(route.check_trace(second,destination='camp'),{'ok':True})
                verify.assert_called_once_with(trace,False,destination='camp',paths=None)
            with patch.object(route,'verify',side_effect=ValueError('bad transition')):
                with self.assertRaisesRegex(ValueError,'bad transition.*124'):
                    route.check_trace(second)
            trace['build']['wasmSha256']='0'*64
            second.write_text(json.dumps(trace))
            with self.assertRaisesRegex(ValueError,'different Wasm'):
                route.check_trace(second)
            (base/'oblivion.wasm').write_bytes(b'changed')
            with self.assertRaisesRegex(ValueError,'stale continuous'):
                route.check_trace(first)
            self.assertEqual(first.read_bytes(),raw)
            launch.assert_not_called()


class LivePassage(unittest.TestCase):
    def test_stop_distinguishes_death_from_unmapped(self):
        stop=dict(reason='unmapped',pc=0x800000,site=0x401000,registers=[1,2])
        self.assertEqual(route_stop(dict(stop=stop)),
                         dict(reason='unmapped',pc=0x800000,site=0x401000,sceneSwaps=0))
        leg=dict(changes=[dict(n=1776,playerState=1),dict(n=1833,playerState=2)],
                 reached=[dict(node=253)],attacks=[dict(n=663)])
        result=route_stop(dict(stop=dict(reason='incomplete cavern entry'),
                               build=dict(cavern=leg,sneak=dict(changes=[]))))
        self.assertEqual(result['playerDownAt'],1776)
        self.assertEqual(result['section'],'cavern')
        self.assertEqual(result['lastNode'],253)
        self.assertEqual(result['lastAttack'],663)

    def test_unopened_gear_reports_the_last_loot_target(self):
        leg=dict(changes=[dict(n=2448,menus=[1004])],aim=[[5938,241,0,0,'0x3c26f']],
                 bend=dict(steps=[dict(node=72)]))
        result=route_stop(dict(stop=dict(reason='no equipped HUD before breach'),
                               build=dict(pitGear=dict(changes=[]),pitLoot=leg)))
        self.assertEqual(result['section'],'pitLoot')
        self.assertEqual(result['aim'],dict(n=5938,distance=241,target='0x3c26f'))
        self.assertEqual(result['bend'],[72])

    def test_detour_flags_require_all_previous_segments(self):
        self.assertFalse(includes(None,'fire'))
        self.assertFalse(includes('tripwire','fire'))
        self.assertFalse(includes('logs','chest'))
        self.assertTrue(includes('chest','tripwire'))
        self.assertTrue(includes('fire','sneak'))
        self.assertEqual([FLAGS[s] for s in STEPS[5:11]],['--tripwire-walk','--fire-walk','--push-logs',
                                                        '--loot-chest','--camp-walk','--enter-subterrane'])
        self.assertEqual([FLAGS[s] for s in STEPS[11:]],['--ambush-walk','--meet-emperor','--choose-sign'])
        self.assertTrue(includes('birthsign','subterrane'))
        self.assertFalse(includes('subterrane','ambush'))
        self.assertTrue(includes('subterrane','chest'))
        self.assertFalse(includes('chest','camp'))

    def test_ambush_stop_omits_dialogue_and_tracks_live_progress(self):
        leg=dict(changes=[dict(n=2850,cg=44,mq=82,id=0x22288,menus=[1032])],
                 meeting=dict(events=['private']),sign=dict(clicks=[12,34]))
        result=route_stop(dict(stop=dict(reason='unexpected sign'),build=dict(ambush=leg)))
        self.assertEqual(result['section'],'ambush')
        self.assertEqual(result['conversationEvents'],1)
        self.assertEqual(result['signClicks'],2)
        self.assertNotIn('private',str(result))

    def test_fire_stop_reports_the_trajectory_instead_of_prior_combat(self):
        leg=dict(trail=[dict(n=888,dead=1),dict(n=901,dead=2)],reached=[dict(node=69)])
        result=route_stop(dict(stop=dict(reason='player fell'),build=dict(fire=leg)))
        self.assertEqual(result['playerDownAt'],888)
        self.assertEqual(result['section'],'fire')
        self.assertEqual(result['lastNode'],69)

    def test_diagnostic_distinguishes_a_post_loot_popup_from_an_empty_chest(self):
        leg=dict(trail=[dict(n=2250,dead=0,fire=0)],logs=dict(changes=[dict(dead=[0,2],rolling=2)]),
                 chest=dict(opened=1552,click=1572,closed=1631,aim=['unrelated'],
                            changes=[dict(n=1938,count=3,source=0,menus=[1004,1011])]))
        result=route_stop(dict(stop=dict(reason='player route collected'),build=dict(fire=leg)))
        self.assertEqual(result['runners'],[0,2])
        self.assertEqual(result['chest'],dict(opened=1552,click=1572,closed=1631,remaining=0,carried=3,
                                              menus=[1004,1011],lastChange=1938,samples=0))
        self.assertNotIn('playerDownAt',result)

    def setUp(self):
        row=dict(cg=20,mq=10,open=False,menus=[1004],player=[1,2,3])
        prison=dict(resumed=False,start=3500,polls=2,frames=[dict(row,n=4600,ms=1000)])
        pit=dict(resumed=False,start=0,polls=0,frames=[dict(row,n=0,ms=1050),dict(n=3150)])
        self.data=dict(newGame=dict(entry='0x51e6e0'),
                       quest=dict(selected=True,activeForm='0x1e723',controlsAt=114),
                       continuous=dict(prison=prison,pit=pit,pitAt=4601),
                       sceneSwaps=7865,player=[dict(frame=i) for i in range(86,7866)])

    def test_input_origin_is_relative_to_quest_controls(self):
        self.assertEqual(handoff(self.data),4715)

    def test_reject_restart_duplicate_frame_or_skipped_handoff(self):
        for mutate in (lambda b:b['newGame'].update(resume=True),
                       lambda b:b['continuous']['pit'].update(resumed=True),
                       lambda b:b['continuous'].update(pitAt=4602),
                       lambda b:b['continuous']['pit']['frames'][0].update(cg=19),
                       lambda b:b['continuous']['pit']['frames'][0].update(player=[1,2,25]),
                       lambda b:b['player'][400].update(frame=485)):
            b=copy.deepcopy(self.data)
            mutate(b)
            with self.assertRaises(ValueError):
                handoff(b)

    def wall(self):
        b=self.data
        chain=b['continuous']
        chain['pit']['frames'][-1].update(cg=30,mq=28,player=[3,4,5],ms=2000,menus=[1004],open=False)
        current=dict(chain['pit']['frames'][-1],n=0,ms=2010)
        chain.update(wallAt=7752,wall=dict(start=0,polls=0,resumed=False,frames=[current,dict(n=2100)]))
        b['sceneSwaps']+=2101
        b['player'].extend(dict(frame=i) for i in range(7866,b['sceneSwaps']+1))
        self.assertEqual(handoff(b),4715)
        return current

    def test_second_handoff_preserves_player_and_quest(self):
        current=self.wall()
        b=self.data
        current.update(mq=10)
        with self.assertRaises(ValueError):
            handoff(b)

    def test_wait_for_equipment_before_finishing_at_a_sample_boundary(self):
        b=self.data
        pit=b['continuous']['pit']
        pit['settled']=3375
        pit['frames'][-1]['n']=3375
        b['pitGear']=dict(hud=3261)
        b['sceneSwaps']+=225
        b['player'].extend(dict(frame=i) for i in range(7866,b['sceneSwaps']+1))
        self.assertEqual(handoff(b),4715)
        b['pitGear']['hud']=3276
        with self.assertRaisesRegex(ValueError,'early pit'):
            handoff(b)
        b['pitGear']['hud']=3261
        pit['settled']=3374
        with self.assertRaisesRegex(ValueError,'incomplete pit'):
            handoff(b)

    def test_third_handoff_rejects_teleport_save_open_prompt_and_repeated_frame(self):
        self.wall()
        b=self.data
        chain=b['continuous']
        row=dict(cg=30,mq=52,player=[4,5,6],menus=[1004],ms=10000)
        chain['wall']['frames'][-1].update(row)
        start=dict(row,n=0,ms=10010)
        chain.update(magicAt=9853,magic=dict(start=0,polls=0,resumed=False,frames=[start,dict(n=4200)]))
        first=b['sceneSwaps']+1
        b['sceneSwaps']+=4201
        b['player'].extend(dict(frame=i) for i in range(first,b['sceneSwaps']+1))
        self.assertEqual(handoff(b),4715)
        for target,key,value in ((start,'player',[7,8,9]),(start,'menus',[1004,1011]),
                                 (chain,'magicAt',9852),(chain['magic'],'polls',2),
                                 (chain['magic'],'resumed',True),(start,'ms',10000)):
            original=target[key]
            target[key]=value
            with self.assertRaisesRegex(ValueError,'live tutorial'):
                handoff(b)
            target[key]=original

    def test_demand_excludes_next_sample_zero_and_retains_original_trace(self):
        intervals=[0]*59+[3,7]+[2]*60
        b=dict(presents=141,startPresent=20,passage=dict(frames=[dict(n=0),dict(n=60)]),
               pageReuse=dict(pageBytes=65536,unique=140,
                              firstUse=dict(pending=0,baseline=10,intervals=intervals)))
        before=copy.deepcopy(b)
        wall=before_next_segment(b,b['passage'])
        self.assertEqual(page_demand(wall)['samplePages'],3)
        self.assertEqual(page_demand(wall)['processPages'],13)
        self.assertEqual(page_demand(b)['samplePages'],120)
        self.assertEqual(b,before)

    def test_landing_and_cavern_boundaries_keep_stage_position_and_input_origin(self):
        base=dict(cg=30,player=[1,2,3],menus=[1004])
        for prior,leg,expected,n,mq in [('magic','cavern',4200,4500,52),('magic','cavern',4200,4500,72),
                                        ('cavern','sneak',4500,1100,76),('cavern','sneak',4500,4500,76),
                                        ('sneak','fire',4500,2250,82),('fire','camp',2250,8700,82),
                                        ('camp','ambush',8700,6150,82),('fire','camp',2250,12000,82),
                                        ('camp','ambush',12000,6150,82)]:
            earlier=dict(base,n=expected,ms=1234,mq=mq)
            later=dict(base,n=0,ms=1240,mq=mq)
            cp=dict(start=0,resumed=False,polls=0,frames=[later,dict(n=n)])
            chain={prior:dict(frames=[earlier]),prior+'At':100,leg:cp,leg+'At':101+expected}
            def check():
                return cell_transition(chain,prior,leg,expected,(n,),(mq,))
            self.assertEqual(check(),n+1)
            for obj,key,value in [(earlier,'mq',0),(later,'menus',[1004,1011]),(cp,'resumed',True),
                                  (cp,'polls',2),(chain,leg+'At',100+expected),(later,'player',[1,2,5])]:
                original=obj[key]
                obj[key]=value
                with self.assertRaises(ValueError):
                    check()
                obj[key]=original

    def test_hall_inventory_and_dead_actors_survive_three_entry_samples(self):
        prior=dict(cg=30,mq=72,stages=[34,52,72],kills=9)
        items=[dict(id=1,count=1,equipped=True)]
        row=dict(prior,menus=[1004],player=[1,2,3],dead=[2,0],items=copy.deepcopy(items),
                 id=0x22ff6,back=0x2485c)
        samples=[dict(row,n=n) for n in (0,25,100)]
        b=dict(continuous=dict(cavern=dict(samples=samples)))
        def check():
            return entry_samples(b,'cavern',prior,items,cell=0x22ff6,position=[1,2,3],dead=[2,0])
        self.assertEqual(check()['n'],100)
        for key,value in [('dead',[0,0]),('items',[]),('kills',8),('back',0),('id',0x380bd),('mq',52)]:
            original=samples[1][key]
            samples[1][key]=value
            with self.assertRaises(ValueError):
                check()
            samples[1][key]=original

    def test_equipment_matches_both_observed_captain_inventories(self):
        from tools.trace_continuous import carried_weapons
        for count in [0,1]:
            first=[dict(id=ref,source=n,count=0,equipped=False)
                   for ref,n in ((0x47abf,1),(0x66c44,count))]
            last=[dict(w,count=w['source'],source=0,equipped=i==0) for i,w in enumerate(first)]
            changes=[dict(weapons=first),dict(weapons=last)]
            self.assertEqual(carried_weapons(changes,0x47abf),[1,count])
            for field,value in [('count',1-count),('equipped',True),('source',1),('id',0x47abf)]:
                bad=copy.deepcopy(changes)
                bad[-1]['weapons'][1][field]=value
                with self.assertRaises(ValueError):
                    carried_weapons(bad,0x47abf)

    def test_pit_recovery_needs_a_continuous_return_to_the_same_ledge(self):
        from tools.trace_camp import check_return
        path=[[222,10,11,-711],[149,12,13,-691],[148,14,15,-682],[271,16,17,-449]]
        steps=[dict(n=i*30+5,node=node,x=x,y=y,z=z) for i,(node,x,y,z) in enumerate(path)]
        recovery=dict(start=steps[0].copy(),steps=steps)
        self.assertEqual(check_return(recovery,path)['arrival'],95)
        for key,value in [('node',271),('z',-441),('n',100),('x',111)]:
            bad=copy.deepcopy(recovery)
            bad['steps'][1][key]=value
            with self.assertRaises(ValueError):
                check_return(bad,path)

    def test_multi_leg_page_windows_do_not_capture_later_cell_loads(self):
        chain={k:dict(frames=[dict(n=0),dict(n=60)]) for k in ('wall','magic','cavern','sneak','fire','camp','ambush')}
        data=[1]*60+[8]+[2]*60+[9]+[3]*60+[10]+[4]*60+[11]+[5]*60+[12]+[6]*60+[13]+[7]*60
        b=dict(continuous=chain,presents=len(data),startPresent=0,pageReuse=dict(pageBytes=65536,unique=sum(data),
               firstUse=dict(pending=0,baseline=0,intervals=data)))
        for k,leg in enumerate(chain,1):
            self.assertEqual(page_demand(dict(through(b,leg),passage=chain[leg]))['samplePages'],60*k)

    def test_live_subterrane_requires_every_sample_and_the_remaining_potion(self):
        final=dict(cg=30,mq=82,kills=18,stages=[76,80,82])
        items=[dict(id=0x47abf,count=1,equipped=True)]
        rows=[dict(final,n=n,player=[1,2,3],id=0x22288,back=0x2485c,menus=[1004],
                   items=items+[dict(id=0x9310,count=1)]) for n in (8600,8650,8700)]
        leg=dict(samples=rows,travel=[final])
        travel=dict(hud=8231,finalPosition=[1,2,3])
        self.assertEqual(camp_arrival(leg,travel,items),rows[-1])
        extended=dict(leg,liveEnd=12000,samples=[dict(r,n=r['n']+3300) for r in rows])
        self.assertEqual(camp_arrival(extended,dict(travel,hud=10672),items)['n'],12000)
        for end in (8700,12100):
            with self.assertRaises(ValueError):
                camp_arrival(dict(extended,liveEnd=end),travel,items)
        for k,v in [('id',0x380bd),('back',0),('kills',17),('menus',[1004,1007]),('n',8600),
                    ('items',items+[dict(id=0x9310,count=3)]),('items',rows[0]['items'][1:]),
                    ('player',[3,2,3]),('stages',[76])]:
            bad=copy.deepcopy(leg)
            bad['samples'][1][k]=v
            with self.subTest(key=k),self.assertRaises(ValueError):
                camp_arrival(bad,travel,items)

    def test_patrol_autosave_requires_a_new_complete_non_quick_file(self):
        change=dict(swap=810,quick=False,result=1)
        event=dict(quick=False,handle=3,result=1)
        b=dict(saveRotation=[dict(change,op='delete',auto=False),dict(change,op='move',auto=True,backup=True)],
               saveOpens=[dict(swap=810,auto=True,result=3)],
               saveDigests={'autosave.ess':'a','autosave.bak':'b','quicksave.ess':'c'},
               saveIO=dict(writes=2,events=[
                   dict(event,op='WriteFile',tes4Signature=True,at=0,bytes=40,requested=40),
                   dict(event,op='WriteFile',at=40,bytes=10,requested=10),
                   dict(event,op='CloseHandle')]),
               slots=[dict(quick=False,bytes=50),dict(quick=True,bytes=100)],saveStats=dict(writers=0))
        self.assertEqual(patrol_save(b,810),dict(swap=810,bytes=50,writes=2,rotated=True))
        reopened=copy.deepcopy(b)
        reopened['saveOpens']=[dict(swap=810,auto=True,result=2,access=0x40000000,creation=2),
                               dict(swap=810,auto=True,result=3,access='0xc0000000',creation=3)]
        io=reopened['saveIO']
        io['events'].insert(0,dict(event,handle=2,at=0,op='CloseHandle'))
        io['events'][-1:-1]=[dict(event,op='SetFilePointer',at=50,result=12),
                             dict(event,op='WriteFile',at=12,bytes=8,requested=8)]
        io['writes']=3
        self.assertEqual(patrol_save(reopened,810),dict(swap=810,bytes=50,writes=3,rotated=True))
        for mutate in (lambda v:v['saveOpens'][0].update(creation=3),
                       lambda v:v['saveIO']['events'][0].update(result=0),
                       lambda v:v['saveIO']['events'][0].update(op='ReadFile'),
                       lambda v:v['saveIO']['events'][-3].update(result=51),
                       lambda v:v['saveIO']['events'][-2].update(at=10)):
            bad=copy.deepcopy(reopened)
            mutate(bad)
            with self.assertRaises(ValueError):
                patrol_save(bad,810)
        for mutate in (lambda v:v['saveRotation'][1].update(swap=812),
                       lambda v:v['saveRotation'][1].update(backup=False),
                       lambda v:v['saveOpens'][0].update(auto=False),
                       lambda v:v['saveIO']['events'][1].update(at=45),
                       lambda v:v['saveIO']['events'][1].update(quick=True),
                       lambda v:v['saveIO']['events'].pop(),
                       lambda v:v['saveDigests'].update({'autosave.bak':'a'})):
            bad=copy.deepcopy(b)
            mutate(bad)
            with self.assertRaises(ValueError):
                patrol_save(bad,810)
