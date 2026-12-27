// Resume immediately after the actor query with a null or populated record.
import assert from 'node:assert/strict';
import {w,bytes,r,put,get,dest as record} from './stream_fixture.mjs';

const data=record+32;
for (let kind=-2;kind<=255;kind++) {
  w.enter(0x46f964);
  const sp=r[4]-=0x200;
  r[3]=0;
  r[0]=kind===-2?0:record;
  put(record+8,kind===-1?0:data);
  bytes[data+0x90]=kind;
  r[7]=17;
  put(sp+0x1c,1);
  put(sp+0x20,17);
  put(sp+0x24,0xaaaaaaaa);
  const exit=kind>=4?0x47015a:0x46f9a1;
  for (let i=0;i<8 && w.pc()!==exit;i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),exit);
  assert.equal(r[4],sp);
  assert.equal(get(sp+0x24),0xaaaaaaaa);
  const second=kind<0 || kind>=4?17:kind<2?14:16;
  assert.equal(r[7],second);
  assert.equal(get(sp+0x20),second);
  if (kind<4) assert.equal(get(sp+0x1c),kind<0?1:2+(kind&1));
  else assert.equal(r[0],(kind<<24>>24)>>>0);
}
console.log('actor selector defaults, four parameter pairs and signed-byte exits passed');
