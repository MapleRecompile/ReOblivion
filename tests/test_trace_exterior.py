import unittest
from tools.trace_exterior import movement


class ExteriorCoordinates(unittest.TestCase):
    def test_unexpected_poll_is_identifiable_from_the_failure(self):
        step=dict(down=8,up=32,end=52,polls=list(range(9,32)))
        with self.assertRaisesRegex(ValueError,r'down=8 up=32 end=52 interrupted=False polls=\[9,'):
            movement(step,0)

    def test_mixed_hex_and_fractional_position_samples(self):
        step=dict(down=8,up=32,end=52,polls=list(range(8,32)),yaw=0,
                  before=[1.125,81919.75,200],after=[1.125,'0x14010',200],
                  rest=[1.125,81936.5,195])
        report=movement(step,0)
        self.assertEqual(report['forward'],16.25)
        self.assertEqual(report['drift'],0.5)
        self.assertEqual(report['positions'][1],[1.125,81936,200])
        step['rest'][1]='not-a-number'
        with self.assertRaises(ValueError):
            movement(step,0)
