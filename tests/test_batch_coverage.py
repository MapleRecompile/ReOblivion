import unittest

from tools.perf.batch_coverage import analyze, coverage

VS = '@com!IDirect3DDevice9#94.SetVertexShaderConstantF'
PS = '@com!IDirect3DDevice9#109.SetPixelShaderConstantF'
PRESENT = '@com!IDirect3DDevice9#17.Present'


def frame(index):
    calls = {VS: 20, PS: 6, 'kernel32.dll!TlsGetValue': 2, PRESENT: 1,
             '@com!IDirect3DDevice9#69.SetSamplerState': 1,
             'd3dx9_27.dll!D3DXMatrixMultiply': 1, 'other!D3DXMatrixMultiply': 1}
    return dict(frame=index, turns=32, calls=calls, draws=1, elapsedUs=20, snapshotUs=1,
                sites=[[1, 17, VS], [2, 6, 'mixed'], [3, 4, PS]])


class BatchCoverage(unittest.TestCase):
    def test_whole_counts_are_independent_of_truncated_sites(self):
        pair = dict(trigger=40, first=frame(43), control=frame(51))
        pair['control']['turns'] += 1
        report = dict(batch=True, reload=dict(soak=[{}, dict(frame=60, panPairs=[pair])]))
        rows = analyze(report)
        self.assertEqual(rows['first'], dict(
            frames=1, turns=32, committed=32, scalar=2, residual=30, constants=26,
            math=1, state=1, constantSiteMinimum={'0x1': 17, '0x3': 4},
            fixedQuantumNoCooldown=dict(frames=1, minimum=24, maximum=26)))
        self.assertEqual(rows['control']['fixedQuantumNoCooldown']['frames'], 0)
        pair['first']['sites'][0][1] = 21
        with self.assertRaisesRegex(ValueError, 'site counts'):
            analyze(report)

    def test_explicit_yields_excluded_and_unknown_phase_rounded_up(self):
        sleep = frame(43)
        sleep['calls']['kernel32.dll!Sleep'] = 1
        sleep['turns'] += 1
        long = frame(51)
        long['calls'][VS] += 2017
        long['turns'] += 2017
        result = coverage([sleep, long])
        self.assertEqual(result['constants'], 26+2043)
        self.assertEqual(result['fixedQuantumNoCooldown'],
                         dict(frames=1, minimum=2043-65-2, maximum=2043))

    def test_lock_and_thread_id_site_counts_must_share_a_frame(self):
        from tools.perf.batch_coverage import thread_candidates
        enter='kernel32.dll!EnterCriticalSection'
        tid='kernel32.dll!GetCurrentThreadId'
        rows=[dict(sites=[[16,7,enter],[22,2,tid],[28,9,'mixed'],[34,9,tid]]),
              dict(sites=[[16,1,enter],[22,8,tid],[45,9,enter]])]
        self.assertEqual(thread_candidates(rows),dict(frames=2,coincident=3,byReturn={'0x10':3}))
        rows[1]['sites'].append([22,1,tid])
        with self.assertRaisesRegex(ValueError,'duplicate'):
            thread_candidates(rows)
