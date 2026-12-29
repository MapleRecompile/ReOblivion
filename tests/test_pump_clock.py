from copy import deepcopy
import subprocess
import unittest

from tests.test_music_wake import modules
from tools.perf import pump_clock as pump


class PumpClock(unittest.TestCase):
    def setUp(self):
        self.samples = [dict(frame=0), dict(frame=4, frameRows=[
            [18000, 100, 0, 50], [20000, 110, 0, 50], [48000, 120, 0, 24000],
            [25000, 115, 4000, 50]], demand=dict(rows=[[4, 25000, 4000, 50, 65536, 0, 0, 0]]),
            musicWakes=[[3, 83000, 5900, 0, False, 'none', None, None, 23900, 24000]],
            musicDirect=[True])]
        self.marks = [[i, 3, 4, t+100000, c+5000] for i, t, c in (
            (0, 0, 0), (1, 18000, 17000), (2, 38000, 33000),
            (pump.PARK, 41000, 35100), (pump.PARK+1, 65000, 36100),
            (3, 86000, 52900), (4, 111000, 69700))]

    def test_marks_and_order_preserve_nested_cpu(self):
        clock = pump.compact(self.samples, self.marks[::-1])
        self.assertEqual(clock['frames'][1], [20000, 16000])
        self.assertEqual(clock['parks'], [[24000, 1000]])
        result = pump.summarize(self.samples, clock, True)
        self.assertEqual(result['ordinary']['frames'], 1)
        self.assertEqual(result['ordinary']['gapMs'], 4)
        self.assertEqual(result['all']['cpuOver60'], 3)
        self.assertEqual(result['music']['direct']['cpuUs'], 1000)
        self.assertEqual(result['longest']['frame'], 3)
        self.assertEqual(result['all']['cpuMs'], 17.425)
        self.assertEqual(pump.summarize(self.samples, clock, False)['music']['none']['count'], 1)

    def test_incomplete_changed_or_misordered_clock_fails(self):
        for invalid in [self.marks[:-1], self.marks + self.marks[:1]]:
            with self.assertRaises(ValueError):
                pump.compact(self.samples, invalid)
        for i, k, value in [(1, 1, 2), (1, 2, 5), (3, 3, 120000), (4, 4, 100000), (4, 0, -1)]:
            bad = deepcopy(self.marks)
            bad[i][k] = value
            with self.assertRaises(ValueError):
                pump.compact(self.samples, bad)
        for key, value in [('frames', [18000, -1]), ('frames', [18000, 21000]),
                           ('frames', [19100, 17000]), ('parks', [22000, 500]),
                           ('parks', [24000, 20000])]:
            clock = pump.compact(self.samples, self.marks)
            clock[key][0] = value
            with self.assertRaises(ValueError):
                pump.summarize(self.samples, clock, True)

    def test_temporary_scripts_do_not_embed_nonce(self):
        for direct in (False, True):
            routes = modules()
            pump.instrument(routes, 'private-label', direct)
            self.assertEqual(routes['/clock-prefix'][1](), b'private-label')
            raw = routes[pump.path_resume.SOAK][1]()
            self.assertNotIn(b'private-label', raw)
            # A music page may arrive while the browser arms its trace.
            self.assertLess(raw.index(b"await fetch('/clock-prefix')"), raw.index(b'framePages(source)'))
            self.assertLess(raw.index(b'framePages(source)'), raw.index(b'const start=tag(0)'))
            self.assertEqual(raw.count(b'tag(nextPark++)'), 2)
            self.assertEqual(b'musicDirect.push(' in raw, direct)
            subprocess.run(['node', '--input-type=module', '--check'], input=raw, check=True)

    def test_continuation_and_direct_are_distinct(self):
        with self.assertRaisesRegex(ValueError, 'conflicting'):
            pump.instrument(modules(), 'clock', True, continuation=True)
        routes = modules()
        pump.instrument(routes, 'clock', False, continuation=True)
        self.assertIn(b'musicContinuation:true,', routes[pump.path_resume.SOAK][1]())
        self.assertIn(b'await scheduler.yield(); noop();', routes[pump.music_wake.MEDIA][1]())

    def test_clip_nested_events_to_music_and_frame(self):
        clock = pump.compact(self.samples, self.marks)
        spans = pump.engine_spans(dict(marks=self.marks, spans=[
            [3, 4, 137000, 151000, 'gc'], [3, 4, 143000, 152000, 'jit'],
            [3, 4, 160000, 165500, 'wasm']]), clock)
        self.assertEqual(spans['frames'][1], [1000, 0, 0, 1000])
        self.assertEqual(spans['frames'][2], [13000, 5500, 9000, 19500])
        self.assertEqual(spans['parks'][0], [10000, 5000, 9000, 16000])
        summary = pump.summarize(self.samples, clock, True, spans)
        self.assertEqual(summary['music']['direct']['engineUs'], 16000)
        self.assertEqual(summary['all']['engine']['gc']['frames'], 2)
        for row in [[10000, 5000, 9000, 1000], [10000, 5501, 9000, 16000],
                    [True, 5000, 9000, 10000], [10000, 5000, 9000, 25000]]:
            with self.assertRaises(ValueError):
                pump.summarize(self.samples, clock, True, dict(spans, parks=[row]))

    def test_pilot_rejects_separate_clock_reads(self):
        import json
        from tools.analyze.pe import REPORT
        data = json.loads((REPORT/'pump-clock-pilot-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        windows = data['reload']['soak'][1:]
        elapsed = [r[0] for w in windows for r in w['frameRows']]
        trace = data['pumpClock']
        self.assertEqual([i+1 for i, (us, row) in enumerate(zip(elapsed, trace['frames'], strict=True))
                          if abs(row[0]-us) > 1000], [1, 4018, 4019, 5102, 5103])
        with self.assertRaisesRegex(ValueError, 'frame clocks disagree'):
            pump.summarize(data['reload']['soak'], trace, True)
        wakes = [r for w in windows for r in w['musicWakes']]
        self.assertEqual((wakes[68][0], wakes[68][-1]), (5030, 203100))
        self.assertEqual(trace['parks'][68], [203076, 195940])
        self.assertLess(abs(trace['frames'][5029][0]-elapsed[5029]), 100)

    def test_first_task_comparison_omits_rounded_threshold_and_retries(self):
        window = self.samples[-1]
        data = dict(reload=dict(soak=self.samples), directWake={},
                    pumpClock=dict(parks=[[4000, 3900]]*3),
                    engineSpans=dict(parks=[[50, 0, 10, 60]]*3))
        window['musicWakes'].extend([[4, 0, 5000, 0, True], [4, 0, 5900, 1, True]])
        window['musicDirect'] = [True, False, False]
        result = pump.eligible(data)
        self.assertEqual((result['count'], result['engineUs'], result['cpuUs']), (1, 60, 3900))
        del data['directWake']
        with self.assertRaisesRegex(ValueError, 'first music policy'):
            pump.eligible(data)
        window['musicWakes'][0][4] = True
        self.assertEqual(pump.eligible(data), result)
        with self.assertRaisesRegex(ValueError, 'wrong trial order'):
            pump.compare(data, data)

    def test_timer_thread_budget(self):
        import json
        from tools.analyze.pe import REPORT
        timer = json.loads((REPORT/'pump-clock-timer-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
        with self.assertRaisesRegex(ValueError, 'unexpected player build'):
            pump.evidence(timer, 'combined-transform')
        timer['reload']['soak'][1]['musicContinuation'] = True
        with self.assertRaisesRegex(ValueError, 'mixed music continuation'):
            pump.evidence(timer)
        del timer['reload']['soak'][1]['musicContinuation']
        result = pump.evidence(timer)
        self.assertEqual(result['policy'], 'timer')
        cpu = result['cpu']
        self.assertEqual(cpu['maxClockDifferenceUs'], 192)
        self.assertEqual((cpu['ordinary']['frames'], cpu['ordinary']['cpuOver60']), (5656, 5278))
        self.assertEqual(cpu['all']['cpuOver60'], 5471)
        self.assertEqual(cpu['all']['engine']['engineUnion']['frames'], 224)
        self.assertEqual(cpu['longest'], dict(frame=4713, cause='timer', wall=76365,
                                             cpu=6838, gc=0, jit=0, wasm=0, engineUnion=0))
        self.assertEqual(result['first']['count'], 47)
        self.assertEqual(timer['reload']['music']['underruns'], 0)
        timer['reload']['soak'][1]['musicDirect'] = []
        with self.assertRaisesRegex(ValueError, 'mixed music policy'):
            pump.evidence(timer)

    def test_direct_reports_are_individually_valid_but_not_a_matched_pair(self):
        import json
        from tools.analyze.pe import REPORT
        timer, direct = [json.loads((REPORT/f'pump-clock-{mode}-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
                         for mode in ('timer', 'direct')]
        report = pump.compare(timer, direct)
        self.assertEqual(report['camera']['reasons'], ['horizontal drift'])
        self.assertFalse(report['camera']['comparable'])
        a, b = report['trials']
        self.assertEqual([t['busiest']['cpuUs'] for t in (a, b)], [157414, 150579])
        self.assertEqual([t['busiest']['frame'] for t in (a, b)], [4975, 5464])
        self.assertEqual((b['first']['count'], b['first']['maxUs']), (44, 112837))
        self.assertEqual((b['cpu']['longest']['cpu'], b['cpu']['longest']['engineUnion']), (109768, 1152))
        self.assertEqual(b['cpu']['ordinary']['cpuOver60'], 5197)
        self.assertEqual(b['cpu']['maxClockDifferenceUs'], 179)
        self.assertEqual(direct['reload']['music']['underruns'], 0)
        self.assertEqual(direct['reload']['assets']['pace']['disk']['queued'], 0)
        with self.assertRaisesRegex(ValueError, 'trial order'):
            pump.compare(direct, timer)

    def test_reject_yield_pilot_even_with_valid_browser_metrics(self):
        import json
        from tools.analyze.pe import REPORT
        pilot = json.loads((REPORT/'pump-clock-combined-transform-yield-pilot-io3-120s-1920x1080-16ad377fe41f-local.json').read_bytes())
        with self.assertRaisesRegex(ValueError, r'invalid thread clock in 9 frames, .*4986, 1430'):
            pump.evidence(pilot, 'combined-transform')
        wall = pump.wall_evidence(pilot, 'combined-transform')
        self.assertEqual(wall['policy'], 'yield')
        self.assertEqual(set(wall), {'timing', 'policy'})
        self.assertEqual(pilot['directWake']['totalUs'], 4300)
        self.assertEqual(pilot['musicResume']['totalUs'], 1551300)
        self.assertEqual(pilot['directWake']['over20ms'], 0)
        self.assertEqual(pilot['musicResume']['over20ms'], 12)
