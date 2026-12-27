// Dispatch only. Never run a switch arm with synthetic arguments.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {w,bytes,get,r,put,obj,invoke} from './stream_fixture.mjs';

const profile=JSON.parse(await readFile(new URL(
  '../../profiles/tes4-1.0.228-cb6aa2fb/post-window.json',import.meta.url)));
const sites=profile.filter(s=>s.kind==='reviewed-switch-batch').flatMap(b=>b.guardsAndSites);
let cases=0;
const unique=new Set();
for (const [guard,site] of sites) {
  const start=Number(guard)+0x400000,jump=Number(site)+0x400000;
  const cmp=bytes[start];
  assert.ok([0x83,0x81,0x3d].includes(cmp));
  const bound=cmp===0x83?bytes[start+2]:get(start+(cmp===0x3d?1:2));
  assert.ok(bound<4096);
  assert.equal(get(jump)&0xffff,0x24ff);
  const reg=bytes[jump+2]>>3&7;
  const table=get(jump+3);
  const remap=bytes[jump-7]===15 && bytes[jump-6]===0xb6;
  const entry=remap?jump-7:jump;
  const source=remap?bytes[jump-5]&7:reg;
  assert.notEqual(source,4);
  const inclusive=bytes[entry-2]===0x77 || (get(entry-6)&65535)===0x870f;
  assert.ok(inclusive || bytes[entry-2]===0x73 || (get(entry-6)&65535)===0x830f);
  for (let i=0;i<bound+Number(inclusive);i++) {
    const slot=remap?bytes[get(jump-4)+i]:i;
    const expected=get(table+slot*4);
    w.enter(entry);
    r[source]=i;
    assert.equal(w.run(1),0,'unmapped selector '+site);
    assert.equal(w.pc(),expected,'wrong arm '+site+' index '+i);
    cases++;
    unique.add(expected);
  }
}
assert.equal(cases,3407);
assert.equal(unique.size,1202);
// The Continue path computes (a << 3 | b) - 9 before saving ESI/EDI.
// Check every mapped pair and both unsigned default boundaries.
for (let i=-1;i<=17;i++) {
  w.enter(0x82e8d0);
  put(r[4]+12,(i+9)>>3);
  put(r[4]+16,(i+9)&7);
  assert.equal(w.run(1),0);
  if (i<0 || i>16) assert.equal(w.pc(),0x82ef31);
  else {
    assert.equal(w.pc(),0x82e8f2);
    assert.equal(w.run(1),0);
    assert.equal(w.pc(),get(0x82ef38+4*bytes[0x82ef54+i]));
    if (i===2) assert.equal(w.pc(),0x82ead1);
  }
}
// Exercise both entries to the allocation diagnostic table, stopping
// before reporting a failure. EDI is callee-saved on the zero path.
for (const i of [0,1,13,14,0xffffffff]) {
  w.enter(i===0?0x405785:0x405787);
  r[7]=i;
  assert.equal(w.run(1),0);
  if (i>13) assert.equal(w.pc(),0x405a67);
  else {
    assert.equal(w.pc(),0x405790);
    assert.equal(w.run(1),0);
    assert.equal(w.pc(),get(0x405ac4+i*4));
  }
}
// Invalid bytecodes must still enter the original INT3 default.
for (const selector of [7,255]) {
  w.enter(0x81bac4);
  r[1]=obj;
  bytes[obj+0x1a]=selector;
  assert.equal(w.run(1),0);
  assert.equal(w.pc(),0x81bad0);
  assert.equal(w.run(2),0);
  assert.equal(w.pc(),0x81c0e6);
  assert.equal(w.run(1),5);
}
// Null receiver field enters the selector with a constant 7, bypassing CMP.
put(obj+4,0);
assert.equal(invoke(obj,0x402aa0),[3,0,1,2][bytes[0x402b00+7]]);
// Entry at the last POP must preserve ESI from the stack and skip the
// default store which clears the object's field on the other path.
for (const first of [0x5fbf53,0x5fbf5a]) {
  w.enter(first);
  put(obj+0x60,0x11223344);
  r[6]=obj;
  r[3]=42;
  r[4]-=8;
  put(r[4],0x12345678);
  put(r[4]+4,99);
  assert.equal(w.run(4),1);
  assert.deepEqual([get(obj+0x60),r[6],r[3],r[0]&255],[first===0x5fbf53?0:0x11223344,0x12345678,99,42]);
}
console.log(sites.length,'guarded tables,',cases,'Wasm dispatches,',unique.size,'distinct destinations');
