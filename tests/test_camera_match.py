from copy import deepcopy
import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import approach,camera_match,opt_soak


def record(name):
    return json.loads((REPORT/f'{name}-120s-1920x1080-76eefdad55d6-local.json').read_bytes())


class CameraMatch(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.control=record('cold-spike-lean')

    def reject(self,trial,reason):
        result=camera_match.compare(self.control,trial)
        self.assertFalse(result['comparable'])
        self.assertIn(reason,result['reasons'])
        self.assertNotIn('delta',result)
        return result

    def test_archived_camera_turns_with_different_presets(self):
        result=camera_match.compare(self.control,record('reduced'))
        self.assertTrue(result['comparable'])
        self.assertEqual(result['presets'],['control','combined'])
        self.assertEqual(result['paced'],[False,False])
        self.assertAlmostEqual(result['maxXY'],8.189322465)
        self.assertAlmostEqual(result['delta']['fps'],6.951959649)
        self.assertAlmostEqual(result['delta']['p99Ms'],-4.401)
        distant=self.reject(record('distance'),'horizontal drift')
        self.assertEqual(len(distant['xy']),5)
        for value in distant['xy']:
            self.assertAlmostEqual(value,30.268695193)

    def test_strict_ten_unit_boundary_includes_the_start_and_later_checkpoints(self):
        trial=deepcopy(self.control)
        game=trial['reload']
        game['movement']['positions'][0][0]+=10
        self.assertEqual(self.reject(trial,'horizontal drift')['startXY'],10)
        game['movement']['positions'][0][0]-=10
        for row in game['soak']:
            row['position'][0]+=9.5
        game['movement']['positions'][-1][0]=round(game['soak'][0]['position'][0],3)
        self.assertTrue(camera_match.compare(self.control,trial)['comparable'])
        game['soak'][3]['position'][0]+=.5
        self.assertEqual(self.reject(trial,'horizontal drift')['xy'],[9.5,9.5,9.5,10,9.5])

    def test_unmatched_inputs_suppress_all_deltas(self):
        for reason in ['gate','browser','fallback','digests','polls','yaw','windows']:
            with self.subTest(reason=reason):
                trial=deepcopy(self.control)
                game=trial['reload']
                if reason=='gate':
                    trial['gate']='other'
                elif reason=='browser':
                    game['browser']='other'
                elif reason=='fallback':
                    game['fallback']=True
                elif reason=='digests':
                    game['digests']['quicksave.ess']='0'*64
                elif reason=='polls':
                    game['movement']['polls']+=1
                elif reason=='yaw':
                    game['soak'][-1]['yaw']+=.01
                else:
                    trial['soakSeconds']=60
                    game['soak']=game['soak'][:3]
                    trial['summary']=opt_soak.metrics([r for w in game['soak'][1:] for r in w['frameRows']])
                self.reject(trial,reason)

    def test_verify_raw_intervals_even_if_camera_matches(self):
        trial=deepcopy(self.control)
        trial['reload']['soak'][2]['frameRows'][0][0]=0
        with self.assertRaisesRegex(ValueError,'invalid frame rows'):
            camera_match.compare(self.control,trial)

    def test_pacing_required_on_both_or_neither_and_recomputed(self):
        trial=deepcopy(self.control)
        game=trial['reload']
        game['approach']=dict(periodMs=50,elapsedUs=[i*50000 for i in range(37)])
        trial['summary']['approach']=approach.verify(game)
        self.reject(trial,'approach')
        other=deepcopy(trial)
        self.assertTrue(camera_match.compare(other,trial)['comparable'])
        game['approach']['elapsedUs'][-1]+=500
        with self.assertRaisesRegex(ValueError,'inconsistent approach summary'):
            camera_match.compare(other,trial)
        game['approach']['elapsedUs'][-1]=0
        with self.assertRaisesRegex(ValueError,'invalid approach timing'):
            camera_match.compare(other,trial)
