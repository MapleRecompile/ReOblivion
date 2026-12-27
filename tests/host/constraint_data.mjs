// Query the original Havok objects, separately from the bhk stream wrappers.
import assert from 'node:assert/strict';
import {get,put,bytes,dest,invoke,slot} from './stream_fixture.mjs';

const info=dest+512,island=dest+1024,world=dest+1280,dispatcher=dest+1536;
put(world+0x7c,dispatcher);
put(dispatcher+0x1bf8,512);
put(dispatcher+0x1bfc,128);
assert.equal(invoke(island,0x7c6850,world),island);
const totals=()=>Array.from({length:5},(_,i)=>get(island+8+4*i));
assert.deepEqual([get(island),get(island+28),...totals()],[0xa4b884,world,0,0,0,0,0]);
const layouts=[];
let peak=0,total=0,schemas=0,results=0;
for (const [ctor,table,type,size,schema,count,runtime,optional] of [
  [0x759b70,0xa40bb4,2,272,68,7,60,false], // limited hinge
  [0x802bb0,0xa4ed4c,8,48,28,1,8,true],   // stiff spring
  [0x802db0,0xa4ed98,7,336,108,9,72,false], // ragdoll
  [0x803560,0xa4eddc,6,288,84,7,60,false], // prismatic
  [0x805690,0xa4ee88,1,208,44,5,40,true], // hinge
]) {
  bytes.fill(0xcd,dest-4,info+20);
  assert.equal(invoke(dest,ctor),dest);
  assert.deepEqual([get(dest-4),get(dest),slot(dest,3)],[0xcdcdcdcd,table,type]);
  slot(dest,8,info);
  assert.deepEqual(Array.from({length:6},(_,i)=>get(info-4+4*i)),
    [0xcdcdcdcd,0,size,schema,count,0xcdcdcdcd]);
  const saved=info+64+layouts.length*16;
  bytes.copyWithin(saved,info,info+16);
  layouts.push(saved);
  slot(island,3,dest,saved);
  peak=Math.max(peak,size);
  total+=size;
  schemas+=schema;
  results+=count;
  assert.deepEqual(totals(),[peak,total,schemas,0,results]);
  // A 24-byte malleable wrapper delegates both queries. Only the solver
  // layout grows, once per level. Keep the real child's last reference.
  const outer=dest+384,inner=outer+32;
  put(dest+4,0x10010);
  for (const [wrapper,child,depth] of [[inner,dest,1],[outer,inner,2]]) {
    put(wrapper,0xa4495c);
    put(wrapper+4,0x10018);
    put(wrapper+12,0);
    put(info+32,wrapper);
    invoke(info+28,0x7903e0,child);
    assert.equal(get(wrapper+12),child);
    assert.equal(get(child+4)>>>16,2);
    assert.equal(slot(wrapper,3),13);
    slot(wrapper,8,info);
    assert.deepEqual(Array.from({length:6},(_,i)=>get(info-4+i*4)),
      [0xcdcdcdcd,0,size,schema+depth*64,count+depth*2,0xcdcdcdcd]);
  }
  for (const enabled of [1,0]) {
    put(info-4,77);
    put(info+8,88);
    const used=enabled || !optional;
    slot(dest,4,enabled,info);
    assert.deepEqual([get(info-4),get(info),get(info+4),get(info+8)],
      [77,used?runtime:0,used?count:0,88]);
    put(info,99);
    put(info+4,99);
    slot(outer,4,enabled,info);
    assert.deepEqual([get(info-4),get(info),get(info+4),get(info+8)],
      [77,used?runtime:0,used?count:0,88]);
  }
  for (const [wrapper,child] of [[outer,inner],[inner,dest]]) {
    assert.equal(slot(wrapper,0,0),wrapper);
    assert.equal(get(wrapper),0xa01ce4);
    assert.equal(get(child+4)>>>16,1);
  }
}
console.log('five native constraint types, solver layouts and optional runtime buffers passed');

// A separate buffer count has its own add/subtract slots. Removing the
// largest contributor first leaves the maximum allocation requirement intact.
slot(island,5,33);
slot(island,6,5);
for (const i of [2,0,3,1,4]) {
  const p=layouts[i];
  slot(island,4,dest,p);
  total-=get(p+4);
  schemas-=get(p+8);
  results-=get(p+12);
  assert.deepEqual(totals(),[336,total,schemas,28,results]);
}
slot(island,6,28);
assert.deepEqual(totals(),[336,0,0,0,0]);
put(info,512);
put(info+4,80);
put(info+8,32);
put(info+12,2);
slot(island,3,dest,info);
assert.deepEqual(totals(),[512,80,32,0,2]);
slot(island,4,dest,info);
assert.deepEqual(totals(),[512,0,0,0,0]);
assert.equal(get(island+28),world);
console.log('island totals, independent counter and retained solver peak passed');

// Continue can recreate variable-length contact data as well as fixed
// layouts. Preserve the canaries around the four-word output on every call.
function expectLayout(receiver,expected) {
  bytes.fill(0xcd,info-4,info+20);
  slot(receiver,8,info);
  assert.deepEqual(Array.from({length:6},(_,i)=>get(info-4+4*i)),
    [0xcdcdcdcd,...expected,0xcdcdcdcd]);
}
for (const [table,size,schema,count] of [
  [0xa4ed10,256,72,8],[0xa4eec4,144,36,3],[0xa5011c,272,88,7],[0xa53ab0,288,64,7]
]) {
  put(dest,table);
  expectLayout(dest,[0,size,schema,count]);
}
put(dest,0xa4ee48);
[100,120,32,3].forEach((x,i)=>put(dest+12+i*4,x));
expectLayout(dest,[100,120,32,3]);
const forward=dest+256;
put(forward,0xa44a68);
put(forward+12,dest);
assert.equal(invoke(dest,0x81da30,0),dest);
assert.deepEqual([get(dest),get(dest+0x3c)],[0xa53f7c,0]);
for (const n of [0,1,2,4,16]) {
  put(dest+0x3c,n);
  const extra=Number(n>=2);
  const layout=[48*n+128,(n+2)*48+32*extra,4*n+44+4*extra,n+2+extra];
  expectLayout(dest,layout);
  expectLayout(forward,layout);
  put(info,99);
  put(info+4,99);
  slot(dest,4,1,info);
  assert.deepEqual([get(info),get(info+4)],[0,0]);
}
console.log('seven restored constraint layouts and contact count threshold passed');
