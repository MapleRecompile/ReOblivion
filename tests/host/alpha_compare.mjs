import assert from 'node:assert/strict';
import {w,r,put,get,src,dest} from './stream_fixture.mjs';

// Each path starts immediately after setting D3DRS_ALPHAREF and
// ends before calling the original render-state setter for ALPHAFUNC.
const compare=[8,2,3,4,5,6,7,1];
put(src+8,dest);
for (const pc of [0x8737d4,0x873893]) {
  for (const bits of [0,0xffffe3ff]) for (let i=0;i<8;i++) {
    w.enter(pc);
    const sp=r[4];
    r[6]=src;
    r[5]=0;
    r[0]=0xdeadbeef;
    put(dest+0x100,bits|(i<<10));
    for(let n=0;n<5 && w.pc()!==0x8738c9;n++) assert.equal(w.run(1),0);
    assert.equal(w.pc(),0x8738c9);
    assert.equal(r[1],get(0xb51a78));
    assert.equal(r[4],sp-12);
    assert.deepEqual([get(sp-12),get(sp-8),get(sp-4)],[25,compare[i],0]);
  }
}
console.log('both alpha compare paths map all eight selectors independently of neighboring bits');
