import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from tools.analyze.pe import ROOT
from tools.perf.cooldown_soak import install, probe, summarize, POLL, SOAK
from tools.perf.scalar_soak import SAVE


class CooldownSoak(unittest.TestCase):
    def test_cooling_survives_alternating_half_windows(self):
        src=(ROOT/POLL[1:]).read_text()
        code=src.replace('export function batchPoll','function base')+'\n'+probe(src)+"""
import assert from 'node:assert/strict';
function check(force) {
  const logs=[[],[]];
  let at=0;
  function driver(log) {
    return {poll(){log.push(0)}, pollBatch(limit,budget,progress){
      log.push(limit);progress.count=at>2048?Math.min(limit,128):1;
    }};
  }
  const a=base(driver(logs[0])),b=batchPoll(driver(logs[1]),()=>force(at));
  for(const controller of [a,b]){
    for(at=0;at<=2048*10;){
      controller.next(at);
      assert.ok(controller.count<=2048-(at+2047)%2048);
      at+=controller.count;
    }
  }
  return logs;
}
const [old,normal]=check(()=>false);
assert.deepEqual(normal,old);
assert.equal(normal.filter(n=>!n).length,2048*7);
const [,always]=check(()=>true);
assert.ok(always.every(n=>n>0));
const [,mixed]=check(i=>i>2048 && i<=2048*7+1024);
assert.equal(mixed.filter(n=>!n).length,1024);
assert.deepEqual(mixed.slice(-22),old.slice(-22));
"""
        subprocess.run(['node','--input-type=module'],input=code,text=True,check=True)

    def test_both_arms_use_same_scalar_module(self):
        paths=[SOAK,SAVE,'/tests/host/exterior_worker.mjs',
               *['/web/host/'+name+'.mjs' for name in ('runtime','startup','locals')]]
        routes={p:('text/javascript',(ROOT/p[1:]).read_bytes) for p in paths}
        routes['/profile']=('application/json',lambda:b'{"path":null}')
        with TemporaryDirectory() as folder:
            host=Path(folder)
            (host/'web/host').mkdir(parents=True)
            for name,value in dict(runtime='memory:w.memory,run:w.run,advance\nsidecarActive:!!candidate,',
                                   startup=(ROOT/'web/host/startup.mjs').read_text().replace(
                                       'importGaps, completed };','importGaps, completed, ready };'),
                                   locals='').items():
                (host/f'web/host/{name}.mjs').write_text(value)
            install(routes,host)
        self.assertIn(b'batchPoll(rt,trial.enabled)',routes[SOAK][1]())
        self.assertIn(b'if (skip && !force())',routes[POLL][1]())
        self.assertNotIn(b'rt.pollBatch(n,b,p,trial.enabled())',routes[SOAK][1]())

    def test_check_counters_before_excluding_warmup(self):
        first=dict(pollCalls=0,sideCalls=0,pollTurns=0,idle=0)
        last=dict(pollCalls=43*2,sideCalls=43*4,pollTurns=43*8,idle=0,
                  paired=dict(pattern='ABBABAAB',rows=[[35000,8,810,0,0]]*43),
                  coverage=[[2,1,4,i+1] for i in range(43)])
        stats=summarize([first,last])['ABBABAAB']
        self.assertEqual(stats['A'],dict(frames=4,polls=8,js=4,wasm=16))
        for i in (0,1,2):
            last['coverage'][0][i]+=9
            with self.assertRaises(ValueError):
                summarize([first,last])
            last['coverage'][0][i]-=9
