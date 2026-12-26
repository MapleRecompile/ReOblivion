// The game loads two single-precision operands and calls _CIfmod.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const handlers=[0x961344,0x969da4,0x969ddd,0x969ddf,0x969e07,0x969e46];
function run(a,b,expected,handler) {
  w.enter(0x711a28);
  const sp=r[4];
  r[3]=33;
  r[5]=55;
  mem.setFloat32(sp+12,a,true);
  mem.setFloat32(sp+4,b,true);
  for (let i=0;i<50 && !handlers.includes(w.pc());i++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),handler);
  // Invalid inputs are checked up to the original exception handlers.
  if (expected===undefined) return;
  for (let i=0;i<128 && w.pc()!==0x711a35;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),r[3],r[4],r[5],w.st0()],[0x711a35,33,sp,55,expected]);
}
let count=0;
for (const a of [1,-1,7.125,-12.25,2**120,-(2**120),2**-149]) {
  for (const b of [1,0.125,-3,Math.fround(Math.PI),2**-100]) {
    run(a,b,a%b,0x961344);
    count++;
  }
}
for (const a of [0,-0]) run(a,3,0,0x969da4);
for (const [a,b,pc] of [[1,0,0x969e46],[0,0,0x969e46],[Infinity,1,0x969e46],
                        [NaN,2,0x969ddd],[2,NaN,0x969ddf],[NaN,NaN,0x969e07]])
  run(a,b,undefined,pc);
console.log(count,'finite remainders, zero results and exceptional dispatch passed');
