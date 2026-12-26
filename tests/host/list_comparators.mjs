// Exercise the cdecl list callbacks with synthetic entries and guest methods.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>mem.setUint32(p,v,true),get=p=>mem.getUint32(p,true);
const a=0x19000000,b=a+256,user=b+256,cell=user+256,table=cell+256;
function compare(pc,stop=0) {
  w.enter(pc);
  const sp=r[4];
  r[3]=33;
  r[5]=55;
  r[6]=66;
  r[7]=77;
  put(sp+4,a);
  put(sp+8,b);
  let status=0;
  for (let i=0;i<180 && !status && w.pc()!==stop;i++) status=w.run(1);
  if (stop) {
    assert.deepEqual([status,w.pc()],[0,stop]);
    return get(r[4]+12);
  }
  assert.deepEqual([status,r[3],r[4],r[5],r[6],r[7]],[1,33,sp+4,55,66,77],
    'stop '+w.pc().toString(16));
  return r[0]|0;
}
const signed=[-2147483648,-1,0,1,2147483647];
for (const x of signed) for (const y of signed) {
  put(a+4,x);
  put(b+4,y);
  assert.equal(compare(0x602a40),Math.sign(y-x));
}
// The distance routine needs same-cell references and a position getter.
put(0xad51d4,user);
put(user,table);
put(table+0x174,0x4055e0);
put(cell+0x24,1);
for (const p of [user,a,b]) put(p+0x40,cell);
for (const x of [0,3,-4,12]) for (const y of [0,4,-5,12]) {
  mem.setFloat32(a+0x2c,x,true);
  mem.setFloat32(b+0x34,y,true);
  assert.equal(compare(0x65e270),Math.sign(Math.abs(x)-Math.abs(y)));
}
put(0xad51d4,0);
for (const p of [a,b]) {
  put(p+0x18,0x9f0984);
  put(p+0x1c,0);
  put(p+0x24,0x9f0974);
  put(p+0x40,1);
}
for (const reverse of [false,true]) {
  for (const [i,letter] of [...'CEABECDE'].entries()) {
    put(a+0x34,i);
    put(0xae2ec8,reverse?128:0);
    assert.equal(compare(0x5a4010,0x960c56),reverse?134-letter.charCodeAt(0):letter.charCodeAt(0));
    put(0xae2ec8,reverse?129:1);
    for (const [j,other] of [...'CEABECDE'].entries()) {
      put(b+0x34,j);
      put(a+0x38,3);
      put(b+0x38,7);
      const expected=letter===other?(reverse?1:-1):letter<other?-1:1;
      assert.equal(compare(0x5a4010),expected);
    }
  }
}
console.log('signed, distance and spell category/name prefix/cost comparisons passed');
