// Verify the original direction switch up to the shared continuation.
import assert from 'node:assert/strict';
import {dest,bytes,w,r,v} from './stream_fixture.mjs';
const flags=dest+64;
const write=(p,values)=>values.forEach((x,i)=>v.setFloat32(p+4*i,x,true));
const read=p=>[0,4,8,12].map(i=>v.getFloat32(p+i,true));
const prior=[11,12,-13,14],replacement=[-5,6,7,8];
for (const kind of [0xffffffff,0,11,12,13,14,15,16,17,18,19,20,21,0x80000000]) {
  for (const mask of [0,1,2,3]) {
    w.enter(0x71e4be);
    r[0]=kind;
    r[3]=flags;
    r[7]=dest;
    const sp=r[4]-=512;
    bytes[flags+6]=mask;
    const initial=[mask&1?-3:3,mask&2?-4:4,12,0];
    write(dest,initial);
    write(dest+16,prior);
    write(sp+0xe0,replacement);
    const exit=kind===20?0x71e77a:0x71e379;
    for (let i=0;i<5 && w.pc()!==exit;i++) assert.equal(w.run(1),0);
    assert.equal(w.pc(),exit);
    assert.equal(r[4],sp);
    const copy=kind===12 || kind===16 || kind===14 && (mask&1);
    assert.deepEqual(read(dest+16),copy?replacement:prior);
    if (kind===20) {
      const [x,y,z]=read(dest);
      assert.equal(z,0);
      assert.ok(Math.abs(x-initial[0]/5)<1e-6 && Math.abs(y-initial[1]/5)<1e-6);
    } else assert.deepEqual(read(dest),initial);
  }
}
console.log('contact direction copies, mask, bounds and horizontal unit vectors passed');
