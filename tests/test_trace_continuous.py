import copy
import unittest

from tools.trace_continuous import before_next_segment,handoff,page_demand


class LivePassage(unittest.TestCase):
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
