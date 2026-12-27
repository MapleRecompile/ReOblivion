import assert from 'node:assert/strict';
import {test} from 'node:test';
import {walkCosts} from '../../tools/perf/walk_costs.mjs';

test('walk intervals separate explicit waits, guest and non-overlapping draw costs',()=>{
  let t=0;
  const driver={run(n){t+=n;return 2;}};
  const display={
    drawProgrammable(){t+=2;return this.drawIndexed();},
    drawIndexed(){t+=1;return 0;}
  };
  const saved=[driver.run,display.drawProgrammable,display.drawIndexed];
  const profiler=walkCosts(driver,display,()=>t);
  profiler.present(NaN,0);
  profiler.wait(1);
  profiler.present(0,t);
  for (let i=1;i<=44;i++) {
    assert.equal(driver.run(5),2);
    assert.equal(display.drawProgrammable(),0);
    assert.equal(display.drawIndexed(),0);
    t+=2;
    profiler.wait(2);
    t+=3;
    profiler.yielded(3);
    t+=4;
    profiler.readback(4);
    t+=1;
    profiler.present(i,t);
    const row=profiler.rows.at(-1);
    assert.deepEqual([row.frame,row.wallUs,row.runUs,row.ioUs,row.yieldUs,row.readbackUs],
      [i,19000,10000,2000,3000,4000]);
    if (i>=3 && i%2) {
      assert.deepEqual([row.calls,row.guestUs,row.drawCalls,row.drawUs,row.fixedCalls,row.fixedUs,row.otherUs],
        [1,5000,2,4000,1,1000,1000]);
    } else assert.equal(row.guestUs,undefined);
  }
  profiler.stop();
  assert.equal(profiler.rows.length,44);
  assert.deepEqual([driver.run,display.drawProgrammable,display.drawIndexed],saved);
});

test('missed or duplicate walk intervals fail and the abort path restores wrappers',()=>{
  const driver={run(){}},display={drawIndexed(){},drawProgrammable(){}};
  const saved=[driver.run,display.drawProgrammable,display.drawIndexed];
  const profiler=walkCosts(driver,display);
  assert.throws(()=>profiler.present(2,0),/missed/);
  for (let i=0;i<=2;i++) profiler.present(i,i);
  assert.notEqual(driver.run,saved[0]);
  assert.throws(()=>profiler.present(2,3),/missed/);
  profiler.stop();
  assert.deepEqual([driver.run,display.drawProgrammable,display.drawIndexed],saved);
});
