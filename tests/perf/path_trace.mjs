// Drive the instrumented poll loop through both cached and JS lock commits.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import test from 'node:test';

const host=process.env.REOBLIVION_SCALAR_BATCH;
test('path census includes cache misses but excludes waits and other return sites',
  {skip:!host && 'prepare the path tracing helper'},async()=>{
  const module=await WebAssembly.compile(await readFile(resolve(host,'lock.wasm')));
  const guest=65536,bytes=0xb00000,stack=0x10100;
  const memory=new WebAssembly.Memory({initial:(guest+bytes)/65536});
  const regs=new Uint32Array(memory.buffer,256,9);
  const enter=0xc00010,leave=0xc00020,target=0x669f9d,lock=0xae4f80;
  const unexpected=()=>assert.fail('unexpected helper callback');
  let allow=false;
  const env={memory,run:()=>2,constant:unexpected,mathOp:unexpected,stateOp:unexpected,
    scan_pairs:unexpected,advance(){
      if(!allow) return 0;
      regs[8]=new Uint32Array(memory.buffer,guest+regs[4],1)[0];
      regs[4]+=8;
      return 1;
    },charge(n){assert.equal(n,1);}};
  const w=new WebAssembly.Instance(module,{env}).exports;
  w.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,0,enter,leave,0,0,0);
  new Uint32Array(memory.buffer,36,1)[0]=2;
  function step(thread,op,pc,result,totals) {
    new Uint32Array(memory.buffer,guest+stack,2).set([pc,lock]);
    regs[4]=stack;
    regs[8]=op;
    assert.equal(w.burst(65536,1,thread,0x10000),65536+(result?4099:2));
    assert.deepEqual([w.paths(0),w.paths(1)],totals);
  }
  w.lockMode(1);
  step(1,enter,target,false,[0,0]);
  allow=true;
  step(1,enter,target,true,[1,0]);
  step(2,enter,target,true,[1,1]);
  allow=false;
  w.lockSet(0,lock,0,0,0);
  step(1,enter,target+1,true,[1,1]);
  step(2,enter,target,false,[1,1]);
  step(1,leave,target,true,[1,1]);
  step(2,enter,target,true,[1,2]);
  step(2,leave,target,true,[1,2]);
  step(1,enter,target,true,[2,2]);
});
