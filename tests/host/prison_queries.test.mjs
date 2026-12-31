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
  const {actors,skipped,stamped,mem,cpu,put,get,f}=fixture();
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

  for (const [address,value] of [[0xad5064,433],[0xad5068,7],[0xad506c,27]]) {
    put(address,address+256);
    f[(address+292)/4]=value;
  }
  put(first+168,512);put(second+168,512);
  cpu.set(start);
  actors(cpu,marker);
  assert.deepEqual([...cpu],start);
  put(0xa2e9ac,0x6301a0);
  f[(0xad506c+292)/4]=27.5;
  actors(cpu,marker);
  assert.deepEqual([...cpu],start);
  assert.equal(stamped(),0);
  f[(0xad506c+292)/4]=27;
  actors(cpu,marker);
  assert.equal(stamped(),1);
  assert.equal(f[(first+276)/4],3);
  assert.equal(get(first+280),(433<<13)|(7<<9)|27);
  assert.equal(cpu[6],second);
  assert.equal(get(second+280),0);
  assert.equal(f[(second+276)/4],2.5);
});

test('a visible child enters the real callback with its reduced mask and saved parent frame',()=>{
  const {cpu,put,get,f,cull,mem}=fixture();
  const stack=sp+128;
  cpu.set([0,owner,0xa3b66c,owner,stack,123,1,parent,0x400188]);
  put(stack,0x701383);put(stack+4,obj);
  put(owner,0xa3b66c);put(owner+0x8c,3);
  put(parent+0x204,list);put(parent+0x208,2<<16);put(list+4,obj);
  f.set([1,0,0,0,0,1,0,0],owner/4+11);
  f.set([1,0,0,1],obj/4+66);
  assert.ok(cull(cpu));
  assert.deepEqual([...cpu.slice(3)],[obj,stack-16,3,owner,owner+0x90,0x708964]);
  assert.deepEqual([...mem.slice(stack/4-4,stack/4+2)],[parent,owner,1,123,0x701383,obj]);
  assert.equal(get(owner+0x8c),2);
});

function materialLists() {
  const ctx=fixture(),{mem,cpu,put,f}=ctx;
  const property=0x16000,shader=0x18000,lights=shader+0x200,objects=owner+0xe4;
  const pool=0xad7ef0,first=0x19000,other=0x1a000,lamp=0x1b000;
  cpu[5]=owner;cpu[6]=node;
  put(node,0xa59730);put(obj,0xa3e100);put(obj+4,2);
  put(sp,0x850796);put(sp+8,0x86a89e);put(sp+56,0x98edf8);put(sp+64,0x864b35);
  for (const offset of [4,12,68]) put(sp+offset,obj);
  put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);
  put(0x9eb06c,0xc00160);put(0x9eb074,0xc00180);put(0x9eb0d0,0xc002f0);
  put(obj+0x210,node);put(obj+0x200,property);put(property+4,2);put(property+24,shader);
  put(0xb51740,0xae7224);put(0xae7228,0xae6f24);
  put(shader,0xa5a3c0);put(0xa5a414,0x7a3c10);put(shader+0x188,1);
  put(lights,0xa5a69c);put(objects,0xa58d98);
  put(0xa5a6a0,0x40016c);put(0xa58d9c,0x40016c);put(0xad7f04,0xffffffff);
  put(pool,first);put(first,first+12);put(first+12,first+24);
  mem.set([list,list,1],lights/4+1);put(list+8,other);
  put(owner+0x100,lamp);put(other+0x100,lamp+1024);
  for (const p of [lamp,lamp+1024]) {
    put(p+4,1);f[p/4+167]=8;f[p/4+92]=3;
  }
  return {...ctx,shader,lights,objects,pool,first,lamp};
}

test('point lights insert before a farther light, after a tie, and keep one mesh reference',()=>{
  for (const x of [2,3,4]) {
    const {material,inserted,cpu,get,f,shader,lights,objects,pool,first,lamp}=materialLists();
    f[lamp/4+92]=x;
    material(cpu);
    assert.equal(inserted(),1);
    assert.deepEqual([cpu[8],get(obj+4),get(shader+0x188),get(pool)],[0x86a9f1,3,0,first+24]);
    const [a,b]=x<3?[first,list]:[list,first];
    assert.deepEqual([get(lights+4),get(lights+8),get(lights+12),get(a),get(b+4)],[a,b,2,b,a]);
    assert.deepEqual([get(objects+4),get(objects+8),get(objects+12),get(first+20)],[first+12,first+12,1,obj]);
  }
});

test('busy, incomplete and duplicate light lists fall back before taking either node',()=>{
  for (const [p,v] of [[0xad7f08,1],[0x19000,0],[list+8,owner],[list+4,list],
      [0x1b000+668,0],[0xa5a414,0],[0x9eb074,0],[0xa58d9c,0],[owner+0x144,1]]) {
    const {material,cpu,put,get,lights,objects,pool,first}=materialLists();
    put(p,v);material(cpu);
    assert.deepEqual([get(pool),get(obj+4),get(lights+12),get(objects+12)],[first,2,1,0]);
    assert.equal(cpu[8],0x86a92d);
  }
});

test('existing mesh links resume at the move callback with the original cursor',()=>{
  const {material,cpu,get,put,pool,first}=materialLists();
  const cursor=0x1c000;
  put(owner+0x144,cursor);put(cursor,cursor+12);put(cursor+20,obj);
  material(cpu);
  assert.deepEqual([cpu[8],cpu[7],cpu[2],cpu[1],cpu[0]],[0x86aa06,cursor,cursor+12,cursor+20,0]);
  assert.deepEqual([get(pool),get(obj+4)],[first,2]);
});

test('visible geometry moves before the light cursor unless a callback or inconsistent link intervenes',()=>{
  const cursor=0x1c000,tail=cursor+24;
  for (const bad of [0,owner+0xf4,tail+4,0xa3e108,0xa59734,0xa5a414]) {
    const {light,cpu,mem,objects,put,get,f,moved}=materialLists();
    cpu.set([1,node,0,owner,sp,owner,node,obj,0x400184]);
    put(sp,0x868170);put(sp+4,parent);put(sp+8,0);put(sp+28,0x86aabd);
    put(sp+32,obj);put(sp+36,node);put(sp+52,0x86ab76);put(sp+56,obj);
    put(node,0x9fef54);put(owner+0x100,node);put(owner+0xf4,1);put(owner+0x144,cursor);
    put(obj+0x210,0x1d000);put(0x1d000,0xa59730);put(0xa59734,0x400198);
    put(0xa3e108,0x818730);put(0xa3e110,0x4cd130);
    f[node/4+167]=4;f[obj/4+69]=1;
    mem.set([cursor,tail,3],objects/4+1);
    mem.set([cursor+12,0,1,tail,cursor,2,0,cursor+12,obj],cursor/4);
    if (bad) put(bad,0);
    assert.ok(light(cpu));
    assert.equal(moved(),bad?0:1);
    assert.equal(cpu[8],bad?0x86aabd:0x86abac);
    assert.deepEqual([get(objects+4),get(objects+8),get(objects+12),get(cursor+4),get(cursor+12)],
      bad?[cursor,tail,3,0,tail]:[tail,cursor+12,3,tail,0]);
  }
});

function getter(site,offset) {
  const ctx=fixture(),{cpu,mem,put}=ctx,frame=sp+24,out=frame+offset;
  const property=[0x85cbb1,0x87c4f9,0x86a8b1,0x85d3e3,0x900b97].includes(site);
  cpu.set([node+4,owner,0,0x12345678,sp,owner,out,owner,0xc00190]);
  mem.set([property?0x405084:0x405694,node+4,owner,0,site,out],sp/4);
  put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);
  put(owner+(property?512:256),node);put(out,node);put(node+4,3);
  return {...ctx,frame};
}

test('only verified temporary references return directly to the renderer',()=>{
  for (const [site,offset,end] of [[0x85cbb1,40,0x85cbd7],[0x87c4f9,24,0x87c523],[0x87f93f,16,0x87f965]]) {
    const {temporary,cpu,get,put,frame}=getter(site,offset);
    const before=cpu.slice();
    for (const [p,v] of [[sp+20,0],[sp+16,0],[sp+4,node],[node+4,0],[0x9eb07c,0],[frame+offset,obj]]) {
      const old=get(p);put(p,v);
      assert.equal(temporary(cpu),false);
      assert.deepEqual(cpu,before);
      put(p,old);
    }
    assert.ok(temporary(cpu));
    assert.deepEqual([cpu[8],cpu[4],cpu[0],get(node+4)],[end,frame,3,3]);
    if (site===0x87c4f9) assert.equal(get(frame+16),node);
  }
});

test('light iterators distinguish a hidden node from a filtered light and retain the loop for misses',()=>{
  for (const [site,loop,end,filter] of [[0x87f388,0x87f3da,0x87f444,false],[0x87f4b8,0x87f513,0x87f586,true],
      [0x87f5ef,0x87f641,0x87f6ab,false],[0x87f70f,0x87f76a,0x87f7dd,true]]) {
    for (const flag of [0,1,2]) {
      const {temporary,cpu,get,put,frame}=getter(site,20);
      put(node+0x100,flag&1);put(owner+0xf4,flag>>1);
      const hidden=flag===1 || (flag===2 && filter);
      assert.ok(temporary(cpu));
      assert.deepEqual([cpu[8],cpu[3]&255,get(frame+16),get(node+4)],[hidden?loop:end,+hidden,hidden?0:2,3]);
    }
  }
});

test('the light getter tests the current position and leaves unknown light methods untouched',()=>{
  for (const x of [1,4]) {
    const {temporary,cpu,get,put,f,frame}=getter(0x864ae0,36);
    put(frame+20,0x98e848);put(frame+24,0xffffffff);put(frame+32,obj);
    put(node,0x9fef54);f[node/4+167]=3;f[obj/4+69]=1;f[obj/4+66]=x;
    assert.equal(temporary(cpu),false);
    put(0x9fef58,0x400184);
    assert.ok(temporary(cpu));
    assert.deepEqual([cpu[8],cpu[3]&255,cpu[6],cpu[7],get(node+4)],[0x864b25,x===1?1:0,owner,node,3]);
  }
});

test('renderer queries preserve shader pointers, color comparison and balanced references',()=>{
  for (const [site,offset,end] of [[0x86a8b1,16,0x86a92d],[0x85d3e3,48,0x85d3ee],
      [0x900b97,124,0x900c3b],[0x8ff436,16,0x8ff49f]]) {
    const {temporary,cpu,get,put,frame,f}=getter(site,offset);
    if (site===0x86a8b1) {
      cpu[3]=0;put(frame+40,0x98edf8);put(frame+52,owner);put(node+24,obj);
    } else if (site===0x85d3e3) {
      cpu[5]=obj;put(obj,owner);
    } else if (site===0x900b97) put(node+8,parent);
    else {
      put(frame+24,0x994037);
      f[node/4+164]=f[0xb483f0/4]=1;
    }
    put(node+4,0);
    assert.equal(temporary(cpu),false);
    put(node+4,3);
    assert.ok(temporary(cpu));
    assert.deepEqual([get(node+4),cpu[0],cpu[4],cpu[8]],[3,3,frame,end]);
    if (site===0x86a8b1) assert.deepEqual([cpu[3],get(frame+52)],[obj,node]);
    if (site===0x85d3e3) assert.equal(cpu[1],frame+48);
    if (site===0x900b97) assert.deepEqual([cpu[7],get(frame+128),get(frame+144)],[parent,node,0xffffffff]);
    if (site===0x8ff436) assert.equal(cpu[3],0x12345601);
  }
});

test('attenuation keeps tangent lights and rejects nonfinite coordinates before changing locals',()=>{
  const {temporary,cpu,get,put,frame,f,temporaries}=getter(0x8675e7,172);
  cpu[3]=0;cpu[5]=0xc001a0;
  put(node,0x9fef54);put(frame+248,0xffffffff);
  f[0x9eb4e0/4]=1;f[node/4+167]=3;f[frame/4+18]=1;
  for (const x of [NaN,Infinity,3,4]) {
    f[node/4+92]=x;
    assert.equal(temporary(cpu),false);
    assert.equal(get(frame+120),0);
  }
  f[node/4+92]=5;
  assert.ok(temporary(cpu));
  assert.deepEqual([cpu[4],cpu[8],get(node+4),temporaries()],[frame,0x867836,3,3]);
  assert.deepEqual([get(frame+120),get(frame+168),f[frame/4+6]],[node,node,25]);
});

test('plain reference scans stop at actor methods, child controllers and relevant extra data',()=>{
  const vt=0xa02bfc,marker=0x4001b4;
  for (const update of [true,false]) {
    const {cpu,put,get,references,scanned}=fixture();
    put(sp,update?0x4c5533:0x4c3832);
    put(vt+0x190,marker);put(vt+0x154,0x41fca0);
    put(vt+0x160,0x4d8220);put(vt+0x164,0x4ce760);put(vt+0x170,0x7ff0e0);
    for (const p of [obj,node,owner]) {
      put(p,vt);put(p+28,p+128);put(p+60,p+256);
    }
    put(list,node);put(list+4,list+8);put(list+8,owner);
    const initial=[update?vt:obj+256,obj,update?123:vt,0,sp,0,obj,list,0x6e2710];
    put(node+256+0x208,1<<16);put(node+256+0x204,parent);put(parent,out);
    for (const [addr,value] of [[node,0xa2c51c],[node+8,0x20],[node+132,0x23],
        [node+132,update?0x1a:0x17],[node+76,(update?32:4)<<16],
        ...(update?[[out+12,1],[node+4,0x32],[vt+0x164,0]]:[[node+60,0],[vt+0x170,0]])]) {
      const old=get(addr);
      put(addr,value);cpu.set(initial);references(cpu,marker);put(addr,old);
      assert.deepEqual([...cpu],initial);
    }
    assert.equal(scanned(),0);
    references(cpu,marker);
    assert.equal(scanned(),2);
    assert.deepEqual([...cpu],[update?vt:owner+256,owner,initial[2],0,sp,0,owner,0,0x6e2710]);
  }
});

test('market extra data lookup leaves contended locks and invalid names to the guest',()=>{
  const {cpu,mem,put,lookup}=fixture(),bytes=new Uint8Array(mem.buffer);
  const lock=owner+128;
  put(0x9eb06c,0xc00160);put(0x9eb074,0xc00180);put(0x9eb0d0,0xc002f0);
  cpu[6]=owner;cpu[7]=lock;
  put(sp,0x6f1a3f);put(sp+4,lock);put(sp+24,lock);put(sp+28,owner);put(sp+36,out);
  put(owner+16,list);put(owner+20,2);
  put(list,node);put(list+4,obj);
  put(node+8,vertices);put(obj+8,vertices+4);
  bytes.set([65,0,0,0,128,0],vertices);
  bytes[out]=128;
  const saved=cpu.slice();
  assert.equal(lookup(cpu),false);
  put(lock+4,0xffffffff);
  put(sp+36,bytes.length);
  assert.equal(lookup(cpu),false);
  assert.deepEqual(cpu,saved);
  put(sp+36,out);
  assert.equal(lookup(cpu),true);
  assert.equal(cpu[8],0x6f1afc);
  assert.equal(cpu[7],1);
  assert.equal(cpu[4],sp+8);
  cpu.set(saved);
  bytes[out]=99;
  assert.equal(lookup(cpu),true);
  assert.equal(cpu[8],0x6f1a6f);
  assert.equal(cpu[2]&255,99);
  cpu.set(saved);
  put(owner+20,0);
  assert.equal(lookup(cpu),true);
  assert.equal(cpu[8],0x6f1a6f);
  assert.equal(cpu[2],1);
});

test('reflection tests the current water plane and type flags before camera callbacks',()=>{
  const {cpu,put,get,f,cull,mem}=fixture();
  const stack=sp+128,table=0x9fb0b8,ref=0x18000,base=0x19000;
  const reset=()=>cpu.set([0,owner,table,owner,stack,123,1,parent,0x4001c8]);
  reset();
  put(stack,0x701383);put(stack+4,obj);
  put(owner,table);put(owner+0x8c,1);
  put(parent+0x204,list);put(parent+0x208,2<<16);put(list+4,obj);
  f.set([1,0,0,0],owner/4+11);
  f.set([0,0,1,0],owner/4+36);
  f.set([1,0,-1,1],obj/4+66);
  assert.ok(cull(cpu,true));
  assert.equal(cpu[8],0x701383);
  assert.equal(get(owner+0x8c),1);
  reset();
  f[obj/4+68]=0;
  put(obj+16,vertices);put(obj+20,2);put(vertices+4,node);
  put(node,out);put(node+12,ref);put(ref,ref+256);put(ref+28,base);
  put(ref+256+0x170,0x7ff0e0);put(base+4,18);put(0x494304,0x4942bb);
  const before=cpu.slice();
  assert.equal(cull(cpu,true),false);
  assert.deepEqual(cpu,before);
  put(out+4,0x4aa3b0);
  assert.ok(cull(cpu,true));
  assert.equal(cpu[8],0x701383);
  reset();
  put(0xad9828,1);
  assert.ok(cull(cpu,true));
  assert.equal(cpu[8],0x708964);
  assert.equal(get(owner+0x8c),0);
  assert.deepEqual([...mem.slice(cpu[4]/4,stack/4)],
    [1,obj,node,owner,0x4942fc,obj,parent,1,123,owner]);
});
