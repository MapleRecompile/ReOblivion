import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {bytes,dest,put,get,slot,invoke,releases} from './stream_fixture.mjs';

const seeds=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/post-window.json'));
const {tables}=seeds.find(s=>s.kind==='ni-type-slots');
const base=0x400000;
const obj=dest,renderer=obj+1024,map=renderer+4096;
const seen=new Set();
for (const [name,table,,init,getter] of tables) {
  put(obj,base+Number(table));
  assert.equal(get(get(obj)+4),base+Number(getter));
  const addr=slot(obj,1);
  assert.equal(addr,get(base+Number(init)+11),name);
  seen.add(addr);
}
assert.equal(seen.size,77);

// Light disposal calls the renderer back with the base table already installed.
bytes.fill(0,obj,map+64);
put(obj,0xa3ee98);
assert.equal(slot(obj,1),0xb49304);
put(renderer+0x8bc,map);
put(map,0xa3b114);
put(map+4,1);
put(map+8,map+32);
assert.equal(invoke(renderer,0x6cc2b0,obj)&255,0);
assert.equal(invoke(renderer,0x6cc2b0,0)&255,0);
put(renderer,renderer+16);
put(renderer+16+0xbc,0x6cc2b0);
put(0xae8000,renderer);
for (const flag of [0,1]) {
  bytes.fill(0,obj,obj+1024);
  put(obj,0xa3ee98);
  invoke(obj+0x80,0x401000);
  releases.push(0,0); // Two empty base allocations still go through free.
  if (flag) releases.push(obj);
  assert.equal(slot(obj,0,flag),obj);
  assert.equal(get(obj),0x9fba10);
  assert.equal(releases.length,0);
}
console.log('77 NiRTTI identities and NiLight renderer removal through both deletion paths passed');
