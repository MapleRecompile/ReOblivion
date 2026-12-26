import json
import unittest

from tools.accept_winmain import check_new_game
from tools.analyze.pe import REPORT


def recorded(stage):
    return json.loads((REPORT / f'{stage}-streamed.json').read_bytes())


class LoadingTraceTests(unittest.TestCase):
    def test_three_capture_points(self):
        for name, strips, assets in [('new-game', False, False), ('loading-strips', True, False),
                                     ('loading-assets', True, True)]:
            with self.subTest(stage=name):
                report = recorded(name)
                self.assertEqual(check_new_game(report, strips, assets), report['menuFrame']['frames'])

    def test_incomplete_swap_or_unaccounted_bytes(self):
        for change in ('strip', 'blank', 'start', 'missing', 'overflow', 'empty'):
            report = recorded('loading-assets')
            loading = report['menuFrame']['loading']
            if change == 'strip':
                loading['frames'][11]['strips'] -= 1
            elif change == 'blank':
                loading['frames'][-1]['visible'] = 0
            elif change == 'start':
                loading['start'] += 1
            elif change == 'missing':
                loading['frames'].pop()
            elif change == 'overflow':
                loading['io']['arrived']['bytes'] = report['io']['arrived']['bytes'] + 1
            else:
                loading['io']['arrived']['bytes'] = 0
            with self.subTest(change=change), self.assertRaises(ValueError):
                check_new_game(report, True, True)
