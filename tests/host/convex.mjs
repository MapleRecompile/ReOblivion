// Compare the native transformed bounds with all eight transformed corners.
// For support queries store vertices as groups of four x, y and z lanes.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=p=>mem.getUint32(p,true),put=(p,v)=>mem.setUint32(p,v,true);
const floats=(p,v)=>v.forEach((x,i)=>mem.setFloat32(p+i*4,x,true));
const vec=p=>[0,4,8].map(i=>mem.getFloat32(p+i,true));
const shape=0x19000000,xf=shape+128,output=shape+256,points=shape+384;
function slot(i,...args) {
  w.enter(get(get(shape)+4*i));
  r[1]=shape;
  const sp=r[4];
  args.forEach((v,j)=>put(sp+4+j*4,v));
  const code=w.run(2048);
  assert.deepEqual([code,r[4]],[1,sp+4+4*args.length],'stop '+w.pc().toString(16));
  return r[0];
}
put(shape,0xa4f134);
assert.equal(slot(2),9);
const half=[2,4,1],center=[3,-1,5];
floats(shape+12,[0.5,...half,0,...center,0]);
put(output-4,42);
put(output+32,43);
for (const angle of [0,0.2,0.8,1.5,2.3,3.1,4,5.8]) {
  const s=Math.sin(angle),c=Math.cos(angle);
  floats(xf,[c,0,s,0,0,1,0,0,-s,0,c,0,4,-7,0.25,0]);
  const corners=Array.from({length:8},(_,i)=>{
    const [x,y,z]=center.map((v,j)=>v+((i>>j)&1?1:-1)*half[j]);
    return [c*x-s*z+4,y-7,s*x+c*z+0.25];
  });
  slot(3,xf,0x3e800000,output);
  for (const [j,sign] of [-1,1].entries()) {
    const xyz=vec(output+j*16);
    for (let axis=0;axis<3;axis++) {
      const bound=Math.max(...corners.map(p=>sign*p[axis]))+0.75;
      assert.ok(Math.abs(sign*xyz[axis]-bound)<2e-6);
    }
  }
}
put(shape+0x30,points);
put(shape+0x34,2);
put(shape+0x3c,8);
for (let mask=0;mask<16;mask++) {
  const vertices=Array.from({length:8},(_,i)=>[i<4?i-3:(mask>>(i-4))&1?i:-i,i*7+3,13-i]);
  for (let k=0;k<8;k++) for (let axis=0;axis<3;axis++)
    floats(points+(k>>2)*48+16*axis+4*(k&3),[vertices[k][axis]]);
  for (const dir of [[1,0,0],[-1,0,0],[0,1,0],[0,0,1],[3,-1,1]]) {
    floats(xf,[...dir,0]);
    slot(9,xf,output);
    const dots=vertices.map(v=>dir.reduce((sum,x,i)=>sum+x*v[i],0));
    const index=get(output+12)-0x3f000000;
    assert.equal(dots[index],Math.max(...dots));
    assert.deepEqual(vec(output),vertices[index]);
  }
}
assert.deepEqual([get(output-4),get(output+32)],[42,43]);
console.log('eight convex bounds, all 16 support masks and 80 direction queries passed');
