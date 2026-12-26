// Exercise the translated controller chain, including the active but empty
// manager. No sequence playback is simulated by this fixture.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>mem.setUint32(p,v,true);
const owner=0x9000000,manager=owner+512,multi=manager+256;
put(manager,0xa3b1c0);
put(multi,0xa3c828);
for (const order of [[],[manager],[multi,manager],[manager,multi]]) {
  put(owner+12,order[0]??0);
  order.forEach((p,i)=>put(p+52,order[i+1]??0));
  for (const active of [0,8]) {
    put(manager+8,active);
    w.enter(0x475580);
    r[1]=owner;
    r[3]=123; r[6]=234; r[7]=345;
    const sp=r[4],seen=[];
    put(sp+4,0x3f000000);
    put(sp+8,0);
    let stop=0;
    for (let i=0;i<64 && !stop;i++) {
      if (w.pc()===0x7030f0 || w.pc()===0x7294a0) {
        seen.push(r[1]);
        assert.equal(mem.getUint32(r[4]+4,true),0x3f000000);
      }
      stop=w.run(1);
    }
    assert.deepEqual(seen,order);
    assert.deepEqual([stop,r[4],r[3],r[6],r[7]],[1,sp+12,123,234,345]);
  }
}
console.log('translated controller chains passed');
