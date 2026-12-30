import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonBounds} from '../../web/host/prison_bounds.mjs';

const obj=0x12000,data=0x13000,skin=0x14000,root=0x15000,bones=0x16000,records=0x17000;
const identity=[1,0,0,0,1,0,0,0,1];
function fixture() {
  const mem=new Uint32Array(0xc00000/4),f=new Float32Array(mem.buffer);
  const put=(p,v)=>mem[p/4]=v,fill=(p,v)=>f.set(v,p/4);
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  const bounds=prisonBounds({mem,get:p=>mem[p>>>2],valid});
  put(obj,0xa3e100);put(obj+0x208,data);put(obj+0x100,0x8e);
  fill(obj+0x14c,[...identity,2,3,4,1]);
  return {put,fill,update:()=>bounds.shape(obj),flags:()=>mem[obj/4+64],
    sphere:()=>Array.from(f.slice(obj/4+66,obj/4+70))};
}

test('rigid bounds use world rotation, translation and scale and only clear the changed flag',()=>{
  const {put,fill,update,flags,sphere}=fixture();
  fill(obj+0x14c,[0,-1,0,1,0,0,0,0,1,2,3,4,2]);
  fill(data+12,[3,4,5,6]);
  assert.equal(update(),true);
  assert.deepEqual(sphere(),[-6,9,14,12]);
  assert.equal(flags(),14);
  put(obj+0x100,0x8e);
  assert.equal(update(),true);
  assert.equal(flags(),0x8e);
});

test('skin bounds merge current bones, including containment, then undo the root transform',()=>{
  const {put,fill,update,sphere,flags}=fixture();
  put(obj+0x20c,skin);put(skin+8,data);put(skin+16,root);put(skin+20,bones);
  fill(root+0x14c,[...identity,10,0,0,2]);
  fill(data+12,[...identity,1,0,0,1]);
  put(data+64,3);put(data+68,records);
  for (let i=0;i<3;i++) {
    const bone=0x20000+i*0x1000;
    put(bones+4*i,bone);
    fill(bone+0x14c,[...identity,10+4*i,0,0,1]);
    fill(records+76*i+52,[0,0,0,2]);
  }
  assert.equal(update(),true);
  assert.deepEqual(sphere(),[5,3,4,3]);
  fill(records+76+52,[0,0,0,12]);
  assert.equal(update(),true);
  assert.deepEqual(sphere(),[5,3,4,6]);
  put(obj+0x100,0x8e);
  for (const [p,bad,good] of [[data+64,129,3],[bones+4,3,0x21000],[skin+16,0,root],[obj,1,0xa3e100]]) {
    put(p,bad);
    assert.equal(update(),false);
    assert.deepEqual(sphere(),[5,3,4,6]);
    assert.equal(flags(),0x8e);
    put(p,good);
  }
});

test('ordinary nodes compose parent and local transforms but leave collision callbacks to TES4',()=>{
  const mem=new Uint32Array(0x20000/4),f=new Float32Array(mem.buffer);
  const bounds=prisonBounds({mem,get:p=>mem[p/4],valid:(p,n)=>p>=65536 && p+n<=mem.byteLength});
  const local=[...identity,1,2,3,0.5],world=()=>Array.from(f.slice(obj/4+83,obj/4+96));
  mem[obj/4]=0xa3af90;
  f.set(local,obj/4+70);
  assert.ok(bounds.world(obj));
  assert.deepEqual(world(),local);
  mem[obj/4+65]=root;
  f.set([0,-1,0,1,0,0,0,0,1,2,3,4,2],root/4+83);
  assert.ok(bounds.world(obj));
  assert.deepEqual(world(),[0,-1,0,1,0,0,0,0,1,-2,5,10,1]);
  mem[obj/4+100]=data;
  f.fill(0,root/4+83,root/4+96);
  assert.equal(bounds.world(obj),false);
  assert.equal(world()[12],1);
});
