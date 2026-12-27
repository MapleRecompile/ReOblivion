import assert from 'node:assert/strict';
import {w,r,bytes,get,put,dest as body,cdecl} from './stream_fixture.mjs';

const slot=0xb4889c,handler=0x52c570;
put(slot,0);
cdecl(0x52c5f0);
assert.equal(get(slot),handler);

const list=body+512,tags=list+16,collidable=tags+16,records=collidable+64;
bytes.fill(0,body,records+96);
put(body+0x1a4,list);
put(body+0x1b0,tags);
put(body+0x1b4,2);
put(body+0x1bc,records);
put(list+4,collidable);
function dispatch(layer,event,accepted) {
  put(collidable+48,layer);
  put(tags+4,event);
  w.enter(0x7a279d);
  r[6]=body;
  r[7]=1;
  r[3]=48;
  const sp=r[4];
  for (let i=0;i<32 && ![handler,0x7a27e9].includes(w.pc());i++) assert.equal(w.run(1),0);
  if (!accepted) {
    assert.deepEqual([w.pc(),r[4]],[0x7a27e9,sp]);
    return;
  }
  assert.deepEqual([w.pc(),get(sp-12),get(sp-8),get(sp-4)],[handler,0x7a27e6,records+48,event]);
  // Missing owners are rejected without applying any damage.
  for (let i=0;i<64 && w.pc()!==0x7a27e9;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[4],r[0]&255,r[3],r[6],r[7]],[0x7a27e9,sp,0,48,body,1]);
}
dispatch(14,0,true);
dispatch(0x50,1,true);
dispatch(13,0,false);
dispatch(16,2,false);
