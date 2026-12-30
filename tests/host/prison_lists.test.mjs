import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonLists} from '../../web/host/prison_lists.mjs';

const sp=0x10000,list=0x11000,node=0x12000,head=node+12,free=0xad7ef0;
function fixture() {
  const mem=new Uint32Array(0xc00000/4),cpu=new Uint32Array(9);
  const get=p=>mem[p/4],put=(p,v)=>mem[p/4]=v;
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  cpu[1]=list;cpu[4]=sp;
  put(list,0xa58594);put(list+12,1);
  put(0xad7f04,0xffffffff);
  put(0x9eb06c,0xc00160);put(0x9eb074,0xc00180);put(0x9eb0d0,0xc002f0);
  put(free,head);
  put(sp,0x8881ef);put(sp+4,node);
  mem.set([1,2,3],node/4);
  return {cpu,mem,get,put,...prisonLists({mem,get,valid})};
}

test('unlinked pass nodes are cleared and returned in LIFO order, leaving the count to the caller',()=>{
  const {cpu,mem,get,put,resume,stats}=fixture();
  resume(cpu,true);
  assert.deepEqual([cpu[8],cpu[4],get(list+12),get(free)],[0x8881ef,sp+8,1,node]);
  assert.deepEqual([...mem.slice(node/4,node/4+3)],[head,0,0]);
  cpu[1]=list;cpu[4]=sp;
  put(sp,0x856308);
  resume(cpu,false);
  assert.deepEqual([cpu[8],cpu[4],cpu[0],get(free)],[0x856308,sp+4,node,head]);
  assert.deepEqual([...mem.slice(node/4,node/4+3)],[0,0,0]);
  assert.deepEqual(stats(),{taken:1,dropped:1,cleaned:0,lightDrops:0,allocated:0});
});

test('locked, recursive, unknown or growing pools leave the original call intact',()=>{
  const {cpu,get,put,resume}=fixture();
  for (const [addr,value] of [[0xad7f04,0],[0xad7f08,1],[0xad7f78,1],[list,1],
      [sp,0x1234],[list+4,node],[0x9eb074,0],[sp+4,head]]) {
    const old=get(addr);put(addr,value);
    resume(cpu,true);
    assert.deepEqual([cpu[4],cpu[8],get(node),get(free)],[sp,0,1,head]);
    put(addr,old);
  }
  put(sp,0x856308);put(free,0);
  resume(cpu,false);
  assert.deepEqual([cpu[4],cpu[8],get(free)],[sp,0,0]);
});

const item=0x20000,extra=item+32,pool=0x30000,pages=0x31000;
function cleanupFixture(ret) {
  const f=fixture(),{cpu,put}=f;
  cpu[5]=list-(ret===0x8881ef?0x18c:0x19c);
  cpu[6]=list;cpu[7]=item;
  put(sp,ret);put(node+8,item);
  put(item+8,0x12345678);put(item+12,extra);
  put(0xad4984,0xffffffff);put(0xaae940+12,4096);
  put(0xad4c18,pool);put(pool+64,item);put(pool+68,item+64);
  put(pool+0x108,pages);put(pool+0x110,4096);put(pool+0x114,6);
  put(pages,0x12340002);
  return f;
}

test('material cleanup returns the light array before its item and counts both on the same page',()=>{
  for (const [ret,next] of [[0x8881ef,0x88821d],[0x888252,0x888280]]) {
    const {cpu,get,resume,stats}=cleanupFixture(ret);
    resume(cpu,true);
    assert.deepEqual([cpu[8],cpu[4],get(list+12),get(free),stats().cleaned],[next,sp+8,0,node,1]);
    assert.deepEqual([get(pool+68),get(pool+0x114),get(pages)],[item,8,0x12340000]);
    assert.deepEqual([get(item),get(item+4),get(item+8),get(item+12)],[0,extra,0x12340078,0]);
    assert.deepEqual([get(extra),get(extra+4),get(item+64)],[item,item+64,extra]);
  }
});

test('a failed heap guard leaves both allocations and the list count for the original caller',()=>{
  for (const [addr,v] of [[pages,1],[0xad4984,0],[0xaae940+0x170,1],[pool+0x110,16],
      [item+12,item],[item+12,0xfffffff0],[pool+68,extra],[item+64,item]]) {
    const {cpu,get,put,resume,stats}=cleanupFixture(0x8881ef);
    put(addr,v);
    const state=()=>[get(list+12),get(item+8),get(item+12),get(pool+68),get(pool+0x114),get(pages)];
    const before=state();
    resume(cpu,true);
    assert.deepEqual([cpu[8],get(free),stats().cleaned],[0x8881ef,node,0]);
    assert.deepEqual(state(),before);
  }
});

function allocationFixture() {
  const f=fixture(),{cpu,mem,put}=f;
  cpu.set([9,0xad4980,0,16,sp,0,0xaae940,0,0xc00160]);
  mem.set([0x401a67,0xad4980,0,0,0,0x401eb1,16,1,0x901675,16],sp/4);
  put(0xad4984,0xffffffff);put(0xad4a20,pool);
  put(pool+64,item);put(pool+68,item);put(pool+0x108,pages);
  put(pool+0x110,4096);put(pool+0x114,2);put(pages,0x12340005);
  put(item+4,extra);put(extra,item);
  return f;
}

test('a renderer allocation unlinks one idle block and preserves the adjacent page count',()=>{
  const {cpu,allocate,get,stats}=allocationFixture();
  assert.ok(allocate(cpu));
  assert.deepEqual([...cpu],[0,0xad4980,pages,16,sp+8,0,0xaae940,item,0x401a9e]);
  assert.deepEqual([get(pool+68),get(extra),get(pool+0x114),get(pages),stats().allocated],
    [extra,0,1,0x12340006,1]);
});

test('other callers, busy locks and unavailable heap blocks still enter the real critical section',()=>{
  for (const [addr,value] of [[sp,0],[sp+32,0x637377],[sp+36,24],[0xad4984,0],[0xad498c,1],
      [0x9eb074,0],[pool+68,0],[pool+0x114,0],[extra,0],[item+4,item],[pages,0xffff]]) {
    const {cpu,get,put,allocate}=allocationFixture();
    put(addr,value);
    const state=()=>[...cpu,get(pool+68),get(extra),get(pool+0x114),get(pages)];
    const before=state();
    assert.equal(allocate(cpu),false);
    assert.deepEqual(state(),before);
  }
});

const owner=0x16000,obj=0x17000,link=0x18000,shader=list-0x200,objects=owner+0xe4;
function removalFixture(ret) {
  const f=fixture(),{cpu,mem,put}=f;
  cpu[5]=owner;cpu[6]=list;cpu[7]=owner;put(sp+32,0x1a000);
  put(list,0xa5a69c);put(node+8,owner);put(shader+0x188,1);
  put(0xa58da0,0x86a430);put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);
  put(obj+4,2);mem.set([0xa58d98,link,link+24,3],objects/4);
  mem.set([link+12,0,1,link+24,link,obj,0,link+12,2],link/4);
  put(sp,0x6d2912);put(sp+16,0x5b2ce7);put(sp+20,sp+44);put(sp+36,obj);put(sp+40,0x880753);
  put(sp+48,shader);put(sp+52,0x86b9ff);put(sp+56,owner);put(sp+80,0x98edf8);
  put(sp+84,0xffffffff);put(sp+88,ret);put(sp+92,obj);
  return f;
}

test('detaching a light also unlinks its middle mesh node and releases one reference',()=>{
  for (const ret of [0x86413d,0x864115,0x86bab3]) {
    const {cpu,get,resume,stats}=removalFixture(ret);
    resume(cpu,true);
    assert.equal(cpu[5],0x1a000);
    assert.deepEqual([cpu[8],cpu[4],get(sp+72),get(obj+4),stats().lightDrops],[0x86ba76,sp+60,obj,1,1]);
    assert.deepEqual([get(list+12),get(shader+0x188),get(objects+12),get(link),get(link+28)],
      [0,0,2,link+24,link]);
    assert.deepEqual([get(free),get(link+12),get(node)],[link+12,node,head]);
  }
});

test('a possible destructor or broken mesh chain leaves the second removal to the game',()=>{
  for (const [p,v] of [[sp+88,1],[obj+4,1],[link+28,0],[objects,1],[0x9eb078,0]]) {
    const {cpu,put,get,resume}=removalFixture(0x86413d);
    put(p,v);
    resume(cpu,true);
    assert.deepEqual([cpu[8],cpu[4],get(free),get(objects+12),get(list+12),get(link)],
      [0x6d2912,sp+8,node,3,1,link+12]);
  }
});
