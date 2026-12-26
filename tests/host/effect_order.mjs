// Exercise the comparator's first key through the call to fetch its name.
// Leave the name lookup and CRT formatting to the full game trace.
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
const entry=0x9000000,item=entry+128,base=item+128,override=base+128;
put(entry+12,item);
put(item+28,base);
mem.setFloat32(entry+24,2.25,true);
mem.setFloat32(entry+28,7.5,true);
let cases=0;
for (const flags of [0,128,256,384]) for (const custom of [false,true]) {
  for (const [school,letter] of [...'CEADFBZZ'].entries()) {
    put(base+88,flags);
    put(item+24,custom?override:0);
    put(override+4,school);
    put(base+100,custom?7-school:school);
    w.enter(0x68ac80);
    put(r[4]+4,entry);
    for (let i=0;i<64 && w.pc()!==0x413250;i++) assert.equal(w.run(1),0);
    assert.deepEqual([w.pc(),r[1],get(r[4]),String.fromCharCode(r[3]&255)],
      [0x413250,item,0x68ad40,letter]);
    assert.equal(mem.getFloat32(r[4]+16,true),flags&128?1000:7.5);
    assert.equal(mem.getFloat32(r[4]+20,true),flags&256?1000:2.25);
    cases++;
  }
}
console.log(cases,'translated effect sort keys passed');
