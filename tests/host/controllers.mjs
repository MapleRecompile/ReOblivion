// Exercise the translated controller chain, including the active but empty
// manager. No sequence playback is simulated by this fixture.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>mem.setUint32(p,v,true);
const owner=0x9000000,manager=owner+512,multi=manager+256;
put(manager,0xa3b1c0);
put(multi,0xa3c828);
for (const order of [[],[manager],[multi,manager],[manager,multi]]) {
  put(owner+12,order[0]??0);
  order.forEach((p,i)=>put(p+52,order[i+1]??0));
  for (const active of [0,8]) {
    put(manager+8,active);
    w.enter(0x475580);
    r[1]=owner;
    r[3]=123; r[6]=234; r[7]=345;
    const sp=r[4],seen=[];
    put(sp+4,0x3f000000);
    put(sp+8,0);
    let stop=0;
    for (let i=0;i<64 && !stop;i++) {
      if (w.pc()===0x7030f0 || w.pc()===0x7294a0) {
        seen.push(r[1]);
        assert.equal(mem.getUint32(r[4]+4,true),0x3f000000);
      }
      stop=w.run(1);
    }
    assert.deepEqual(seen,order);
    assert.deepEqual([stop,r[4],r[3],r[6],r[7]],[1,sp+12,123,234,345]);
  }
}
console.log('translated controller chains passed');

// Drive the active multi-target path. Each blend reads one cached transform.
// Changing the target's update bit must leave its old local transform intact.
const blends=owner+1024,targets=blends+128;
put(multi+8,8);
put(multi+0x3c,blends);
put(multi+0x40,targets);
put(multi+0x44,2);
const f32=(p,n)=>new Float32Array(mem.buffer,mem.byteOffset+p,n);
for (let i=0;i<2;i++) {
  const b=blends+48*i,t=owner+2048+i*512,source=owner+3200+i*128;
  put(targets+4*i,t);
  put(b,0xa3d8b0);
  mem.setUint8(b+14,1);
  put(b+24,source);
  put(source,0xa423f8);
  mem.setFloat32(source+8,0.5,true);
  f32(source+12,8).set([1+i,2+i,-3-i,...(i?[0,0,0,2]:[1,0,0,0]),i?-2:1]);
}
for (let mask=0;mask<4;mask++) {
  for (let i=0;i<2;i++) {
    const t=mem.getUint32(targets+4*i,true);
    put(t+0x100,mask&(1<<i)?2:0);
    f32(t+0x118,13).fill(77);
  }
  w.enter(0x7294a0);
  const sp=r[4];
  r[1]=multi;
  mem.setFloat32(sp+4,0.5,true);
  assert.equal(w.run(512),1,'update stopped at '+w.pc().toString(16));
  assert.equal(r[4],sp+8);
  for (let i=0;i<2;i++) {
    const t=mem.getUint32(targets+4*i,true);
    const sign=i?-1:1;
    const expected=mask&(1<<i)?[sign,0,0,0,sign,0,0,0,1,1+i,2+i,-3-i,i+1]:Array(13).fill(77);
    assert.deepEqual(Array.from(f32(t+0x118,13),n=>n+0),expected);
  }
}
console.log('translated target flags, position, normalized rotation and scale passed');

const blend=owner+4096,child=blend+64,out=child+64;
put(blend,0xa40cb0);
put(blend+24,child);
put(child,0xa40d68);
for (const active of [0,1]) for (const value of [0,0.5,-1.25,7]) {
  mem.setUint8(blend+14,active);
  f32(child+8,2).set([0.25,value]);
  f32(out,1)[0]=42;
  w.enter(mem.getUint32(mem.getUint32(blend,true)+92,true));
  const sp=r[4];
  r[1]=blend;
  f32(sp+4,1)[0]=0.25;
  put(sp+8,0);
  put(sp+12,out);
  assert.equal(w.run(512),1,'float blend stop '+w.pc().toString(16));
  assert.deepEqual([r[4],r[0]&255,f32(out,1)[0]],[sp+16,active,active?value:42]);
  assert.equal(f32(blend+8,1)[0],0.25);
}
console.log('translated empty and cached float blends passed');

// Inspect both x87 weights before the sequence hands them to its tracks.
// States 2/5 fade in, 3/4 fade out. Inputs before the start are clamped.
const sequence=owner+4608;
for (const state of [0,1,2,3,4,5,6,7,0xffffffff]) for (const time of [1,2,3,4,5]) {
  put(sequence+0x44,state);
  f32(sequence+0x3c,1)[0]=13;
  f32(sequence+0x48,3).set([0,2,6]);
  w.enter(0x716130);
  const sp=r[4];
  r[1]=sequence;
  f32(sp+4,1)[0]=time;
  put(sp+8,0);
  if (!state) {
    assert.equal(w.run(32),1);
    assert.equal(r[4],sp+12);
    continue;
  }
  const goal=state===6?0x7162a2:0x71633a;
  for (let n=0;n<32 && w.pc()!==goal;n++) assert.equal(w.run(1),0);
  assert.equal(w.pc(),goal);
  const t=Math.max(0,(time-2)/4);
  assert.deepEqual([...f32(r[4]+4,2)],[state===2?t:state===3?1-t:1,state===5?t:state===4?1-t:1]);
  assert.equal(f32(sequence+0x4c,1)[0],state===1?13:2);
  if (state!==6) {
    assert.equal(w.run(4),1);
    assert.equal(r[4],sp+12);
  }
}
console.log('translated sequence state dispatch and fade weights passed');

// Independent linear/step expectations at either end and between keys.
// Keep guards on both sides of the output and check cdecl stack ownership.
const left=owner+5000,right=left+64,sample=right+64;
f32(left,5).set([0,2,4,-8,0]);
f32(right,5).set([1,6,-4,8,1]);
for (const [pc,n,step] of [[0x6ec900,1,false],[0x6ef930,1,true],
                            [0x6ecc80,3,false],[0x6efd10,3,true],
                            [0x6ec4e0,4,false],[0x6ef570,4,true]]) {
  for (const t of [0,0.25,0.5,0.75,1]) {
    f32(sample-4,6).fill(123);
    w.enter(pc);
    const sp=r[4];
    f32(sp+4,1)[0]=t;
    put(sp+8,left);
    put(sp+12,right);
    put(sp+16,sample);
    assert.equal(w.run(128),1,'sample stop '+w.pc().toString(16));
    const a=step?Number(t===1):t;
    const want=[2+4*a,4-8*a,-8+16*a,a].slice(0,n);
    assert.equal(r[4],sp+4);
    assert.deepEqual(Array.from(f32(sample-4,n+2),x=>x+0),[123,...want,123]);
  }
}
console.log('translated scalar, vector and color linear/step sampling passed');
for (const t of [0,0.25,0.5,0.75,1]) {
  put(left+4,0);
  put(right+4,1);
  put(sample,0xcccccccc);
  w.enter(0x6ef1c0);
  const sp=r[4];
  f32(sp+4,1)[0]=t;
  put(sp+8,left);
  put(sp+12,right);
  put(sp+16,sample);
  assert.equal(w.run(128),1);
  assert.equal(r[4],sp+4);
  assert.equal(mem.getUint32(sample,true),0xcccccc00+Number(t===1));
}
console.log('translated boolean step and single-byte store passed');

// NiPathInterpolator integrates the length of the position derivative.
// The step implementation uses the opposite difference to the linear one.
const key=owner+6000,next=key+128;
f32(key,4).set([0,2,4,-8]);
f32(next,4).set([1,6,-4,8]);
for (const [pc,coeff] of [[0x6ecd10,0],[0x6efd60,0],[0x6e9e60,0x1c],[0x6ed660,0x28]]) {
  if (coeff) f32(key+coeff,9).set([1,2,3,4,5,6,7,8,9]);
  for (const t of [0,0.25,0.5,0.75,1]) {
    f32(sample-4,5).fill(-123);
    w.enter(pc);
    const sp=r[4];
    f32(sp+4,1)[0]=t;
    put(sp+8,key);
    put(sp+12,next);
    put(sp+16,sample);
    const want=coeff?[1,2,3].map(x=>x+2*t*(x+3)+3*t*t*(x+6)):
      pc===0x6ecd10?[4,-8,16]:[-4,8,-16];
    assert.equal(w.run(128),1,'path derivative '+w.pc().toString(16));
    assert.equal(r[4],sp+4);
    assert.deepEqual([...f32(sample-4,5)],[-123,...want,-123]);
  }
}
console.log('translated linear, step and both cubic path derivatives passed');
