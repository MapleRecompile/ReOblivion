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

// The solver requests 128 KiB plus an aligned sentinel. Test exactly
// enough space, one byte short and both release routes in the original TLS.
const policy=storage+256,arena=policy+64,out=arena+128,base=out+256,amount=0x20010;
w.enter(0x818740);
r[1]=policy;
assert.equal(w.run(8),1);
assert.deepEqual([get(policy),get(policy+8)],[0xa53d44,0x20000]);
function scratch(index) {
  w.enter(get(get(policy)+4*index));
  r[1]=policy;
  const sp=r[4],tls=get(get(0xe00000+0x2c)+4*get(0xb54440));
  assert.ok(tls);
  put(tls+0x19c,arena);
  put(sp+4,0);
  put(sp+8,0);
  put(sp+12,out);
  return sp;
}
for (const overflow of [false,true]) {
  put(arena,arena+64);
  put(arena+64+12,0x6f4590);
  put(arena+64+16,0x6f4610);
  put(arena+0x20,base);
  put(arena+0x2c,base+amount-Number(overflow));
  bytes.fill(0xcd,out-4,out+36);
  const start=scratch(3),allocated=overflow?base+amount:base;
  if (overflow) {
    until(0x6f4590);
    assert.deepEqual([r[1],get(r[4]+4)],[arena,amount]);
    resume(4,allocated);
  } else assert.equal(w.run(32),1);
  assert.deepEqual([r[4],r[0],get(arena+0x20)],[start+16,0,overflow?base:base+amount]);
  assert.deepEqual(Array.from({length:10},(_,i)=>get(out-4+4*i)),
    [0xcdcdcdcd,2,1000,1000,1000,3,4,allocated,amount-16,0xcdcdcdcd]);
  put(arena+0x28,overflow?allocated:0);
  const release=scratch(6);
  if (overflow) {
    until(0x6f4610);
    assert.deepEqual([r[1],get(r[4]+4)],[arena,allocated]);
    resume(4,0);
  } else assert.equal(w.run(32),1);
  assert.deepEqual([r[4],get(arena+0x20)],[release+16,allocated]);
}
console.log('simulation TLS scratch size, overflow delegation and release passed');
