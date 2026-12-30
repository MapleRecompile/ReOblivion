import json
import subprocess
import unittest
from copy import deepcopy

from tools.analyze.pe import REPORT, ROOT
from tools.perf import outdoor_io, quick_soak


class OutdoorIO(unittest.TestCase):
    def test_install_uses_only_requested_files(self):
        name = '/tests/host/exterior_soak.mjs'
        routes = {
            name: ('text/javascript', (ROOT/name[1:]).read_bytes),
            '/profile': ('application/json', lambda: b'{"files":[{"bytes":68192}],"frameIO":true}'),
            '/asset/0/1': ('binary', lambda: self.fail('read before demand')),
        }
        quick_soak.audio_routes(routes)
        config = json.loads(routes['/profile'][1]())
        self.assertEqual((config['ioWindow'], config['pace']), (3, 'balanced-audio'))
        for key in ('cachedReads', 'persistent', 'ioWorker', 'frameIO'):
            self.assertIs(config[key], True)
        self.assertIn('/asset/'+config['assetVersion']+'/0/1', routes)
        self.assertNotIn('/asset/0/1', routes)
        self.assertIn(b'pageIO:', routes[name][1]())
        for module in ('play-page-cache', 'worker-assets', 'page-worker', 'play-pacing'):
            self.assertTrue(routes['/web/'+module+'.mjs'][1]())

    def test_page_arriving_during_readback_stays_in_next_window(self):
        code = """import assert from 'node:assert/strict';
let received=0,start=0;
const source={stats:()=>({received})};
const pages={take(){const delta=received-start;start=received;return delta;}};
const records=[];
async function checkpoint(record){records.push(record);}
async function play(){
  function sample() {return {received:source.stats().received};}
  await checkpoint(sample());
  for (let i=0;i<2;i++) {
    received+=32;
    const demand=pages?.take();
    await Promise.resolve().then(()=>{received+=65536;});
    await checkpoint({...sample(),demand});
  }
}
await play();
assert.deepEqual(records.map(r=>r.pageIO.received),[0,32,65600]);
for (let i=1;i<3;i++) {
  assert.equal(records[i].received-records[i-1].received,records[i].demand);
}
assert.equal(received-records.at(-1).received,65536);
"""
        subprocess.run(['node', '--input-type=module'], input=quick_soak.receipt_snapshots(code),
                       text=True, check=True)
        with self.assertRaisesRegex(ValueError, 'missing receipt hook'):
            quick_soak.receipt_snapshots(code.replace('pages?.take()', 'pages.take()'))

    def test_active_windows_and_transfer_budget(self):
        def point(n):
            return dict(received=n*65536, hits=n, resident=dict(reads=n, bytes=n*65536),
                readWindow=dict(width=3, batches=1, overlapped=1),
                ioWorker=dict(requests=n, responses=n, errors=0, pending=0, transferred=n*65536),
                pace=dict(profile='balanced-audio', rate=2097152, cancelled=0,
                          requested=(n-1)*65536, arrived=(n-1)*65536, cachedBytes=65536,
                          requestPeak100ms=262144, requestPeak1s=393216,
                          disk=dict(available=True, hits=0, bytes=0, written=1, queued=0, invalid=0)))
        data = dict(assets=point(7), soak=[dict(frame=i*1000, pageIO=point(i+3), received=(i+3)*65536,
                        demand=dict(received=65536)) for i in range(5)])
        report = outdoor_io.traffic(data)
        self.assertEqual(report['start']['requested'], 131072)
        self.assertEqual([x['requested'] for x in report['windows']], [65536]*4)
        self.assertEqual(report['drain']['received'], 0)
        for path, value in [(('received',), 1), (('pageIO','pace','requestPeak100ms'), 262145),
                            (('pageIO','pace','requested'), 0), (('pageIO','readWindow','width'), 1),
                            (('demand','received'), 0)]:
            changed = deepcopy(data)
            current = changed['soak'][2]
            for key in path[:-1]:
                current = current[key]
            current[path[-1]] = value
            with self.assertRaises(ValueError):
                outdoor_io.traffic(changed)

    def test_recorded_clock_io(self):
        data = json.loads((REPORT/'path-clock-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        result = outdoor_io.evidence(data)
        self.assertEqual(result['clock']['frame'], 5677)
        self.assertEqual(result['io']['start']['requested'], 215302721)
        self.assertEqual(result['io']['start']['disk'], 1245184)
        self.assertEqual([w['requested'] for w in result['io']['windows']],
                         [5659419, 2621440, 2949120, 2293760])
        self.assertEqual(result['budget']['received'], 13523739)
        self.assertEqual(result['io']['peaks']['requestPeak100ms'], 262144)
        self.assertEqual(result['io']['peaks']['arrivalPeak100ms'], 327680)
        self.assertEqual(data['reload']['music']['underruns'], 0)
        with self.assertRaisesRegex(ValueError, 'unexpected player build'):
            outdoor_io.evidence(data, 'cold')

    def test_timed_promotions_are_a_subset(self):
        row = dict(timedPromotions=1, parks=[[1, 100, 0], [2, 2000, 1]])
        self.assertEqual(outdoor_io.timer_counts([{}, row]), [1])
        for n in (True, -1, 2):
            with self.assertRaisesRegex(ValueError, 'timed promotion'):
                outdoor_io.timer_counts([{}, dict(row, timedPromotions=n)])

    def test_paced_music_and_sound_burst(self):
        from tools.perf import camera_match, path_resume, path_trial, sound_reads
        baseline, trial = [json.loads((REPORT/name).read_bytes()) for name in (
            'outdoor-cold-io3-120s-1920x1080-76eefdad55d6-local.json',
            'outdoor-cold-timer-io3-120s-1920x1080-76eefdad55d6-local.json')]
        for data, expected, over in ((baseline, 14346700, 13), (trial, 15663104, 4)):
            checked = outdoor_io.evidence(data, 'cold')
            self.assertEqual(checked['budget']['received'], expected)
            self.assertEqual(sum(w['requested'] for w in checked['io']['windows']), expected)
            self.assertEqual(data['musicResume']['over20ms'], over)
            self.assertEqual(data['reload']['music']['underruns'], 0)
        self.assertEqual(outdoor_io.timer_counts(trial['reload']['soak']), [9, 10, 10, 8])
        with path_resume.lighting(True), path_trial.configuration('1'):
            self.assertTrue(camera_match.compare(baseline, trial)['comparable'])
        self.assertEqual(sound_reads.summarize(trial), dict(reads=93, frames=34, longestUs=109200))
        burst = trial['pathTrial']['slowest']
        self.assertEqual((burst['frame'], burst['waitMs']), (500, 317.9))
        window = trial['reload']['soak'][1]['demand']
        rows = [r for r in window['soundReads'] if r[1] == burst['frame']]
        self.assertEqual([r[-1] for r in rows], [3, 2, 2, 2, 3, 2])
        self.assertEqual(next(r[4] for r in window['rows'] if r[0] == 500), 14*65536)

    def test_packed_scene_and_engine_share_request_limits(self):
        from tools.perf import camera_match, path_resume, path_trial, sound_reads
        data = json.loads((REPORT/'outdoor-cold-timer-delta-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        raw = json.loads((REPORT/'outdoor-cold-timer-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        game = data['reload']
        actual = outdoor_io.evidence(data, 'cold')
        self.assertEqual(sound_reads.summarize(data), dict(reads=88, frames=41, longestUs=108000))
        self.assertEqual(actual['timers'], [8, 7, 9, 5])
        self.assertEqual(game['music']['underruns'], 0)
        with path_resume.lighting(True), path_trial.configuration('1'):
            self.assertTrue(camera_match.compare(raw, data)['comparable'])
        io = actual['io']
        self.assertEqual(io['start']['requested'], 195213218)
        self.assertEqual([w['requested'] for w in io['windows']], [2819724, 3798760, 1917091, 1800105])
        self.assertEqual(io['total']['requested'], 205548898)
        self.assertEqual(sum(w['diskIndexes'] for w in io['windows']), 41984)
        self.assertEqual(actual['budget']['received'], 14807960)
        self.assertEqual(io['peaks']['requestPeak1s'], 2005012)
        self.assertEqual(game['assets']['pace']['engine']['requested'], 16237830)
        game['assets']['ranges']['payload'] += 1
        with self.assertRaisesRegex(ValueError, 'packed totals'):
            outdoor_io.traffic(game)
        game['assets']['ranges']['payload'] -= 1
        game['assets']['release']['catalog'] = '0'*64
        with self.assertRaisesRegex(ValueError, 'asset release'):
            outdoor_io.traffic(game)

    def test_background_memory_sampling_during_balanced_audio_run(self):
        from tools import accept_exterior
        name = 'outdoor-cold-async-rss-io3-120s-1920x1080-76eefdad55d6-local.json'
        data = json.loads((REPORT/name).read_bytes())
        game = data['reload']
        rows = game['soak']
        accept_exterior.check_soak(game, {i: {} for i in range(5)}, 120, 1920*1080)
        result = outdoor_io.evidence(data, 'cold')
        self.assertEqual(result['timing']['intervals'], 5902)
        self.assertEqual(result['io']['total']['requested']-result['io']['start']['requested'], 14417920)
        self.assertEqual(game['music']['underruns'], 0)
        for row in rows:
            self.assertGreater(row['rssSampleMs'], 0)
            self.assertGreaterEqual(row['rssQueueMs'], 0)
            self.assertGreater(row['processes'], 1)
        # Each first interval includes the response for the preceding sample.
        for prev, cur in zip(rows, rows[1:]):
            self.assertLess(cur['boundary']['progressMs'], prev['rssSampleMs'])
        self.assertEqual(data['pathTrial']['mostLocks']['locks'], 95250)
        self.assertEqual(data['pathTrial']['mostLocks']['waitMs'], 0)

    def test_fixed_compose_separates_sound_wait_and_peak_locks(self):
        data = json.loads((REPORT/'outdoor-compose-timer-io3-120s-1920x1080-6fcf1f2d509b-local.json').read_bytes())
        run = outdoor_io.evidence(data, 'compose')
        self.assertEqual(run['budget']['intervals'], 4779)
        self.assertAlmostEqual(run['excess']['withoutPages']['residualAtMost50Ms'], 31997.027, places=3)
        self.assertEqual(run['timing']['metrics']['worst10sFps'], [34.2, 34.2])
        self.assertTrue(all(v == 'fail' for v in run['timing']['status'].values()))
        self.assertEqual(run['io']['peaks']['requestPeak1s'], 2 << 20)
        self.assertEqual(run['io']['peaks']['requestPeak100ms'], 256 << 10)
        self.assertEqual(data['reload']['music']['underruns'], 0)
        frames = {row[0]: row[1:] for sample in data['reload']['soak'][1:] for row in sample['demand']['rows']}
        self.assertEqual(frames[435], [293100, 255800, 200, 786432, 0, 0, 0])
        self.assertEqual(frames[data['pathTrial']['mostLocks']['frame']], [218700, 0, 2000, 0, 0, 0, 0])
        with self.assertRaisesRegex(ValueError, 'unexpected player build'):
            outdoor_io.evidence(data, 'cold')

    def test_combined_transform_real_frame_and_music_budget(self):
        data = json.loads((REPORT/'outdoor-combined-transform-timer-io3-120s-1920x1080-16ad377fe41f-local.json').read_bytes())
        result = outdoor_io.evidence(data, 'combined-transform')
        self.assertEqual(result['timing']['intervals'], 6028)
        self.assertEqual(result['timing']['metrics']['worst10sFps'], [47.1, 47.1])
        tail = result['tail']
        self.assertEqual((tail['count'], tail['rawWithPages'], tail['residualWithPages']), (61, 31, 5))
        self.assertEqual((tail['overlap'], tail['longestResidualFrame']), (32, 3002))
        self.assertAlmostEqual(tail['residualGapMs'], 1715.430, places=3)
        self.assertEqual(result['budget']['received'], 14416876)
        self.assertEqual(result['io']['start']['requested'], 214778433)
        self.assertEqual(result['io']['peaks']['requestPeak100ms'], 256 << 10)
        self.assertEqual(data['reload']['music']['underruns'], 0)
        samples = data['reload']['soak'][1:]
        slow = [p for sample in samples for p in sample['parks'] if p[1]>20000]
        rows = {row[0]: row for sample in samples for row in sample['demand']['rows']}
        self.assertEqual(len(slow), 6)
        self.assertEqual(sum(bool(rows[p[0]][6]) for p in slow if p[0] in rows), 3)
        self.assertEqual(rows[5954], [5954, 262901, 0, 239400, 0, 0, 65536, 0])
        self.assertEqual(rows[5192], [5192, 149100, 0, 400, 0, 0, 0, 0])
        with self.assertRaisesRegex(ValueError, 'unexpected player build'):
            outdoor_io.evidence(data, 'compose')

    def test_seven_path_audio_deadline_and_reranked_tail(self):
        data = json.loads((REPORT/'outdoor-seven-audio-deadline-io3-120s-1920x1080-16ad377fe41f-local.json').read_bytes())
        run = outdoor_io.evidence(data, 'combined-transform')
        self.assertEqual(run['budget']['intervals'], 5981)
        self.assertEqual(run['budget']['received'], 14734775)
        self.assertEqual(run['io']['start']['requested'], 215827009)
        self.assertEqual(run['io']['peaks']['requestPeak100ms'], 256 << 10)
        self.assertEqual(run['io']['peaks']['requestPeak1s'], 2 << 20)
        music = data['reload']['music']
        self.assertEqual((music['underruns'], music['minLeadMs']), (0, 2654))
        tail = run['tail']
        self.assertAlmostEqual(1e6 * tail['count'] / tail['rawUs'], run['timing']['metrics']['low1Fps'][0])
        self.assertEqual((tail['rawWithPages'], tail['residualWithPages'], tail['overlap']), (29, 4, 29))
        self.assertAlmostEqual(tail['residualGapMs'], 1698.213, places=3)
        self.assertEqual(tail['longestResidualFrame'], data['pathTrial']['mostLocks']['frame'])
        self.assertEqual(tail['longestResidualUs'], 151800)

    def test_lean_store_pair_streamed_replay(self):
        data = json.loads((REPORT/'outdoor-store-pair-io3-120s-1920x1080-ae8bf5ca791f-local.json').read_bytes())
        run = outdoor_io.evidence(data, 'store-pair')
        self.assertEqual(run['budget']['intervals'], 6156)
        self.assertEqual(run['budget']['received'], 14062028)
        self.assertEqual(run['io']['start']['requested'], 214712897)
        self.assertEqual(run['io']['peaks']['requestPeak100ms'], 256 << 10)
        self.assertEqual(run['io']['peaks']['requestPeak1s'], 2 << 20)
        music = data['reload']['music']
        self.assertEqual((music['underruns'], music['minLeadMs']), (0, 2698))
        self.assertEqual(run['timing']['metrics']['worst10sFps'], [44.4,44.4])
        self.assertEqual(run['tail']['longestResidualFrame'], 2949)
        self.assertEqual(run['tail']['residualWithPages'], 1)
        self.assertAlmostEqual(run['budget']['remainingGapMs'], 2.224513, places=6)
        with self.assertRaisesRegex(ValueError, 'unexpected player build'):
            outdoor_io.evidence(data, 'combined-transform')
