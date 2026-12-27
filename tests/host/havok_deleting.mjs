// Exercise all reviewed slot-zero wrappers, replacing type-specific cleanup
// and the allocator only. Use a shared child for the reference-counted cases.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {w,r,bytes,get,put,dest} from './stream_fixture.mjs';

const seeds=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/post-window.json'));
const {tables}=seeds.find(b=>b.kind==='havok-deleting-batch');
const owner=dest,child=owner+128,heap=child+64;
const previous=get(0xb49468);
put(0xb49468,heap);
put(heap,heap+16);
put(heap+16+20,0x401dd0);
const children=new Map([[0x6f8090,8],[0x78daa0,8],[0x7d7080,12],[0x7d7650,16]]);
let cleanups=0;
for (const [table] of tables) for (const flags of [0,1]) {
  put(owner,Number(table));
  put(owner+4,96);
  put(child+4,0x20020);
  const pc=get(get(owner));
  const offset=children.get(pc);
  if (offset) put(owner+offset,child);
  w.enter(pc);
  const sp=r[4];
  put(sp+4,flags);
  r[1]=owner;
  if (bytes[pc+3]===0xe8) {
    assert.equal(w.run(1),0);
    const ret=pc+8;
    assert.deepEqual([w.pc(),r[1],r[4],get(r[4])],[(ret+get(pc+4))>>>0,owner,sp-8,ret]);
    const saved=r.slice();
    w.enter(ret);
    r.set(saved);
    r[4]+=4;
    cleanups++;
  }
  if (flags) {
    for (let n=0;n<64 && w.pc()!==0x401dd0;n++) assert.equal(w.run(1),0);
    const ret=get(r[4]);
    assert.deepEqual([w.pc(),r[1],get(r[4]+4),get(r[4]+8)],[0x401dd0,heap,owner,96]);
    assert.ok(get(r[4]+12)>0 && get(r[4]+12)<=63);
    const saved=r.slice();
    w.enter(ret);
    r.set(saved);
    r[4]+=16;
  }
  assert.equal(w.run(64),1);
  assert.deepEqual([r[4],r[0],get(child+4)],[sp+8,owner,offset?0x10020:0x20020]);
}
put(0xb49468,previous);
assert.equal(cleanups,60);
assert.equal(tables.length,38);
console.log('38 Havok deleting wrappers with both deletion flags passed');
