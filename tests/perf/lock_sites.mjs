import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import test from 'node:test';

const host=process.env.REOBLIVION_SCALAR_BATCH;

test('lock sites count only successful cached enters by address and original return PC',
  {skip:!host && 'set REOBLIVION_SCALAR_BATCH to the private lock site helper directory'},async()=>{
  const module=await WebAssembly.compile(await readFile(resolve(host,'lock.wasm')));
  const guest=65536,bytes=0xae0000;
  const memory=new WebAssembly.Memory({initial:(guest+bytes)/65536});
  const regs=new Uint32Array(memory.buffer,256,9);
  const enter=0xc00010,leave=0xc00020,addr=0xad5b00,other=addr+24,target=0x41cd8e;
  const unexpected=()=>assert.fail('unexpected helper callback');
  let misses=0;
  const env={memory,run:()=>2,constant:unexpected,mathOp:unexpected,stateOp:unexpected,
    scan_pairs:unexpected,advance(){misses++;return 0;},charge(n){assert.equal(n,1);}};
  const w=new WebAssembly.Instance(module,{env}).exports;
  w.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,0,enter,leave,0,0,0);
  new Uint32Array(memory.buffer,36,1)[0]=2;
  const sites=instance=>[instance.lockSite(0),instance.lockSite(1),instance.lockSite(2)];
  const zero=[0n,0n,0n];
  assert.deepEqual(sites(w),zero);
  let enters=0n,leaves=0n;
  function turn(pc,p,ret,expected,{hit=true,thread=1,stack=0x10100}={}) {
    new Uint32Array(memory.buffer,guest+stack,2).set([ret,p]);
    regs[4]=stack;
    regs[8]=pc;
    const before=misses;
    assert.equal(w.burst(65536,1,thread,0x10000),65536+(hit?4099:2));
    assert.equal(misses-before,hit?0:1);
    assert.equal(w.count(),+hit);
    assert.equal(regs[4],hit?stack+8:stack);
    assert.equal(regs[8],hit?ret:pc);
    if (hit) {
      if (pc===enter) enters++;
      else leaves++;
    }
    assert.equal(w.lockCount(0),enters);
    assert.equal(w.lockCount(1),leaves);
    assert.deepEqual(sites(w),expected);
  }
  w.lockMode(1);
  turn(enter,addr,target,zero,{hit:false}); // Cold.
  w.lockSet(0,addr,0,0,0);
  w.lockSet(3,other,0,0,0);
  turn(enter,other,target+1,zero);
  turn(enter,other,target,[0n,0n,1n]);
  turn(enter,addr,target+1,[0n,1n,1n]);
  turn(enter,addr,target,[0n,1n,1n],{hit:false,thread:2}); // Contended.
  // Sync overwrites both words. Classification must use the original frame.
  const once=[1n,2n,2n];
  turn(enter,addr,target,once,{stack:addr+4});
  turn(leave,addr,target,once);
  w.lockMode(0);
  turn(enter,addr,target,once,{hit:false});
  w.lockMode(1);
  turn(enter,addr,target,[2n,3n,3n]);
  assert.deepEqual(sites(new WebAssembly.Instance(module,{env}).exports),zero);
});
