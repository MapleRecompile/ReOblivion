import copy
import unittest

from tools.trace_continuous import handoff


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

    def test_second_handoff_preserves_player_and_quest(self):
        b=self.data
        chain=b['continuous']
        chain['pit']['frames'][-1].update(cg=30,mq=28,player=[3,4,5],ms=2000,menus=[1004],open=False)
        current=dict(chain['pit']['frames'][-1],n=0,ms=2010)
        chain.update(wallAt=7752,wall=dict(start=0,polls=0,resumed=False,frames=[current,dict(n=2100)]))
        b['sceneSwaps']+=2101
        b['player'].extend(dict(frame=i) for i in range(7866,b['sceneSwaps']+1))
        self.assertEqual(handoff(b),4715)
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
