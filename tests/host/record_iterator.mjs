import assert from 'node:assert/strict';
import {w,r,bytes,put,get,dest} from './stream_fixture.mjs';

const ctx=dest,record=ctx+64,obj=record+64,filter=obj+64,table=filter+64;
const slot=table+0x1698+3*0x34;
const test=0x401ea0,handler=0x401ec0;
function resume(pop,ret) {
  const saved=r.slice();
  w.enter(get(saved[4]));
  r.set(saved);
  r[4]+=4+pop;
  r[0]=ret;
}
for (const skip of [0,1]) for (const kind of [0,2]) {
  w.enter(0x826f40);
  const sp=r[4];
  put(sp+4,ctx);
  put(sp+8,record);
  put(sp+12,0x1234);
  [11,22,33,obj,44].forEach((x,i)=>put(ctx+i*4,x));
  put(obj,table);
  put(obj+4,filter);
  put(filter,table);
  put(table,test);
  bytes[record]=kind;
  bytes[record+1]=3;
  bytes[record+3]=32;
  put(record+8,55);
  put(slot,handler);
  assert.equal(w.run(1),0);
  assert.equal(w.pc(),test);
  assert.equal(r[1],filter);
  const scratch=get(r[4]+4);
  assert.deepEqual([8,12,16,20,24].map(i=>get(r[4]+i)),[obj,11,22,33,55]);
  bytes[scratch]=skip;
  resume(24,scratch);
  const dispatch=!skip && kind!==0;
  if (dispatch) {
    for (let i=0;i<8 && w.pc()!==handler;i++) assert.equal(w.run(1),0);
    assert.equal(w.pc(),handler);
    assert.deepEqual([4,8,12].map(i=>get(r[4]+i)),[record,0x1234,44]);
    resume(0,0);
  }
  assert.equal(w.run(8),1);
  assert.equal(r[4],sp+4);
  assert.equal(r[0],dispatch?record:record+32);
}
console.log('Record callback filter, zero type, indexed handler and pointer advance passed');
