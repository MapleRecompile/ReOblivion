import assert from 'node:assert/strict';
import {dest as controller,put,get,bytes,invoke,slot} from './stream_fixture.mjs';

const manager=controller+1024,state=manager+64,next=state+64;
const table=next+128,collidable=table+64;
bytes.fill(0,controller,collidable+64);
put(state+4,12);
assert.equal(invoke(state,0x7a4000),state);
assert.deepEqual([get(state),get(state+4),bytes[state+8]],[0xa484c4,0x1000c,1]);
assert.equal(slot(state,2),0);
for (const [i,n] of [[1,1],[3,4],[4,4],[5,3]]) slot(state,i,...Array(n).fill(0));

put(controller+0x1e8,manager);
put(manager+8,state);
put(manager+16,next);
// Use the verified one-argument contact counter as a spy in state 2.
// It increments next+0x64 only when ECX and the controller argument match.
put(next,table);
put(table+24,0x719f50);
put(controller+0x28,collidable);
put(collidable+0x1c,0x14);
for (const flag of [1,0]) {
  bytes[state+8]=flag;
  put(controller+0x1ec,0);
  put(controller+0x2a0,7);
  put(controller+0x2e8,123);
  put(next+0x64,0);
  const current=invoke(manager,0x772180,get(controller+0x1ec));
  assert.equal(current,state);
  slot(current,6,controller);
  assert.deepEqual([get(controller+0x1ec),get(controller+0x2a0),get(controller+0x2e8)],
                   [2,11,flag?0:123]);
  assert.equal(get(next+0x64),1);
}
console.log('controller state switches to 2, consumes the pending state and forwards exactly once');
