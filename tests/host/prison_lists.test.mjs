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
  assert.deepEqual(stats(),{taken:1,dropped:1,cleaned:0});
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
