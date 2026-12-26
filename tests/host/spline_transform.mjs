// Compare the translated compressed interpolators to de Boor evaluation of
// an open uniform cubic spline. Test data is generated locally.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const {createRuntime}=await import('../../web/host/runtime.mjs');
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const rt=createRuntime(w,{layout,imports});
// Run both original CRT initializers for the fast quaternion normalization.
for (const init of [0x9ce060,0x9ce080]) {
  w.enter(init);
  assert.equal(w.run(10),1);
}
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=p=>mem.getUint32(p,true),put=(p,v)=>mem.setUint32(p,v,true);
const float=(p,v)=>mem.setFloat32(p,v,true);
const obj=0x19000000,data=obj+256,basis=data+128,out=basis+128,points=out+128,scalar=points+512;
function construct(entry,p,size,table) {
  put(p-4,11);
  put(p+size,22);
  w.enter(entry);
  const sp=r[4];
  for (let i=0;i<10 && w.pc()!==0x401ea0;i++) assert.equal(w.run(1),0);
  assert.deepEqual([w.pc(),get(r[4]+4)],[0x401ea0,size]);
  const saved=r.slice();
  w.enter(get(r[4]));
  r.set(saved);
  r[4]+=4;
  r[0]=p;
  assert.equal(rt.run().reason,'returned','constructor '+entry.toString(16)+' stopped at '+w.pc().toString(16));
  assert.deepEqual([r[0],r[4],get(p),get(p-4),get(p+size)],[p,sp+4,table,11,22]);
}
construct(0x785de0,obj,96,0xa437a0);
construct(0x787280,data,24,0xa43b70);
construct(0x7879c0,basis,40,0xa43bf8);
for (const offset of [60,64,68]) assert.equal(get(obj+offset),65535);
for (let offset=72;offset<96;offset+=4) assert.equal(get(obj+offset),0x7f7fffff);
put(obj+20,data);
put(obj+24,basis);
put(data+12,points);
float(obj+12,2);
float(obj+16,6);
construct(0x7863a0,scalar,44,0xa43920);
assert.equal(get(scalar+32),65535);
put(scalar+20,data);
put(scalar+24,basis);
float(scalar+12,2);
float(scalar+16,6);
function sample(t,p=obj) {
  const count=p===obj?8:1;
  put(out-4,123);
  put(out+4*count,456);
  w.enter(get(get(p)+(p===obj?76:92)));
  const sp=r[4];
  r[1]=p;
  float(sp+4,2+4*t);
  put(sp+8,0);
  put(sp+12,out);
  const status=w.run(2000);
  assert.deepEqual([status,r[0]&255,r[4],get(out-4),get(out+4*count)],[1,1,sp+16,123,456],
    'sample stopped at '+w.pc().toString(16));
  return Array.from({length:count},(_,i)=>mem.getFloat32(out+4*i,true));
}
function cubic(values,t) {
  const last=values.length-3,x=t*last,span=Math.min(Math.floor(x),last-1)+3;
  const knot=i=>Math.max(0,Math.min(last,i-3));
  const d=values.slice(span-3,span+1);
  for (let k=1;k<=3;k++) for (let j=3;j>=k;j--) {
    const i=span-3+j,u=(x-knot(i))/(knot(i+4-k)-knot(i));
    d[j]=(1-u)*d[j-1]+u*d[j];
  }
  return d[3];
}
// An absent handle preserves the previously stored value at a new time.
float(scalar+28,-3.25);
assert.deepEqual(sample(0.25,scalar),[-3.25]);
let samples=0;
for (const n of [4,5,6,7,8,12]) {
  put(basis+8,n);
  float(basis+28,-1);
  float(obj+8,-1);
  const axes=[];
  let offset=0;
  for (const [channel,width] of [3,4,1].entries()) {
    const center=[-1,0.5,1][channel],half=[2,0.25,0.5][channel];
    put(obj+60+channel*4,offset);
    float(obj+72+channel*8,center);
    float(obj+76+channel*8,half);
    const values=Array.from({length:width},()=>[]);
    for (let j=0;j<n;j++) for (const axis of values) {
      const v=(offset*7919)%65535-32767;
      mem.setInt16(points+2*offset++,v,true);
      axis.push(center+half*v/32767);
    }
    axes.push(...values);
  }
  put(data+20,offset);
  // Reuse the final, nonzero-offset scale channel for scalar interpolation.
  put(scalar+32,get(obj+68));
  float(scalar+36,1);
  float(scalar+40,0.5);
  float(scalar+8,-1);
  for (let step=0;step<=16;step++) {
    const t=step/16;
    const expected=axes.map(values=>cubic(values,t));
    // Apply the game's piecewise reciprocal square root approximation
    // to the independently evaluated cubic components.
    const coefficient=p=>mem.getFloat32(p,true);
    const factor=x=>(x-coefficient(0xa421bc))*coefficient(0xb4a698)+coefficient(0xb4a69c);
    const squared=expected.slice(3,7).reduce((sum,x)=>sum+x*x,0);
    let scale=factor(squared);
    for (const threshold of [0xa421c8,0xa421c4])
      if (squared<=coefficient(threshold)) scale*=factor(scale*scale*squared);
    for (let i=3;i<=6;i++) expected[i]*=scale;
    const actual=sample(t);
    for (let i=0;i<8;i++) assert.ok(Math.abs(actual[i]-expected[i])<1e-5,
      JSON.stringify({n,t,i,actual,expected}));
    assert.deepEqual(sample(t),actual);
    const result=sample(t,scalar);
    assert.ok(Math.abs(result[0]-expected[7])<1e-5);
    assert.equal(mem.getFloat32(scalar+8,true),2+4*t);
    assert.deepEqual(sample(t,scalar),result);
    samples++;
  }
}
console.log(samples,'cubic spline translations, normalized rotations, scales, scalars and cache hits passed');
