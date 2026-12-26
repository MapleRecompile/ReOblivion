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
