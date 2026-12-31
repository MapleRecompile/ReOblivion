// Run the release dispatcher and the same supplemental module as the player.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {load} from '../../tools/perf/trial_wasm.mjs';
import {legacyMenu} from '../../web/host/menu_settings.mjs';

const dir=process.argv[2]??'build/release';
const {w}=await load(dir);
w.initialize_sections();
w.bind_imports();
const fetchOriginal=globalThis.fetch;
globalThis.fetch=async()=>new Response(await readFile(join(dir,'menu_blocks_local.mjs')));
const supplement=await legacyMenu(w);
globalThis.fetch=fetchOriginal;
const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
const mem=new Uint32Array(w.memory.buffer,w.guest(),w.capacity()/4);
const get=p=>mem[p/4],put=(p,v)=>mem[p/4]=v;
const obj=0x19000000,array=obj+128,old=obj+256,next=obj+512,allocator=obj+1024;
const table=0xa41b88,body=obj+2048,sp=0x19010000,ret=0x401010;
assert.equal(get(table+12),0x7dc610);
put(obj,table);put(obj+24,body);
for (const count of [0,1,3]) for (const grow of [false,true]) {
  const capacity=grow?count:count+1;
  w.enter(get(get(obj)+12));
  cpu[1]=obj;cpu[4]=sp;cpu[6]=111;cpu[7]=222;
  put(sp,ret);put(sp+4,array);
  put(array,old);put(array+4,count);put(array+8,capacity|0x80000000);
  // The original 0x749690 grows the inline array using a seeded free list.
  put(0xb54440,0);put(0xb4946c,allocator);
  put(allocator+48,1);put(allocator+52,next);put(allocator+120,1);
  mem.fill(0xdeadbeef,old/4,old/4+8);
  mem.fill(0xdeadbeef,next/4,next/4+8);put(next,0);
  for (let i=0;i<count;i++) put(old+4*i,body+4+i);
  const seen=[];
  for (let i=0;cpu[8]!==ret;i++) {
    assert.ok(i<200,hex(cpu[8]));
    const status=w.run(1);
    if (status===0) continue;
    assert.equal(status,3,hex(cpu[8]));
    seen.push(cpu[8]);
    assert.equal(supplement(w.regs(),w.guest()),1,hex(cpu[8]));
  }
  assert.deepEqual(seen,grow?[0x7dc610,0x7dc627,0x7dc62f,0x7dc632]:[0x7dc610,0x7dc632]);
  assert.deepEqual([cpu[4],cpu[6],cpu[7],cpu[0]],[sp+8,111,222,count+1]);
  const data=get(array);
  assert.equal(data,grow?next:old);
  assert.equal(get(array+4),count+1);
  assert.equal(get(array+8)&0x3fffffff,grow?Math.max(1,count*2):capacity);
  for (let i=0;i<count;i++) assert.equal(get(data+4*i),body+4+i);
  assert.equal(get(data+count*4),body);
  assert.equal(get(data+count*4+4),0xdeadbeef);
}
// The other virtual slots must reach their original direct calls and
// branches. Do not dispatch unrelated addresses in the same code range.
for (const [slot,entry,target] of [[2,0x76e320,0x718d20],[5,0x76e250,0x7b50f0],[6,0x76e2a0,0x76e2b9]]) {
  assert.equal(get(table+slot*4),entry);
  w.enter(entry);
  cpu[1]=obj;cpu[4]=sp;
  put(sp,ret);put(sp+4,array);put(array+4,0);
  assert.equal(w.run(1),3);
  assert.equal(supplement(w.regs(),w.guest()),1);
  assert.equal(cpu[8],target);
}
w.enter(0x7dc611);
assert.equal(supplement(w.regs(),w.guest()),0);
assert.equal(cpu[8],0x7dc611);
function hex(pc){return '0x'+pc.toString(16);}
console.log('Mouse spring entity lists passed with and without growth');
