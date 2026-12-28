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
