import json
import os
from pathlib import Path
import unittest

from tools.analyze.pe import REPORT
from tools.perf import sound_stages


class RiceReplay(unittest.TestCase):
    def test_cold_pressure(self):
        from tools.perf import music_wake, outdoor_io, turn_delays
        data = json.loads((REPORT/'outdoor-object-list-rice-clock-io3-120s-1920x1080-f7d07887f563-local.json').read_bytes())
        soak = data['reload']['soak']
        info = outdoor_io.evidence(data,'object-list')
        self.assertEqual(info['budget']['intervals'],6243)
        self.assertEqual(set(info['timing']['status'].values()),{'fail'})
        self.assertEqual(info['io']['peaks']['requestPeak100ms'],262144)
        self.assertEqual(data['reload']['music']['underruns'],0)
        self.assertEqual(music_wake.summarize(soak)['longest']['resumeUs'],189800)
        measured = sound_stages.analyze(data)
        self.assertEqual((measured['network'],measured['bytes']),(197,6290604))
        blocks = measured['blockedPolls']
        self.assertEqual(len(blocks),13)
        self.assertTrue(all(b['over'] for b in blocks))
        mixed, = [b for b in blocks if b['musicMatters']]
        self.assertEqual((mixed['frame'],mixed['sound'],mixed['music'],mixed['slots']),(1677,46,16,14))
        self.assertEqual(mixed['queueUs'],81600)
        self.assertEqual(len(turn_delays.stalls(soak)['wait']),8)

    def test_shared_recording(self):
        from tools.perf import music_shared, outdoor_io, turn_delays
        data = json.loads((REPORT/'outdoor-object-list-rice-shared-clock-io3-120s-1920x1080-f7d07887f563-local.json').read_bytes())
        game = data['reload']
        info = outdoor_io.evidence(data,'object-list')
        self.assertEqual(info['budget']['intervals'],5640)
        self.assertEqual(info['io']['peaks']['requestPeak1s'],2082232)
        self.assertEqual(set(info['timing']['status'].values()),{'fail'})
        stats = music_shared.summarize(game)
        self.assertEqual((stats['issued'],stats['early'],game['music']['underruns']),(101,40,0))
        self.assertEqual(stats['shared']['totalUs']+stats['normal']['totalUs'],111560)
        stalls = turn_delays.stalls(game['soak'])
        self.assertFalse(stalls['music'])
        self.assertEqual((len(stalls['wait']),len(stalls['residual'])),(10,3))
        measured = sound_stages.analyze(data)
        self.assertEqual((measured['network'],measured['bytes']),(196,6082443))
        self.assertEqual(len(measured['blockedPolls']),11)
        self.assertFalse(any(row['music'] for row in measured['blockedPolls']))

    def test_shared_pressure_hooks_compose(self):
        from tests.test_music_wake import modules
        from tools.perf import music_shared, sound_reads, sound_timing
        from tools.analyze.pe import ROOT
        import subprocess
        routes = modules()
        names = [sound_reads.ASSETS,music_shared.WORKER,
                 *['/web/'+n+'.mjs' for n in sound_timing.ROUTES+('r2/pacing',)]]
        for name in names:
            routes[name] = 'text/javascript',(ROOT/name[1:]).read_bytes
        music_shared.instrument(routes)
        sound_reads.instrument(routes)
        sound_timing.instrument(routes,pressure=True)
        for _,read in routes.values():
            subprocess.run(['node','--check','--input-type=module'],input=read(),check=True)
        soak = routes[sound_timing.path_resume.SOAK][1]()
        for key in (b'soundBlocks:',b'sharedTurns:',b'musicWakes:'):
            self.assertIn(key,soak)

    @unittest.skipUnless(os.environ.get('REOBLIVION_RICE_PACKS'), 'needs verified local Rice release')
    def test_same_requests(self):
        from tools.perf import rice_replay
        root = Path(os.environ['REOBLIVION_RICE_PACKS'])
        data = json.loads((REPORT/'outdoor-object-list-compact-clock-io3-120s-1920x1080-f7d07887f563-local.json').read_bytes())
        result = rice_replay.compare(data,root)
        self.assertEqual((result['pages'],result['unique'],result['improved']),(181,181,176))
        self.assertEqual((result['compact']['bytes'],result['rice']['bytes']),(6452764,5602048))
        self.assertEqual(result['fit'],{75:dict(bytes=184934,charged=200704,earlyBytes=0,earlyPages=0)})
        self.assertEqual(result['rice']['over'],result['compact']['over'][1:])
        self.assertEqual(result['rice']['earlyBytes'],533890)
        with self.assertRaisesRegex(ValueError,'unknown observed release'):
            data['reload']['assets']['release'] = {}
            rice_replay.compare(data,root)
