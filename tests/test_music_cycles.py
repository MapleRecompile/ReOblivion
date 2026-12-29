import json
import unittest

from tools.analyze.pe import REPORT
from tools.perf import music_cycles as cycles


class MusicCycles(unittest.TestCase):
    def test_ready_after_two_windows_and_open_tail(self):
        def row(frame, start, ready=None, lead=5900):
            return [frame, start, lead, 0, True, 'none', None, ready, 950, 1000]
        windows = [{}, dict(musicWakes=[row(1, 1000)]),
                   dict(musicWakes=[row(2, 20000, 400), row(2, 22000, 0, 5000), row(3, 24000)])]
        parks = [[1000, 800], [1000, 500], [1000, 250], [1000, 600]]
        groups, tail = cycles.groups(windows, parks)
        self.assertEqual(groups[0]['untilReadyUs'], 19400)
        self.assertEqual(groups[0]['cpuUs'], 1300)
        self.assertFalse(groups[1]['buffered'])
        self.assertEqual(tail, dict(parks=1, wallUs=1000, cpuUs=600))
        self.assertEqual(cycles.summarize(groups)['multiFrame'], 1)
        self.assertEqual(cycles.summarize([]), dict(groups=0))
        with self.assertRaisesRegex(ValueError, 'misaligned'):
            cycles.groups(windows, parks[:3])
        windows[2]['musicWakes'][0][1] = 1100
        with self.assertRaisesRegex(ValueError, 'misordered'):
            cycles.groups(windows, parks)

    def test_first_yield_can_understate_total_park_time(self):
        for mode, groups, repeated, total in [('timer', 41, 35, 629420), ('direct', 44, 40, 639516)]:
            data = json.loads((REPORT/f'pump-clock-{mode}-io3-120s-1920x1080-76eefdad55d6-local.json').read_bytes())
            result = cycles.evidence(data, 'cold')
            self.assertEqual(result['tail']['parks'], 0)
            buffered = result['buffered']
            self.assertEqual((buffered['groups'], buffered['repeated']), (groups, repeated))
            self.assertEqual(buffered['wallUs']['total'], total)
            self.assertLess(buffered['firstUs']['total'], total)

    def test_aligned_combination_receipts_and_cpu(self):
        data = json.loads((REPORT/'pump-clock-combined-transform-timer-aligned-io3-120s-1920x1080-16ad377fe41f-local.json').read_bytes())
        result = cycles.evidence(data, 'combined-transform')
        self.assertEqual(result['policy'], 'timer')
        self.assertEqual(result['buffered']['wallUs']['total'], 723243)
        self.assertEqual(result['tail']['parks'], 0)
        samples = data['reload']['soak']
        for before, after in zip(samples, samples[1:]):
            self.assertEqual(after['pageIO']['received']-before['pageIO']['received'],
                             after['demand']['received'])
        cpu = cycles.pump_clock.evidence(data, 'combined-transform')['cpu']
        self.assertEqual(cpu['ordinary']['cpuOver60'], 5383)
        self.assertEqual(cpu['longest']['cpu'], 162935)
