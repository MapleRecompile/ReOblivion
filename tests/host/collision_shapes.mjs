// Exercise the original shape constructors and cached backing-store paths.
// The two synthetic backing stores avoid any dependency on Havok allocation.
import {createRuntime} from '../../web/host/runtime.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const json=async path=>JSON.parse(await readFile(path));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const rt=createRuntime(w,{layout,imports});
const view=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const put=(p,v)=>view.setUint32(p,v,true),get=p=>view.getUint32(p,true);
const obj=0x9000000,payload=obj+128,flag=obj+256;
function invoke(pc,args=[],receiver=obj) {
  w.enter(pc);
  regs[1]=receiver;
  const sp=regs[4];
  args.forEach((v,i)=>put(sp+4+i*4,v));
  assert.equal(rt.run({blockBudget:256}).reason,'returned','shape stop '+w.pc().toString(16));
  assert.equal(regs[4],sp+4+4*args.length);
  return regs[0];
}
for (const [ctor,table,desc,size] of [[0x799830,0xa45840,0xb4bb04,32],[0x7568e0,0xa11dac,0xb497e8,96]]) {
  put(obj+20,0xccbbaa99);
  assert.equal(invoke(ctor),obj);
  assert.equal(get(obj),table);
  assert.equal(get(obj+20),0xccbbaa99);
  assert.equal(invoke(get(table+4)),desc);
  assert.equal(invoke(get(table+26*4)),size);
  assert.equal(get(obj+12),0);
  put(obj+12,payload);
  put(flag,0xabababab);
  assert.equal(invoke(get(table+29*4),[flag+1]),payload);
  assert.equal(get(flag),0xabab00ab);
}
console.log('translated bhk final tables, type, size and cached buffer flag passed');

// Native Havok tables sit immediately after the NiStream wrapper tables.
// Follow the tree's GetAabb into the child using the actual critical section.
const tree=obj,child=payload,code=flag,data=obj+384,points=obj+512,matrix=obj+640,out=obj+768;
const floats=(p,values)=>values.forEach((x,i)=>view.setFloat32(p+i*4,x,true));
const read3=p=>[0,4,8].map(offset=>view.getFloat32(p+offset,true));
w.enter(get(0x9eb064)); // InitializeCriticalSection, return through a guest ret.
regs[4]-=8;
put(regs[4],0x818730);
put(regs[4]+4,0xb4d780);
assert.equal(rt.run().reason,'returned');
put(tree,0xa4523c);
put(tree+12,child);
put(tree+16,code);
put(child,0xa45584);
put(child+16,data);
put(data+12,3);
put(data+24,points);
floats(points,[-1,2,4, 5,0,1, 2,-3,-2]);
floats(child+32,[2,3,0.5,1,0.25]);
floats(matrix,[0,1,0,0, -1,0,0,0, 0,0,1,0, 8,10,12,1]);
floats(code+16,[2,-3,4,8]);
for (const scale of [1,2,0.5]) {
  floats(tree+20,[scale]);
  put(out-4,0xabababab);
  put(out+32,0xabababab);
  invoke(get(get(tree)+12),[matrix,0x3f000000,out]);
  assert.deepEqual(read3(out),[1.25,7.25,10.25]);
  assert.deepEqual(read3(out+16),[17.75,20.75,14.75]);
  assert.deepEqual([get(out-4),get(out+32)],[0xabababab,0xabababab]);
  assert.deepEqual([...read3(code+16),view.getFloat32(code+28,true)],[2,-3,4,8]);
  assert.deepEqual([get(0xb4d7f8),get(0xb4d7fc),get(0xb4d788)],[0,0,0]);
}
console.log('MOPP to packed shape bounds, rotation, tolerance and scale restoration passed');

// Wrap the same MOPP shape in the character phantom. A world tolerance of 1
// should reproduce the half-unit margin above, without changing the transform.
const phantom=obj,wrapped=obj+1024,world=obj+1152,info=obj+1280;
const memory=new Uint8Array(view.buffer,view.byteOffset,view.byteLength);
memory.copyWithin(wrapped,tree,tree+32);
memory.copyWithin(wrapped+64,child,child+64);
put(wrapped+12,wrapped+64);
memory.copyWithin(phantom+0x70,matrix,matrix+64);
put(phantom,0xa4bdd8);
put(phantom+8,world);
put(world+0x74,info);
put(phantom+20,wrapped);
for (const tolerance of [1,0,2]) {
  floats(info+8,[tolerance]);
  memory.fill(0xcd,out,out+32);
  invoke(get(get(phantom)+20),[out]);
  const margin=tolerance/2;
  assert.deepEqual(read3(out),[1.75-margin,7.75-margin,10.75-margin]);
  assert.deepEqual(read3(out+16),[17.25+margin,20.25+margin,14.25+margin]);
  assert.deepEqual([get(out-4),get(out+32)],[0xabababab,0xabababab]);
  assert.deepEqual(memory.slice(phantom+0x70,phantom+0xb0),memory.slice(matrix,matrix+64));
}
console.log('phantom to MOPP bounds, world tolerance and transform passed');

// Parent rotates +90 degrees about Z. Local offset (2,3,4) must therefore
// move the center from (8,10,12) to (5,12,16), with X and Y extents swapped.
const transformed=obj+1408,box=obj+1536;
put(phantom+20,transformed);
put(transformed,0xa4b138);
put(transformed+12,box);
floats(transformed+32,[1,0,0,0, 0,1,0,0, 0,0,1,0, 2,3,4,1]);
put(box,0xa45f80);
floats(box+12,[0.25,1,2,3,0]);
for (const tolerance of [0,1]) {
  floats(info+8,[tolerance]);
  memory.fill(0xcd,out,out+32);
  invoke(get(get(phantom)+20),[out]);
  const margin=0.25+tolerance/2;
  assert.deepEqual(read3(out),[3-margin,11-margin,13-margin]);
  assert.deepEqual(read3(out+16),[7+margin,13+margin,19+margin]);
  assert.deepEqual([get(out-4),get(out+32)],[0xabababab,0xabababab]);
}
console.log('phantom to transform to box composition and combined margins passed');

const sphere=obj+1664;
put(phantom+20,sphere);
for (const [radius,tolerance] of [[0.25,0],[2,1],[1.5,2]]) {
  const bits=new Uint32Array(Float32Array.of(radius).buffer)[0];
  memory.fill(0xcd,sphere-4,sphere+20);
  assert.equal(invoke(0x7d3c70,[bits],sphere),sphere);
  assert.deepEqual([get(sphere),view.getUint16(sphere+6,true),get(sphere+8),get(sphere+12)],
    [0xa4be54,1,0,bits]);
  floats(info+8,[tolerance]);
  memory.fill(0xcd,out,out+32);
  invoke(get(get(phantom)+20),[out]);
  const extent=radius+tolerance/2;
  assert.deepEqual(read3(out),[8-extent,10-extent,12-extent]);
  assert.deepEqual(read3(out+16),[8+extent,10+extent,12+extent]);
  assert.deepEqual([get(out-4),get(out+32)],[0xabababab,0xabababab]);
  assert.deepEqual([get(sphere-4),get(sphere+16)],[0xcdcdcdcd,0xcdcdcdcd]);
}
console.log('sphere constructor, rotated phantom translation and world tolerance passed');

// The convex wrapper stores its child at +16, unlike hkTransformShape.
// Reuse the same rotated parent, but let the real constructor copy the
// translation and acquire a reference to the box.
const convex=obj+1792,local=transformed+32;
put(box+4,0x10020);
put(phantom+20,convex);
memory.fill(0xcd,convex-4,convex+100);
assert.equal(invoke(0x809620,[box,local],convex),convex);
assert.deepEqual([get(convex),get(convex+12),get(convex+16),get(box+4)],
  [0xa4f1b0,get(box+12),box,0x20020]);
assert.equal(invoke(get(get(convex)+8),[],convex),15);
assert.deepEqual(memory.slice(convex+32,convex+96),memory.slice(local,local+64));
memory.fill(0,local,local+64);
for (const tolerance of [0,1,2]) {
  floats(info+8,[tolerance]);
  memory.fill(0xcd,out,out+32);
  invoke(get(get(phantom)+20),[out]);
  const margin=0.25+tolerance/2;
  assert.deepEqual(read3(out),[3-margin,11-margin,13-margin]);
  assert.deepEqual(read3(out+16),[7+margin,13+margin,19+margin]);
  assert.deepEqual([get(out-4),get(out+32)],[0xabababab,0xabababab]);
}
assert.equal(invoke(get(get(convex)),[0],convex),convex);
assert.deepEqual([get(convex),get(box+4)],[0xa01ce4,0x10020]);
assert.deepEqual([get(convex-4),get(convex+96)],[0xcdcdcdcd,0xcdcdcdcd]);
console.log('convex transform composition, copied vectors, margins and child reference passed');

// Character bounds use the translation directly, even for a rotated phantom.
const controller=obj+1920;
memory.fill(0xcd,controller-4,controller+52);
put(phantom+20,controller);
put(controller,0xa4850c);
floats(controller+16,[1,2,3,0]);
floats(controller+32,[-10,2,-4,0]);
const shapeBytes=memory.slice(controller-4,controller+52);
for (const tolerance of [0,0.25,1,2]) {
  floats(info+8,[tolerance]);
  memory.fill(0xcd,out,out+32);
  invoke(get(get(phantom)+20),[out]);
  const margin=tolerance/2;
  assert.deepEqual(read3(out),[-3-margin,10-margin,5-margin]);
  assert.deepEqual(read3(out+16),[-1+margin,14+margin,11+margin]);
  assert.deepEqual([get(out-4),get(out+32)],[0xabababab,0xabababab]);
  assert.deepEqual(memory.slice(controller-4,controller+52),shapeBytes);
}
console.log('character phantom offset, anisotropic bounds and half world tolerance passed');
