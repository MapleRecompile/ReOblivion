"""Audit the two 1080p camera runs using only the archived measurements."""
import json
from math import dist
import unittest

from tools import accept_exterior as exterior
from tools.analyze.pe import REPORT
from tools.perf import ini_soak,lock_cache,lock_soak,opt_soak
from tools.perf.lean_engine import LEAN_COLD


class ReducedRecords(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.runs={preset:json.loads((REPORT/f'{name}-120s-1920x1080-{LEAN_COLD[:12]}-local.json').read_bytes())
                  for preset,name in [('control','cold-spike-lean'),('combined','reduced')]}

    def test_matching_save_input_and_camera(self):
        control,reduced=self.runs.values()
        for key in ('gate','preparedWith'):
            self.assertEqual(control[key],reduced[key])
        a,b=control['reload'],reduced['reload']
        for key in ('browser','mode','digests','sizes','cell','stage','firstScene','before','after'):
            self.assertEqual(a[key],b[key],key)
        for key in ('down','up','polls','end'):
            self.assertEqual(a['movement'][key],b['movement'][key],key)
        self.assertEqual(a['movement']['positions'][0][:2],b['movement']['positions'][0][:2])
        for game in (a,b):
            rows=game['soak']
            self.assertEqual(game['resolution'],'1920x1080')
            self.assertFalse(game['fallback'])
            self.assertEqual(exterior.check_images(game,game['movement'],restart=True,pixels=1920*1080),
                             game['timing'])
            # RSS is already included in each recorded checkpoint.
            exterior.check_soak(game,{i:{} for i in range(len(rows))},120,1920*1080)
            self.assertEqual([round(v,3) for v in rows[0]['position']],game['movement']['positions'][-1])
            self.assertGreater(len({row['yaw'] for row in rows}),1)
        # Movement uses the same input frames but depends on elapsed time.
        # Compare heading and the outdoor check's horizontal drift tolerance.
        for first,second in zip(a['soak'],b['soak'],strict=True):
            self.assertEqual(first['yaw'],second['yaw'])
            self.assertLess(dist(first['position'][:2],second['position'][:2]),10)

    def test_same_engine_and_modes_with_effective_graphics_settings(self):
        for preset,data in self.runs.items():
            with self.subTest(preset=preset):
                game=data['reload']
                self.assertEqual(game['wasmSha256'],LEAN_COLD)
                self.assertEqual(data['sidecarSha256'],lock_cache.DIGEST)
                self.assertEqual(data['soakSeconds'],120)
                for key in ('batch','continuousBatch','mathBatch','asyncMusicStart'):
                    self.assertIs(data[key],True)
                rows=game['soak']
                self.assertTrue(all(row['mode']=='poll' for row in rows))
                exterior.check_batches(rows)
                self.assertEqual(json.loads(json.dumps(opt_soak.verify(data,preset))),data['summary']['frames'])
                self.assertEqual(lock_soak.verify(rows,timing=True,seconds=120)['locks'],data['summary']['locks'])
                self.assertEqual(ini_soak.workload(rows,seconds=120),data['ini']['windows'])
                for key,stored in [('grass','1'),('water','1'),('objects','5.0000')]:
                    setting=data['ini']['settings'][key]
                    self.assertGreater(setting['reads'],0)
                    self.assertEqual(setting['writes'],0)
                    self.assertTrue(all(e['stored']==stored for e in setting['events']))
                    target=stored if preset=='control' else ini_soak.SETTINGS[key][2]
                    self.assertEqual(str(setting['effective']),target)

    def test_audio_and_game_page_bytes_during_camera_turns(self):
        for preset,data in self.runs.items():
            with self.subTest(preset=preset):
                game=data['reload']
                exterior.check_audio(game,restart=True)
                self.assertGreater(game['music']['asyncStarts'],0)
                self.assertLessEqual(game['music']['asyncStarts'],game['music']['opened'])
                rows=game['soak']
                exterior.frame_io_summary(rows)
                exterior.wake_summary(rows)
                # Page completions during the timed run exclude Continue and
                # warmup. They do not measure compressed network transfers.
                for before,after in zip(rows,rows[1:]):
                    self.assertEqual(after['received']-before['received'],after['demand']['received'])
                timed=sum(row['demand']['received'] for row in rows[1:])
                self.assertEqual(rows[0]['received']+timed,game['assets']['received'])
                self.assertGreater(sum(r[6] for w in rows[1:] for r in w['demand']['rows']),0)
