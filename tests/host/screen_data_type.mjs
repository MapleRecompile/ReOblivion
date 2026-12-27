import assert from 'node:assert/strict';
import {w,r,put,get,dest,cdecl} from './stream_fixture.mjs';

cdecl(0x9ca290);
assert.deepEqual([get(0xb4828c),get(0xb48290)],[0xa3a584,0xb49324]);
put(dest,0xa3a490);
for (const parent of [0xb49324,0]) {
  put(0xb48290,parent);
  w.enter(0x6e2902);
  const sp=r[4];
  r[7]=dest;
  assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[1],get(sp-4)],[0x6f87a0,dest,0x6e2909]);
  assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[0],r[4]],[0x6e2909,0xb4828c,sp]);
  const goal=parent?0x6e2978:0x6e291e;
  for (let i=0;w.pc()!==goal && i<6;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[0],r[4]],[goal,parent,sp]);
}
