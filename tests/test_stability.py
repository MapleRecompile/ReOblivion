import json
import subprocess
import unittest
from unittest.mock import patch

from tools.analyze.pe import REPORT,ROOT
from tools.perf import stability
from tools.perf.lean_engine import LEAN_COLD


class Stability(unittest.TestCase):
    def test_continuous_windows_match_browser_metrics_across_splice(self):
        half=[1_000_000]*25+[2_500_000]*2
        whole=half+half[::-1]
        cases=[half,half[::-1],whole,[10_000_000],[10_000_001],[16666,16667,16667]*400]
        js="""
import {frameMetrics} from './tools/perf/metrics.mjs';
import {readFileSync} from 'node:fs';
console.log(JSON.stringify(JSON.parse(readFileSync(0,'utf8')).map(steps=>{
  let us=0;
  const events=[0,...steps].map((n,visibleFrame)=>({present:(us+=n)/1000,visibleFrame}));
  return frameMetrics({frames:{events},start:0,end:us/1000}).worst10sFps;
})));
"""
        browser=json.loads(subprocess.check_output(['node','--input-type=module','-e',js],
                                                  cwd=ROOT,input=json.dumps(cases),text=True))
        self.assertEqual([stability.worst(c)['fps'] for c in cases],browser)
        self.assertLess(browser[2],min(browser[:2]))
        self.assertEqual(browser[2:5],[.4,.1,0])

    def test_ten_second_threshold_can_straddle_a_rounded_expiry(self):
        intervals=[1_000_000]*10+[1_000_001]
        low,high=stability.bounds([[x] for x in intervals])
        self.assertEqual((low['fps'],high['fps']),(.9,1))
        for times in ([],[1],[0,20_000_000],[True,20_000_000]):
            with self.assertRaises(ValueError):
                stability.worst(times)

    def test_rate_on_threshold_does_not_round_up_to_a_pass(self):
        rows=[[16836,1,0,0] for _ in range(1200)]
        data=dict(reload=dict(soak=[{},dict(frameRows=rows,timing=dict(worst10sFps=59.3))]))
        with patch.object(stability.opt_soak,'verify',return_value=dict(all=stability.opt_soak.metrics(rows))):
            verdict=stability.analyze(data)['status']
            self.assertEqual(verdict,dict(fps='uncertain',worst10sFps='pass',p99Ms='pass',low1Fps='pass'))

    def test_paced_controls_keep_whole_record_bounds(self):
        for tag in ('control','distance'):
            data=json.loads((REPORT/f'approach-{tag}-120s-1920x1080-{LEAN_COLD[:12]}-local.json').read_bytes())
            result=stability.analyze(data)
            windows=data['reload']['soak'][1:]
            least=min(row['timing']['worst10sFps'] for row in windows)
            low,high=result['metrics']['worst10sFps']
            self.assertLessEqual(low,high)
            self.assertLessEqual(high,least)
            self.assertEqual(result['intervals'],windows[-1]['frame'])
            windows[1]['timing']['worst10sFps']+=1
            with self.assertRaisesRegex(ValueError,'inconsistent sliding window'):
                stability.analyze(data)
