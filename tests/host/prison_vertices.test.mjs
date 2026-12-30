import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonVertices} from '../../web/host/prison_vertices.mjs';

const sp=0x10000,src=0x20000,dst=0x30000,map=0x40000,root=0x50000;
function setup() {
  const mem=new Uint32Array(0xc00000/4),cpu=new Uint32Array(9);
  const get=p=>mem[p/4],put=(p,v)=>mem[p/4]=v;
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  const {hook,resume}=prisonVertices({get,valid,mem});
  put(0xae70a0,root);put(root+4,root+32);
  const slots=[];
  for (let i=0;i<5;i++) {
    const row=root+256*(i+1),slot=row+32+4*(i===4?28:i+1);
    put(root+32+i*4,row);put(row+8,row+32);put(row+12,33<<16);
    put(slot,i===4?0x6d4060:0x6d3300);
    slots.push(slot);
  }
  put(sp,0x6d4533);put(sp+4,sp+24);
  function call(i,remap=0,stride=12) {
    const size=i===4?4:(i+1)*4;
    mem.set([i,i===4?28:i+1,0x10000003,remap,src,size,stride,size,24,dst],sp/4+6);
    cpu[4]=sp;cpu[8]=get(slots[i]);
    assert.equal(resume(cpu),true);
    return cpu[8];
  }
  return {mem,put,get,slots,cpu,hook,call};
}
test('vertex copies preserve raw float bits, remap order, source padding and destination gaps',()=>{
  const {mem,put,cpu,hook,call}=setup();
  hook(true);
  mem.set([1,2,3,4,5,6,7,8,9,10,11,0x80000000],src/4);
  mem.fill(42,dst/4,dst/4+18);
  assert.equal(call(2,0,16),0x6d4533);
  assert.equal(cpu[4],sp+4);
  assert.equal(cpu[0],36);
  assert.deepEqual([...mem.slice(dst/4,dst/4+15)],[1,2,3,42,42,42,5,6,7,42,42,42,9,10,11]);
  put(map,3);put(map+4,1);
  assert.equal(call(2,map),0x6d4533);
  assert.deepEqual([...mem.slice(dst/4,dst/4+15)],[10,11,0x80000000,42,42,42,1,2,3,42,42,42,4,5,6]);
  assert.equal(call(4,0,4),0x6d4533);
  assert.equal(cpu[0],12);
  assert.deepEqual([0,6,12].map(i=>mem[dst/4+i]),[1,2,3]);
});
test('invalid descriptors resume the guest and uninstall leaves unrelated slots alone',()=>{
  const {get,put,slots,cpu,hook,call}=setup();
  put(slots[0],7);
  hook(true);
  put(dst,42);
  assert.equal(call(2,0xfffffffc),0x6d3300);
  assert.equal(call(4,0,3),0x6d4060);
  put(sp,0x6d4534);
  assert.equal(call(2),0x6d3300);
  assert.equal(cpu[4],sp);
  assert.equal(get(dst),42);
  put(slots[1],8);
  hook(false);
  assert.deepEqual(slots.map(get),[7,8,0x6d3300,0x6d3300,0x6d4060]);
});
