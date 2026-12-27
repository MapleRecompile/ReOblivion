// Dispatch only. Never run a switch arm with synthetic arguments.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {w,bytes,get,r} from './stream_fixture.mjs';

const profile=JSON.parse(await readFile(new URL(
  '../../profiles/tes4-1.0.228-cb6aa2fb/post-window.json',import.meta.url)));
const batch=profile.find(s=>s.kind==='reviewed-switch-batch');
let cases=0;
const unique=new Set();
for (const [guard,site] of batch.guardsAndSites) {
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
assert.equal(cases,2481);
assert.equal(unique.size,755);
console.log(batch.guardsAndSites.length,'guarded tables,',cases,'Wasm dispatches,',unique.size,'distinct destinations');
