import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import test from 'node:test';

const host=process.env.REOBLIVION_PARENT_PROBE;
test('parent observations use the pre-mirror frame and never change the lock ABI',
  {skip:!host && 'set REOBLIVION_PARENT_PROBE to the private probe directory'},async()=>{
  const guest=65536,bytes=0xae0000;
  const memory=new WebAssembly.Memory({initial:(guest+bytes)/65536});
  const regs=new Uint32Array(memory.buffer,256,9),mem=new DataView(memory.buffer,guest);
  const put=(p,v)=>mem.setUint32(p,v,true);
  const addr=0xad5b00,ret=0x41cd8e,enter=0xc00010,leave=0xc00020;
  const unexpected=()=>assert.fail('unexpected helper callback');
  const env={memory,run:()=>2,constant:unexpected,mathOp:unexpected,stateOp:unexpected,
    scan_pairs:unexpected,advance:unexpected,charge(n){assert.equal(n,1);}};
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(host,'lock.wasm')),{env});
  w.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,0,enter,leave,0,0,0);
  new Uint32Array(memory.buffer,36,1)[0]=2;
  w.lockMode(1);
  w.lockSet(0,addr,0,0,37);
  let depth=0;
  function turn(child,key,parent,sp=0x10200,target=ret) {
    put(sp,target);put(sp+4,addr);
    if(sp<=bytes-36) {put(sp+24,child);put(sp+28,key);put(sp+32,parent);}
    regs.set([123,22,33,44,sp,55,66,key,enter]);
    assert.equal(w.burst(65536,1,1,0x10000),65536+4099);
    assert.deepEqual([...regs],[1,22,33,44,sp+8,55,66,key,target]);
    assert.equal(w.lockGet(0,1),++depth);
    assert.deepEqual([...new Uint32Array(memory.buffer,guest+addr,6)],[0,depth-1,depth,1,0,37]);
  }
  const packed=(tag,pc,n)=>(BigInt(n)<<32n)|BigInt((tag<<24)+pc);
  turn(0x41d1b7,0x32,0x423c53,addr-32);
  turn(0x41d1b7,0x32,0x423c53,bytes-36);
  turn(0x41d2b7,0x27,0x423c53);
  turn(0x41d197,0x31,0xffffffff);
  turn(0x41d197,0x32,0x423c53);
  turn(0x41d197,0x31,0x423c53,bytes-35);
  turn(0x41d197,0x31,0x423c53,0x10200,ret+1);
  assert.deepEqual([0,1,2,3].map(i=>w.lookupCaller(i)),
    [packed(1,0x423c53,2),packed(2,0x423c53,1),packed(3,0,1),0n]);
  assert.equal(w.lookupCount(1),1n);
  assert.equal(w.lookupCount(2),1n);
  assert.equal(w.lockSite(0),6n);
  w.lookupReset();
  for(let i=0;i<97;i++) turn(0x41d197,0x31,0x400000+i);
  assert.equal(w.lookupCaller(95),packed(3,0x40005f,1));
  assert.equal(w.lookupCount(9),1n);
  w.lookupReset();
  for(let i=0;i<96;i++) assert.equal(w.lookupCaller(i),0n);
  assert.equal(w.lookupCount(9),0n);
  assert.equal(w.lockGet(0,1),depth);
});
