import {test} from 'node:test';
import assert from 'node:assert/strict';
import {sceneCosts} from '../../tools/perf/scene_costs.mjs';

test('time alternate intervals without counting nested calls or awaiting the result',()=>{
  let us=0;
  const pending={pending:'io',ready:Promise.resolve()};
  const driver={run(budget){assert.equal(this,driver);us+=budget;return 2;}};
  const target={
    drawProgrammable(packet){us+=3;return this.drawIndexed(packet,7);},
    drawIndexed(packet,query){us+=packet+query;return pending;}
  };
  const saved=[driver.run,target.drawProgrammable,target.drawIndexed];
  const costs=sceneCosts(driver,target,()=>us/1000);
  for (let frame=1;frame<=6;frame++) {
    costs.begin(frame);
    assert.equal(driver.run(3),2);
    us+=12;
    assert.equal(target.drawProgrammable(2),pending);
    assert.equal(target.drawIndexed(10,1),pending);
    assert.deepEqual(costs.finish(),frame===3 || frame===5?
      {calls:1,guestUs:3,drawCalls:2,drawUs:23,fixedCalls:1,fixedUs:11}:undefined);
    assert.deepEqual([driver.run,target.drawProgrammable,target.drawIndexed],saved);
  }
});

test('restore the original methods even after an aborted frame',()=>{
  const driver={run(){}},target={drawIndexed(){throw Error('lost');},drawProgrammable(){}};
  const saved={...target},run=driver.run;
  const profile=sceneCosts(driver,target);
  profile.begin(3);
  assert.throws(()=>profile.begin(5),/unfinished/);
  assert.throws(()=>target.drawIndexed(),/lost/);
  profile.stop();
  assert.deepEqual(target,saved);
  assert.equal(driver.run,run);
});
