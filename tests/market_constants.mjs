// Compare the 13-slot landscape constant map with the translated sorter.
// Model the two single-threaded reference imports on the same guest words.
import assert from 'node:assert/strict';
import {load} from '../tools/perf/trial_wasm.mjs';
import {prisonStates} from '../web/host/prison_states.mjs';

const {w}=await load(process.argv[2]??'build/release');
const mem=new Uint32Array(w.memory.buffer,w.guest(),0x10000000);
const r=new Uint32Array(mem.buffer,w.regs(),9);
const get=p=>mem[p/4],put=(p,n)=>mem[p/4]=n;
const {sortConstants}=prisonStates({mem,get,valid:(p,n)=>p>=65536 && !(p%4) && p+n<=mem.byteLength});
const sp=0x9001000,map=sp+256,list=sp+512,entry=sp+1024;
const region=mem.subarray(list/4,entry/4+13*16);
let count=0;
for (const site of [0x8b9cc5,0x8bab93,0x8bba7c]) for (let mask=0;mask<8192;mask++) {
  w.enter(0x9343f0);
  put(sp,site);put(map,0xa5e160);put(map+16,list);put(map+20,0xd0010);put(map+24,0x1000d);
  put(0xb53d1c,1);put(0xb53d18,0);put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);
  r.set([0,map,0,123,sp,12,43,56,0x9343f0]);
  for (let i=0;i<13;i++) {
    const ptr=entry+i*64;
    put(list+i*4,ptr);put(ptr+4,1+i);put(ptr+8,mask>>i&1);
  }
  const cpu=r.slice(),before=region.slice();
  for (let i=0;r[8]!==site && i<2000;i++) {
    if (r[8]===0xc00190 || r[8]===0xc001a0) {
      const p=get(r[4]+4);
      put(p,get(p)+(r[8]===0xc00190?1:-1));
      r[0]=get(p);r[8]=get(r[4]);r[4]+=8;
    } else w.run(1);
  }
  assert.equal(r[8],site);
  const expected=region.slice();
  region.set(before);
  assert.ok(sortConstants(cpu,true));
  assert.deepEqual(cpu.slice(3),r.slice(3));
  assert.deepEqual(expected,region);
  count++;
}
console.log({count});
