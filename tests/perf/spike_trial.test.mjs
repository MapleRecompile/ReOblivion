import assert from 'node:assert/strict';
import test from 'node:test';
import {burstFrames} from '../../tools/perf/spike_trial.mjs';

test('switch only at full batches, account for the untimed last batch and restore the driver',()=>{
  for(const reverse of [false,true]){
    const pattern=reverse?'BAABABBA':'ABBABAAB';
    let us=0,calls=0;
    const fn=name=>n=>{us+=name==='A'?1:2; calls++;return n+name;};
    const original=fn('X'),driver={run:original};
    const pair=burstFrames(driver,{run:fn('B'),run_prefix:fn('A')},reverse,()=>us/1000);
    assert.equal(driver.run(10),10+pattern[0]);
    pair.record(40,1,0,0);
    for(let n=0;n<80000;n++) assert.equal(driver.run(20),20+pattern[1]);
    for(const c of pattern) for(let i=0;i<512;i++) assert.equal(driver.run(5),5+c);
    assert.equal(driver.run(3),3+pattern[0]);
    pair.record(200,44,1,2);
    assert.equal(calls,80002+4096);
    const first=pair.take();
    assert.deepEqual(first.bursts,[{index:1,groups:[...pattern].map(c=>c==='A'?512:1024)}]);
    assert.equal(first.rows[1][1],84097);
    assert.equal(driver.run(7),7+pattern[0]);
    pair.record(20,1,0,0);
    assert.deepEqual(pair.take().bursts,[]);
    pair.restore();
    assert.equal(driver.run,original);
  }
});
