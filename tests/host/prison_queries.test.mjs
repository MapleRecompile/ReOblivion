import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonQueries} from '../../web/host/prison_queries.mjs';

const sp=0x10000,node=0x11000,owner=0x12000,obj=0x13000,parent=0x14000;
const list=0x15000,vertices=0x16000,out=0x17000;
function fixture() {
  const mem=new Uint32Array(0xc00000/4),cpu=new Uint32Array(9);
  const f=new Float32Array(mem.buffer);
  const get=p=>mem[p/4],put=(p,v)=>mem[p/4]=v;
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  cpu[4]=sp;cpu[1]=node;
  return {f,mem,cpu,get,put,...prisonQueries({get,mem,valid})};
}

test('convex support rounds each SSE operation and resolves ties within and across groups',()=>{
  const {f,mem,cpu,get,put,support}=fixture();
  put(node,0xa4850c);put(node+48,vertices);put(node+52,2);
  put(sp,0x831efd);put(sp+4,obj);put(sp+8,out);
  f.set([1,1,1],obj/4);
  f.set([1,16777216,1,3, 1,1,1,0, 1,-16777216,1,0,
    3,3,3,3, 0,0,0,0, 0,0,0,0],vertices/4);
  assert.ok(support(cpu));
  assert.deepEqual([...f.slice(out/4,out/4+3)],[3,0,0]);
  assert.equal(get(out+12),0x3f000003);
  assert.equal(cpu[0],get(out+12));
  assert.equal(cpu[4],sp+12);
  assert.equal(cpu[8],0x831efd);
  cpu[4]=sp;
  f[vertices/4+16]=1;
  assert.ok(support(cpu));
  assert.equal(get(out+12),0x3f000004);
  cpu[4]=sp;
  f[vertices/4]=NaN;
  assert.equal(support(cpu),false);
  assert.equal(mem[out/4+3],0x3f000004);
  put(node+52,129);
  assert.equal(support(cpu),false);
});

function lighting(ret=0x86aabd) {
  const t=fixture(),{cpu,put,f}=t;
  cpu[3]=cpu[5]=owner;cpu[6]=node;
  put(sp,0x868170);put(sp+4,ret===0x86aabd?parent:owner);
  put(sp+8,3);put(sp+28,ret);put(sp+32,obj);put(sp+36,node);
  put(node,0x9fef54);put(owner+0x100,node);
  f.set([-1,2,0,1],(obj+0x108)/4);
  return t;
}

test('frustum rejects an outside tangent but still clears other satisfied planes',()=>{
  const {cpu,put,f,get,light}=lighting();
  put(owner+0x14c,1);put(owner+0x1b0,3);
  f.set([1,0,0,0,0,1,0,0],(owner+0x150)/4);
  put(sp+48,owner);put(sp+52,0x86ab76);put(sp+56,obj);
  put(0xb4f240,1);put(parent,0xa3af90);
  put(parent+0x204,list);put(parent+0x208,4<<16);
  put(list,obj);put(list+8,obj+0x200);put(list+12,obj+0x400);
  f.set([-2,2,0,1],(obj+0x308)/4);
  f.set([0,2,0,1],(obj+0x508)/4);
  assert.ok(light(cpu));
  assert.equal(cpu[0],0);
  assert.equal(get(owner+0x1b0),1);
  assert.equal(get(sp+40),2);
  assert.deepEqual([cpu[3],cpu[4],cpu[6],cpu[8]],[3,sp+40,parent,0x86aabd]);
});

test('point light follows the moving sphere, excludes tangency and declines unknown callers',()=>{
  const {cpu,put,f,light}=lighting(0x864af7);
  f.set([3,2,0],(node+0x170)/4);f[(node+0x29c)/4]=3;
  assert.ok(light(cpu));assert.equal(cpu[0],0);
  cpu[4]=sp;cpu[3]=owner;cpu[6]=node;
  f[(obj+0x108)/4]=0;
  assert.ok(light(cpu));assert.equal(cpu[0],1);
  cpu[4]=sp;cpu[3]=owner;cpu[6]=node;
  put(sp+28,0x864af8);
  assert.equal(light(cpu),false);
  assert.equal(cpu[4],sp);
});

test('camera skips hidden and rejected siblings, leaving visible callbacks and the plane mask intact',()=>{
  const {cpu,put,f,get,cull}=fixture();
  put(sp,0x701383);put(sp+4,obj);
  cpu[1]=cpu[3]=owner;cpu[7]=parent;
  put(owner,0xa3b66c);put(owner+0x8c,3);
  put(parent+0x204,list);put(parent+0x208,5<<16);
  put(list,obj);put(list+8,obj+0x200);put(list+12,obj+0x400);put(list+16,obj+0x600);
  f.set([1,0,0,0, 0,1,0,0],(owner+0x2c)/4);
  f.set([-1,3,0,1],(obj+0x108)/4);
  put(obj+0x300,1);
  f.set([2,-2,0,1],(obj+0x508)/4);
  f.set([0,0,0,1],(obj+0x708)/4);
  assert.ok(cull(cpu));
  assert.deepEqual([cpu[4],cpu[6],cpu[8],get(owner+0x8c)],[sp+8,3,0x701383,3]);
  cpu[4]=sp;cpu[6]=4;put(sp+4,obj+0x600);
  const before=cpu.slice();
  assert.equal(cull(cpu),false);
  assert.deepEqual(cpu,before);
  cpu[6]=0;put(sp+4,obj);
  for (const [p,bad] of [[sp,0x708a72],[list,obj+4],[parent+0x208,1025<<16],[owner+0x8c,0]]) {
    const good=get(p);
    put(p,bad);
    assert.equal(cull(cpu),false);
    put(p,good);
  }
  f[(obj+0x108)/4]=NaN;
  assert.equal(cull(cpu),false);
});

test('light list advances across misses, updating masks but stopping before a visible light',()=>{
  const {cpu,put,f,get,light}=lighting(0x864af7);
  cpu[5]=list;
  put(sp+60,0x98e848);put(sp+72,obj);put(sp+76,node);
  put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);put(0x9fef58,0x400184);
  put(node+4,2);
  put(list,list+12);put(list+8,parent);
  put(parent+0x100,node);put(parent+0x14c,1);put(parent+0x1b0,3);
  f.set([1,0,0,0,0,1,0,0],(parent+0x150)/4);
  // The first point light misses. The next frustum rejects, then
  // another frustum intersects and needs the normal callback.
  const visible=owner+0x400;
  put(list+20,visible);put(visible+0x100,node);put(visible+0x14c,1);put(visible+0x1b0,1);
  f.set([0,1,0,0],(visible+0x150)/4);
  assert.ok(light(cpu));
  assert.equal(cpu[0],0);
  assert.equal(cpu[5],list+12);
  assert.equal(get(parent+0x1b0),1);
  assert.equal(get(visible+0x1b0),1);
  assert.equal(get(node+4),2);
});

test('light list retains its cursor for unmatched frames and unsafe references',()=>{
  for (const [p,v] of [[sp+60,0],[sp+64,1],[sp+76,0],[node+4,1],
      [0x9eb078,0],[0x9fef58,0],[list,list],[parent+0x100,0]]) {
    const {cpu,put,light}=lighting(0x864af7);
    cpu[5]=list;
    put(sp+60,0x98e848);put(sp+72,obj);put(sp+76,node);
    put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);put(0x9fef58,0x400184);
    put(node+4,2);put(list+8,parent);put(parent+0x100,node);
    put(p,v);
    assert.ok(light(cpu));
    assert.equal(cpu[0],0);
    assert.equal(cpu[5],list);
  }
});

test('material lookup needs both base classes and a live property before skipping temporary references',()=>{
  const {cpu,get,put,material}=fixture();
  const property=0x16000;
  cpu[6]=node;put(node,0xa59730);put(obj,0xa3e100);
  put(sp,0x850796);put(sp+8,0x86a89e);put(sp+56,0x98edf8);put(sp+64,0x86abab);
  for (const offset of [4,12,68]) put(sp+offset,obj);
  put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);
  put(obj+0x210,node);put(obj+0x200,property);put(property+24,0x12345678);
  put(0xb51740,0xae7224);
  material(cpu);
  assert.equal(cpu[4],sp);
  put(0xae7228,0xae6f24);
  material(cpu);
  assert.equal(cpu[4],sp);
  put(property+4,3);put(0xae7228,0xae7224);
  material(cpu);
  assert.deepEqual([cpu[4],get(sp+68),get(property+4)],[sp,obj,3]);
  put(0xae7228,0xae6f24);
  material(cpu);
  assert.deepEqual([cpu[4],cpu[8],cpu[3],cpu[6],cpu[7]],[sp+16,0x86a92d,0x12345678,obj,property]);
  assert.deepEqual([get(sp+32),get(sp+68),get(property+4)],[property,property,3]);
});

test('actor scans stop before callbacks, overdue updates, invalid links and list mutation',()=>{
  const {actors,skipped,mem,cpu,put,get,f}=fixture();
  const first=0x20000,second=0x21000,third=0x22000,clock=0x23000;
  const a=0xa2c51c,b=0xa2d9ac,marker=0x4001a4;
  for (const table of [a,b]) {
    put(table+0x170,0x7ff0e0);put(table+0x190,0x775f20);put(table+0x1f0,marker);
  }
  put(sp,0x65e3b3);put(0xad5070,clock);
  f[clock/4+9]=3;f[0x9f0cd8/4]=-1;f[0x9eb4e0/4]=1;
  put(0xa2e994,0x632e30);put(0xa2e9b4,0x61bb10);
  for (const p of [first,second,third]) {
    put(p,p===second?b:a);put(p+8,0x1409);put(p+28,p+128);put(p+88,p+256);
    put(p+256,0xa2e98c);f[(p+276)/4]=2.5;
  }
  mem.set([second,list+8,third,0],list/4);
  const start=[a,first,2,3,sp,5,first,list,0x5d6850];
  for (const [at,bad] of [[sp,0x65e655],[sp+20,0x1000000],[sp+36,1],[list+4,0],[list,1],
      [second+8,32],[second+8,2048],[second+8,0x200000],[second+168,512],[second+256,0],
      [second+276,0x40000000],[second+276,0x40800000],[second+276,0x7fc00000],
      [b+0x170,0],[b+0x190,0],[b+0x1f0,0],[0xa2e994,0],[0xa2e9b4,0]]) {
    const old=get(at);
    put(at,bad);cpu.set(start);actors(cpu,marker);put(at,old);
    assert.deepEqual([...cpu],at===list+4?[b,second,2,3,sp,5,second,0,0x5d6850]:start);
  }
  assert.equal(skipped(),1);
  put(third+8,32);
  cpu.set(start);actors(cpu,marker);
  assert.deepEqual([...cpu],[b,second,2,3,sp,5,second,list+8,0x5d6850]);
  put(third+8,0x4000);
  cpu.set(start);actors(cpu,marker);
  assert.deepEqual([...cpu],[a,third,8,3,sp,5,third,0,0x5d6850]);
  assert.equal(skipped(),4);
});
