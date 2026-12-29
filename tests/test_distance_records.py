"""Validate the distance trial independently of the original camera position."""
import json
from math import dist
import unittest

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT
from tools.perf import ini_soak,lock_cache,lock_soak,opt_soak
from tools.perf.lean_engine import LEAN_COLD


def record(name):
    return json.loads((REPORT/f'{name}-120s-1920x1080-{LEAN_COLD[:12]}-local.json').read_bytes())


class DistanceRecords(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.data=record('distance')

    def test_four_standalone_windows(self):
        data=self.data
        game=data['reload']
        rows=game['soak']
        self.assertEqual(data['soakSeconds'],120)
        self.assertEqual(game['resolution'],'1920x1080')
        self.assertEqual(game['wasmSha256'],LEAN_COLD)
        self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
        self.assertFalse(game['fallback'])
        for key in ('batch','continuousBatch','mathBatch','asyncMusicStart'):
            self.assertIs(data[key],True)
        self.assertTrue(all(row['mode']=='poll' for row in rows))
        self.assertEqual(exterior.check_images(game,game['movement'],restart=True,pixels=1920*1080),
                         game['timing'])
        exterior.check_soak(game,{i:{} for i in range(len(rows))},120,1920*1080)
        exterior.check_batches(rows)
        self.assertEqual(json.loads(json.dumps(opt_soak.verify(data,'distance'))),data['summary']['frames'])
        self.assertEqual(lock_soak.verify(rows,timing=True,seconds=120)['locks'],data['summary']['locks'])
        self.assertEqual(ini_soak.workload(rows,seconds=120),data['ini']['windows'])

    def test_five_personal_ini_reads_and_no_writes(self):
        ini=self.data['ini']
        self.assertEqual(ini['preset'],'distance')
        targets=dict(grass=0,water=0,objects='1.0000',buildings=0,trees=0)
        self.assertEqual(ini['settings'].keys(),targets.keys())
        for tag,value in targets.items():
            setting=ini['settings'][tag]
            self.assertEqual((setting['reads'],setting['applied'],setting['writes']),(1,1,0))
            self.assertEqual(setting['effective'],value)
            event,=setting['events']
            self.assertEqual(event['stored'],'5.0000' if tag=='objects' else '1')
            self.assertEqual(event['effective'],value)

    def test_music_and_timed_page_receipts(self):
        game=self.data['reload']
        exterior.check_audio(game,restart=True)
        self.assertGreater(game['music']['asyncStarts'],0)
        self.assertLessEqual(game['music']['asyncStarts'],game['music']['opened'])
        rows=game['soak']
        exterior.frame_io_summary(rows)
        exterior.wake_summary(rows)
        # These are completed game pages, separate from network traffic.
        for before,after in zip(rows,rows[1:]):
            self.assertEqual(after['received']-before['received'],after['demand']['received'])
        timed=sum(row['demand']['received'] for row in rows[1:])
        self.assertEqual(rows[0]['received']+timed,game['assets']['received'])
        self.assertGreater(sum(r[6] for w in rows[1:] for r in w['demand']['rows']),0)

    def test_same_input_frames_do_not_qualify_as_a_matched_view(self):
        control=record('cold-spike-lean')
        a,b=control['reload'],self.data['reload']
        self.assertEqual(control['gate'],self.data['gate'])
        self.assertEqual(a['digests'],b['digests'])
        self.assertEqual(a['movement']['positions'][0][:2],b['movement']['positions'][0][:2])
        for key in ('down','up','polls','end'):
            self.assertEqual(a['movement'][key],b['movement'][key])
        self.assertLess(b['movement']['forward'],a['movement']['forward'])
        # The reduced-record comparison requires every horizontal offset
        # to be below 10. This run fails that criterion at every checkpoint.
        for original,trial in zip(a['soak'],b['soak'],strict=True):
            self.assertEqual(original['yaw'],trial['yaw'])
            self.assertGreaterEqual(dist(original['position'][:2],trial['position'][:2]),10)
