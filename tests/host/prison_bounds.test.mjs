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
  return {put,fill,mem,f,bounds,update:()=>bounds.shape(obj),flags:()=>mem[obj/4+64],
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

test('subtree updates merge rigid children in order and stop before any child callback',()=>{
  const mem=new Uint32Array(0xc00000/4),f=new Float32Array(mem.buffer);
  const put=(p,v)=>mem[p/4]=v;
  const bounds=prisonBounds({mem,get:p=>mem[p/4],valid:(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength});
  const node=0xa3af90,rigid=0xa3e830,other=obj+0x400,branch=obj+0x800;
  put(node+0x60,0x7008c0);put(rigid+0x60,0x6fd390);put(rigid+0x74,0x706ab0);
  put(node+0x74,0x400170);put(rigid+0x78,0x400168);
  put(root,node);put(root+0x204,records);put(root+0x208,3<<16);
  mem.set([branch,0,other],records/4);
  put(branch,node);put(branch+0x104,root);put(branch+0x204,records+16);put(branch+0x208,1<<16);
  put(records+16,obj);
  f.set([...identity,1,2,3,1],root/4+83);
  f.set([...identity,0,0,0,1],branch/4+70);
  f.set([0,0,0,1],data/4+3);
  for (const a of [obj,other]) {
    put(a,rigid);put(a+0x104,a===obj?branch:root);put(a+0x208,data);
    f.set([...identity,a===obj?0:4,0,0,1],a/4+70);
  }
  for (const offset of [12,0x184,0x190,0x20c]) {
    put(other+offset,data);
    assert.equal(bounds.children(root,true),false);
    assert.equal(f[obj/4+92],0);
    put(other+offset,0);
  }
  put(other+0x184,bones);put(bones+8,skin);put(skin+12,records);
  assert.equal(bounds.children(root,true),false);
  put(skin+12,0);put(bones,bones);
  assert.equal(bounds.children(root,true),false);
  put(bones,0);
  assert.ok(bounds.children(root,true));
  assert.deepEqual([...f.slice(root/4+66,root/4+70)],[3,2,3,3]);
  assert.deepEqual([...f.slice(branch/4+66,branch/4+70)],[1,2,3,1]);
  put(root+0x208,257<<16);
  assert.equal(bounds.children(root,false),false);
});

test('geometry updates require a known idle collision callback',()=>{
  const mem=new Uint32Array(0xc00000/4);
  const bounds=prisonBounds({mem,get:p=>mem[p/4],valid:(p,n)=>p>=65536 && p+n<=mem.byteLength});
  mem[obj/4+100]=data;
  mem[data/4]=records;
  for (const vt of [0xa3e100,0xa3e830]) {
    mem[obj/4]=vt;
    for (const method of [0x710940,0x718f90,0x710580]) {
      mem[records/4+20]=method;
      for (const [mode,flags,idle] of [[0,2,true],[0,1,false],[0,64,false],[2,1,false],
                                       [2,65,true],[3,1,true],[3,64,true]]) {
        mem[0xb4878c/4]=mode;
        mem[data/4+3]=flags;
        mem[obj/4+83]=123;
        const allowed=idle && method!==0x710580;
        assert.equal(bounds.world(obj),allowed);
        assert.equal(mem[obj/4+83],allowed?0:123);
      }
    }
  }
});

test('only detached bodies with the completed blend skip the secondary collision update',()=>{
  const mem=new Uint32Array(0xc00000/4),f=new Float32Array(mem.buffer);
  const get=p=>mem[p/4],put=(p,v)=>mem[p/4]=v;
  const bounds=prisonBounds({mem,get,valid:(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength});
  put(obj,0xa3af90);put(obj+0x190,data);
  put(data,records);put(records+80,0x710940);put(data+12,9);
  put(data+16,skin);put(skin+8,root);
  f[0x9eb4e0/4]=f[data/4+5]=1;
  assert.ok(bounds.world(obj));
  for (const [p,v] of [[root+8,obj],[data+28,1],[data+20,0x3f7fffff],[data+12,65],
      [records+80,0x718f90],[skin+8,3],[data+16,3]]) {
    const saved=get(p);
    put(p,v);
    assert.equal(bounds.world(obj),false);
    put(p,saved);
  }
});

test('upward propagation reads live child spheres and commits only a complete fold',()=>{
  const mem=new Uint32Array(0xc00000/4),f=new Float32Array(mem.buffer);
  const get=p=>mem[p/4],put=(p,v)=>mem[p/4]=v;
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  const {fold}=prisonBounds({mem,get,valid});
  put(obj,0xa3af90);put(obj+0x204,data);put(obj+0x208,4<<16);
  mem.set([skin,0,root,bones],data/4);
  f.set([1,2,3,2],skin/4+66);f.set([7,2,3,2],bones/4+66);
  const sphere=()=>Array.from(f.slice(obj/4+66,obj/4+70));
  assert.ok(fold(obj));
  assert.deepEqual(sphere(),[4,2,3,5]);
  f[skin/4+66]=4;
  put(data+12,1);
  assert.equal(fold(obj),false);
  assert.deepEqual(sphere(),[4,2,3,5]);
  put(data+12,bones);
  assert.ok(fold(obj));
  assert.deepEqual(sphere(),[5.5,2,3,3.5]);
  put(obj+0x208,0);
  assert.ok(fold(obj));
  assert.deepEqual(sphere(),[5.5,2,3,0]);
});

test('a collision transform rotates only idle bodies and preserves the active callback frame',()=>{
  const {put,fill,mem,f,bounds}=fixture();
  const sp=0x20000,w=obj/4+83,rotation=[0,-1,0,1,0,0,0,0,1];
  const cpu=new Uint32Array([0,obj,0,0,sp,0,0,obj,0x706ab0]);
  put(sp,0x7008e0);put(obj,0xa3af90);put(obj+0x104,root);put(obj+0x190,data);
  put(data,records);put(data+8,obj);
  fill(root+0x14c,[...identity,10,20,30,2]);
  fill(obj+0x118,[...identity,1,2,3,3]);
  fill(data+40,rotation);
  assert.equal(bounds.collision(cpu),false);
  assert.deepEqual([...f.slice(w,w+13)],[...identity,2,3,4,1]);
  put(records+80,0x710580);
  assert.ok(bounds.collision(cpu));
  assert.deepEqual([...f.slice(w,w+13)],[...rotation,12,24,36,6]);
  assert.deepEqual([cpu[4],cpu[8]],[sp+4,0x7008e0]);
  cpu[4]=sp;
  put(data+12,65);put(data+16,skin);
  assert.ok(bounds.collision(cpu));
  assert.deepEqual([...cpu.slice(0,3)],[sp-52,data,mem[w+9]]);
  assert.deepEqual([cpu[4],cpu[8]],[sp-52,0x706afd]);
  assert.deepEqual([...f.slice(sp/4-13,sp/4)],[...identity,12,24,36,6]);
  assert.deepEqual([bounds.callbacks(),bounds.rotations()],[1,1]);
});
