import unittest

from tests.test_lock_spikes import fixture
from tools.perf.lock_spikes import summarize
from tools.perf.lock_worker_budget import analyze


class LockWorkerBudget(unittest.TestCase):
    def test_adjacent_frames_exclude_checkpoints_but_keep_worker_clock(self):
        data=summarize(*fixture())
        result=analyze(data)
        self.assertEqual(result['all']['frames'],128)
        self.assertEqual(result['ordinary']['frames'],28)
        self.assertEqual(result['ordinary']['cpuOver60'],28)
        self.assertEqual(result['over50AfterPauses'],1)
        self.assertEqual(result['windows'][-1]['pairs'],[[154,153,1]])
        self.assertEqual(result['matched']['cpuMs'],303)
        self.assertEqual(result['matched']['engine']['engineUnion']['maxMs'],.71)
        self.assertEqual(result['adjacent']['cpuMs'],28)
        self.assertEqual(result['noPagesOrWait']['frames'],28)

    def test_unmatched_and_pause_only_spikes_without_v8(self):
        data,trace=fixture()
        last=data['reload']['soak'][-1]
        last['frameRows'][33][1]=2000
        report=summarize(data,trace,v8=False)
        self.assertIsNone(analyze(report)['matched'])
        last['frameRows'][33][2]=300000
        summary=analyze(summarize(data,trace,v8=False))
        self.assertEqual(summary['over50AfterPauses'],0)
        self.assertEqual(summary['ordinary']['wallOver50'],1)
        self.assertEqual(summary['noPagesOrWait']['frames'],27)
        self.assertNotIn('engine',summary['ordinary'])

    def test_reject_corrupt_clocks_windows_spikes_and_overlaps(self):
        for mutate in (
                lambda r:r['over50ms'].pop(),
                lambda r:r['windows'][1]['ordinaryMedian'].update(cpu=0),
                lambda r:r['windows'][0]['rows'].pop(),
                lambda r:r['windows'][2]['rows'][0].__setitem__(12,100),
                lambda r:r['windows'][2]['rows'][0].__setitem__(-1,5000)):
            data=summarize(*fixture())
            mutate(data)
            with self.assertRaises(ValueError):
                analyze(data)
