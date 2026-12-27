import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {bytes,dest,get,put,releases,slot} from './stream_fixture.mjs';

const seeds=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/post-window.json'));
const {tables}=seeds.find(s=>s.kind==='map-releases');
const buckets=dest+128;
assert.equal(tables.length,29);
// The derived object must already have unlinked its nodes before base cleanup.
for (const [table,,entry] of tables) for (const flag of [0,1]) {
  const vptr=Number(table)+0x400000;
  bytes.fill(0,dest,buckets+16);
  put(dest,vptr);
  put(dest+4,4);
  put(dest+8,buckets);
  assert.equal(get(vptr),Number(entry)+0x400000);
  releases.push(buckets);
  if (flag) releases.push(dest);
  assert.equal(slot(dest,0,flag),dest);
  assert.deepEqual([get(dest),get(dest+12),releases.length],[vptr,0,0]);
}
console.log('All 29 map base destructors released empty bucket arrays under both deletion flags');
