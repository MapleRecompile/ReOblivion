import unittest
from unittest.mock import patch

from tools.perf import scalar_callbacks as callbacks


class CallbackCoverage(unittest.TestCase):
    def test_counts_only_completed_callbacks_in_the_selected_arm(self):
        before = dict(pollTurns=0, idle=0, sideCalls=0, callbacks=[0, 0, 0])
        after = dict(pollTurns=401, idle=1, sideCalls=101, callbacks=[41, 39, 5],
                     paired=dict(pattern='BAABABBA', rows=[[1000, 10, 2, 0, 0]] * 40),
                     timing=dict(intervals=40, ms=40), waitMs=0, yieldMs=0)
        result = callbacks.summarize([before, after], True, False)
        self.assertEqual(result['baseline'], callbacks.paired.SIDECAR)
        self.assertEqual(result['sha256'], callbacks.DIGEST)
        self.assertEqual(result['windows'][0]['enter'], 41)
        for counts in [[50, 50, 0], [0, 7, 2], [3, 0, 8], [3, 1, -1], [5, 2], [1, 1, 1, 1]]:
            with self.subTest(counts=counts), self.assertRaises(ValueError):
                callbacks.summarize([before, {**after, 'callbacks': counts}], True, False)

    def test_requires_original_pinned_sidecar(self):
        with patch.object(callbacks.scalar_sidecar, 'prepare', return_value=b'wrong'), \
                patch.object(callbacks.subprocess, 'run') as run:
            with self.assertRaisesRegex(ValueError, 'wrong baseline'):
                callbacks.prepare(None)
            run.assert_not_called()
