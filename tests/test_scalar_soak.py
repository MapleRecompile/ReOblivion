import json
import subprocess
import unittest

from tools.perf.scalar_soak import instrument, summarize, ROOT, POLL, SOAK, SAVE


class ScalarSoak(unittest.TestCase):
    def test_private_routes(self):
        paths = [SOAK, SAVE, *['/web/host/'+k+'.mjs' for k in ('scheduler', 'startup', 'runtime')]]
        for reverse in (False, True):
            routes = {p: ('text/javascript', (ROOT/p[1:]).read_bytes) for p in paths}
            instrument(routes, reverse)
            self.assertIn('reverse:'+json.dumps(reverse), routes[SAVE][1]().decode())
            self.assertIn(b'binding.present?', routes['/web/host/startup.mjs'][1]())
            self.assertIn(b'pollBatch', routes['/web/host/runtime.mjs'][1]())
            js = routes[SOAK][1]().decode()
            self.assertIn('soak Present did not return', js)
            self.assertIn('if (swapped || !(i%2048)', js)
            self.assertIn(POLL, js)
            for path in paths:
                subprocess.run(['node', '--input-type=module', '--check'], input=routes[path][1](), check=True)
            code = js[js.index('export function pairedFrames'):js.index('// Classify completed')]
            code += """
import assert from 'node:assert/strict';
const reverse=""" + json.dumps(reverse) + """;
const driver={run:()=>0},normal=driver.run;
const trial=pairedFrames(driver,{run:()=>2},reverse);
let ticks=0,swapped=false,frames=0,checks=[],batchRows=[],skip=0,bursts=0,
    fullWindow=false,batchCalls=0,batchTurns=0;
const progress={};
const rt={
  poll(){
    ticks++;
    driver.run(65536);
    if (ticks%2500===0) {
      trial.record(31,835,0,0);
      frames++;
      swapped=true;
    }
    return {handled:true};
  },
  pollBatch(limit,budget,p) {
    let event;
    p.count=0;
    while (p.count<Math.min(32,limit) && !swapped) { p.count++;event=this.poll(); }
    return event;
  }
};
for (let i=0;frames<16;i++) {
""" + POLL + """
  assert.equal(ticks,i+1);
  if (!(i%2048)) checks.push(ticks);
  swapped=false;
}
const pair=trial.take();
assert.deepEqual(checks,Array.from({length:20},(_,i)=>1+2048*i));
assert.equal(pair.rows.length,16);
assert.equal(batchRows.length,16);
for (const [i,row] of pair.rows.entries()) {
  assert.deepEqual(row,[31000,2500,835,0,0]);
  assert.equal(batchRows[i][1],pair.pattern[i%8]==='A'?0:2500);
}
assert.equal(trial.batch(),reverse);
trial.restore();
assert.equal(driver.run,normal);
"""
            subprocess.run(['node', '--input-type=module'], input=code, text=True, check=True)

    def test_paired_frames_and_rejection(self):
        for reverse, pattern in [(False, 'ABBABAAB'), (True, 'BAABABBA')]:
            pairs = dict(pattern=pattern, rows=[[30000, 67111, 835, 0, 0] for _ in range(48)],
                         batchRows=[[1, 5] if x=='B' else [0, 0] for x in pattern*6])
            samples = [{}, dict(paired=pairs, timing=dict(intervals=48, ms=1440), waitMs=0, yieldMs=0)]
            result = summarize(samples, reverse)
            self.assertEqual(result['paired']['A']['entries'], 67111*8)
            self.assertEqual(result['paired']['B']['draws'], 835*8)
            pairs['batchRows'][pattern.index('A')] = [1, 2]
            with self.assertRaisesRegex(Exception, 'control frame'):
                summarize(samples, reverse)
