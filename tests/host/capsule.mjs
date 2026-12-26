// Validate the runtime capsule against transformed endpoints in guest units.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=a=>mem.getUint32(a,true),put=(p,v)=>mem.setUint32(p,v,true);
const floats=(p,v)=>v.forEach((x,i)=>mem.setFloat32(p+i*4,x,true));
const read=(p,n=3)=>Array.from({length:n},(_,i)=>mem.getFloat32(p+i*4,true));
const shape=0x19000000,points=shape+128,xf=shape+256,out=shape+384;
function call(pc,...args) {
  w.enter(pc);
  r[1]=shape;
  const sp=r[4];
  args.forEach((v,i)=>put(sp+4+i*4,v));
  const code=w.run(1000);
  assert.deepEqual([code,r[4]],[1,sp+4+args.length*4],'stop '+w.pc().toString(16));
  return r[0];
}
const slot=(i,...args)=>call(get(get(shape)+4*i),...args);
const word=x=>new Uint32Array(new Float32Array([x]).buffer)[0];
const a=[-1,2,7],b=[3,-6,5],radius=0.5;
floats(points,[...a,11,...b,12]);
put(shape+4,48);
assert.equal(call(0x7d9e80,points,points+16,word(radius)),shape);
assert.deepEqual([get(shape),get(shape+4),get(shape+12),slot(2),slot(12)],[0xa4c088,0x10030,word(radius),8,2]);
put(out-4,101);
put(out+32,102);
slot(8,out);
assert.deepEqual(read(out,8),[...a,radius,...b,radius]);
for (const [basis,translate] of [
  [[[1,0,0],[0,1,0],[0,0,1]],[0,0,0]],
  [[[0,1,0],[-1,0,0],[0,0,1]],[-4,5,6]],
  [[[0,0,1],[1,0,0],[0,1,0]],[5,-8,19]]
]) {
  floats(xf,[...basis,translate].flatMap(v=>[...v,0]));
  const transform=v=>translate.map((t,i)=>t+v.reduce((s,x,j)=>s+x*basis[j][i],0));
  const x=transform(a),y=transform(b);
  for (const tolerance of [0,0.125,1]) {
    slot(3,xf,word(tolerance),out);
    assert.deepEqual(read(out),x.map((v,i)=>Math.min(v,y[i])-radius-tolerance));
    assert.deepEqual(read(out+16),x.map((v,i)=>Math.max(v,y[i])+radius+tolerance));
  }
}
for (let x=-2;x<=2;x++) for (let y=-2;y<=2;y++) for (let z=-2;z<=2;z++) {
  const dir=[x,y,z];
  floats(xf,[...dir,0]);
  const dot=v=>dir.reduce((s,d,i)=>s+d*v[i],0);
  slot(9,xf,out);
  // FCOMP against zero followed by TEST AH,5 / JP includes equality.
  const second=dot(b)>=dot(a);
  assert.deepEqual(read(out),second?b:a,JSON.stringify({dir,da:dot(a),db:dot(b)}));
  assert.equal(get(out+12),second?0x3f000010:0x3f000000);
}
assert.deepEqual([get(out-4),get(out+32)],[101,102]);
console.log('runtime capsule endpoints, nine transformed bounds and 125 support directions passed');

// A vertical radius-1 capsule spans y=-3..3 including its two caps.
floats(points,[0,-2,0,0,0,2,0,0]);
call(0x7d9e80,points,points+16,word(1));
const hit=out+128;
function cast(start,end,limit=1) {
  floats(xf,[...start,0,...end,0]);
  floats(out,[7,8,9,0]);
  put(out+16,23);
  put(out+20,word(limit));
  put(hit,0xabababab);
  slot(5,hit,xf,out);
  assert.equal(get(hit)>>>8,0xababab);
  return [get(hit)&255,read(out+20,1)[0],read(out),get(out+16)];
}
// Reference results from the 1.0.228 x86 routine at 007DA230 in Unicorn
// 2.1.4. For rays along the axis, both directions select the upper cap.
for (const [start,end,fraction,normal] of [
  [[-4,0,0],[4,0,0],0.375,[-1,0,0]],
  [[0,-6,0],[0,6,0],Math.fround(7/12),[0,-1,0]],
  [[0,6,0],[0,-6,0],0.25,[0,1,0]],
  [[0,0,5],[0,0,-5],Math.fround(0.4),[0,0,1]],
  [[-4,0,1],[4,0,1],0.5,[0,0,1]]
]) {
  const [found,t,n,key]=cast(start,end);
  assert.deepEqual([found,t,key],[1,fraction,0xffffffff]);
  // Normalization uses RSQRTSS followed by one refinement.
  for (let i=0;i<3;i++) assert.ok(Math.abs(normal[i]-n[i])<=2**-22);
}
for (const [start,end,limit] of [
  [[-4,0,1.1],[4,0,1.1],1],[[0,0,0],[4,0,0],1],
  [[-4,0,0],[4,0,0],0.25],[[-4,0,0],[4,0,0],0.375],[[0,-6,0],[0,-1,0],1]
]) assert.deepEqual(cast(start,end,limit),[0,limit,[7,8,9],23]);
console.log('capsule ray fractions, normals and untouched miss results passed');
