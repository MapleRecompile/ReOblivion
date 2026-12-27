import assert from 'node:assert/strict';
import {dest as timer,v,bytes,get,put,slot,invoke} from './stream_fixture.mjs';

const step=timer+32,world=step+32,sim=world+512,info=sim+128,events=info+128;
const set=(p,x)=>v.setFloat32(p,x,true),read=p=>v.getFloat32(p,true);
const times=p=>[0,4,8,12].map(i=>read(p+i));
bytes.fill(0,timer,events+128);
assert.equal(invoke(timer,0x7c7060),timer);
assert.equal(get(timer),0xa4b8c4);
assert.deepEqual([read(timer+8),read(timer+12)],[33,63]);
put(world+8,sim);
put(world+0x74,info);
put(sim,0xa4b41c);
put(sim+12,world);
put(sim+20,events);
put(sim+24,2);
set(events,64);
set(events+64,65);
slot(timer,2,world);
assert.deepEqual(times(world+12),[33,33,33,33]);
for (const start of [62.75,63]) {
  set(step,start);
  set(step+4,start+0.25);
  set(world+12,start);
  set(world+16,start+0.125);
  slot(timer,3,world,step);
  if (start<63) {
    assert.deepEqual(times(step),[start,start+0.25,0,0]);
    assert.deepEqual([read(events),read(events+64)],[64,65]);
    continue;
  }
  // Slot 8 in the actual simulation shifts both queued event times by -30.
  assert.deepEqual([read(events),read(events+64)],[34,35]);
  for (const p of [step,world+0x160,info+16])
    assert.deepEqual(times(p),[33,33.25,0.25,4]);
  assert.deepEqual(times(world+12),[33,33.125,33,33.25]);
}
slot(timer,0,0);
assert.equal(get(timer),0xa01ce4);
console.log('world time resets at 63 and preserves the step and relative simulation event times');
