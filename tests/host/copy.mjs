// Compare the translated CRT routine against an independent overlap-safe copy.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/refined','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const memory=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const base=0x9000000;
const region=new Uint8Array(w.memory.buffer,w.guest()+base,2048);
const seed=Uint8Array.from(region,(_,i)=>(i*197+Math.floor(i/7)*31) & 255);
const lengths=[...Array.from({length:48},(_,i)=>i),63,64,65,255,256,257,511,512,513];
const entry=Number(process.argv[3]??0x965270);
assert.ok([0x965270,0x962120].includes(entry));
let count=0;
for (const length of lengths) for (let align=0;align<4;align++)
  for (const delta of [-640,-31,-4,-3,-2,-1,0,1,2,3,4,31,640]) {
    const src=768+align, dst=src+delta;
    const expected=seed.slice();
    expected.set(seed.slice(src,src+length),dst);
    region.set(seed);
    w.enter(entry);
    const sp=regs[4];
    [base+dst,base+src,length].forEach((v,i)=>memory.setUint32(sp+4*(i+1),v,true));
    regs[5]=1; regs[6]=2; regs[7]=3;
    const stop=w.run(100);
    const scenario=JSON.stringify({length,align,delta,pc:w.pc().toString(16)});
    assert.equal(stop,1,scenario);
    assert.equal(regs[0],base+dst,scenario);
    assert.equal(regs[4],sp+4,scenario);
    assert.deepEqual([...regs.slice(5)],[1,2,3],scenario);
    assert.equal(w.flags()&0x400,0,scenario);
    assert.ok(region.every((v,i)=>v===expected[i]),scenario);
    count++;
  }
console.log(count,'translated CRT copies matched with guards, return values and DF');
