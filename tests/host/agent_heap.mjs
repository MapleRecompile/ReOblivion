// Use the original class-to-byte translation and both aligned heap adapters.
import assert from 'node:assert/strict';
import {w,r,get,put,bytes,dest} from './stream_fixture.mjs';

const heap=dest,globalMap=heap+256,localMap=heap+1024,storage=heap+2048;
put(heap,0xa39ea0);
put(0xb4946c,globalMap);
const start=(slot,...args)=>{
  w.enter(get(get(heap)+4*slot));
  r[1]=heap;
  args.forEach((value,i)=>put(r[4]+4+4*i,value));
  return r[4];
};
const until=target=>{
  for (let n=0;n<32 && w.pc()!==target;n++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),target);
};
function resume(pop,result) {
  const saved=r.slice();
  w.enter(get(r[4]));
  r.set(saved);
  r[4]+=4+pop;
  r[0]=result;
  assert.equal(w.run(32),1);
}
for (const local of [false,true]) for (let skew=0;skew<16;skew++) {
  const index=12,category=28,raw=storage+skew,size=local?96:64;
  put(globalMap+0xbc+4*index,64);
  put(localMap+0xbc+4*index,96);
  bytes.fill(0xcd,raw-4,raw+size+20);
  const sp=start(6,index,category);
  const tls=get(get(0xe00000+0x2c)+4*get(0xb54440));
  assert.ok(tls);
  put(tls+0x19c,local?localMap:0);
  until(0x6f4590);
  assert.deepEqual([r[1],get(r[4]+4),get(r[4]+8)],[heap,size,category]);
  until(0x401db0);
  assert.deepEqual([r[1],get(r[4]+4),get(r[4]+8)],[0xaae940,size+16,1]);
  resume(8,raw);
  const aligned=storage+16;
  assert.deepEqual([r[4],r[0],bytes[aligned-1]],[sp+12,aligned,16-skew]);
  bytes.fill(0x45,aligned,aligned+size);
  start(7,aligned,index,category);
  // Each w.enter starts with a fresh TLS image, including on release.
  put(tls+0x19c,local?localMap:0);
  until(0x6f4610);
  assert.deepEqual([r[1],get(r[4]+4),get(r[4]+8),get(r[4]+12)],[heap,aligned,size,category]);
  until(0x401dd0);
  assert.deepEqual([r[1],get(r[4]+4)],[0xaae940,raw]);
  resume(4,0);
  assert.deepEqual([r[4],get(raw-4),get(raw+size+16)],[sp+16,0xcdcdcdcd,0xcdcdcdcd]);
}
console.log('thread-local and fallback class maps, 16 alignments and raw releases passed');
