import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';

const module=await WebAssembly.compile(await readFile(process.argv[2]));
const guest=65536,bytes=0xb00000,stack=0x10100;
const memory=new WebAssembly.Memory({initial:(guest+bytes)/65536});
const regs=new Uint32Array(memory.buffer,256,9);
const enter=0xc00010,leave=0xc00020,submit=0xae5180,inventory=0xad5b00;
const marks=[],unexpected=()=>assert.fail('unexpected callback');
const env={memory,run:()=>2,constant:unexpected,mathOp:unexpected,stateOp:unexpected,
  scan_pairs:unexpected,advance(){
    regs[8]=new Uint32Array(memory.buffer,guest+regs[4],1)[0];
    regs[4]+=8;
    return 1;
  },charge(n){assert.equal(n,1);},pathMark(...args){marks.push(args);}};
const w=new WebAssembly.Instance(module,{env}).exports;
w.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,0,enter,leave,0,0,0);
new Uint32Array(memory.buffer,36,1)[0]=2;
function step(op,pc,lock=inventory,parent=0) {
  new Uint32Array(memory.buffer,guest+stack,3).set([pc,lock,parent]);
  regs[4]=stack;
  regs[8]=op;
  assert.equal(w.burst(65536,1,1,0x10000),65536+4099);
}
w.lockMode(1);
step(enter,0x41cb73); // JS fallback does not add a cached hit
w.lockSet(0,inventory,0,0,0);
w.lockSet(1,submit,0,0,0);
step(enter,0x497b2a,submit,0x66d46a);
step(enter,0x41e5d2);
step(leave,0x41e5d2);
step(enter,0x41cb73);
step(enter,0x41cb73);
step(enter,0x41e513);
step(enter,0x41cd8e);
step(enter,0x41cb73,submit); // wrong lock
step(leave,0x401027,submit,0x66d67c);
assert.deepEqual(marks,[[1,1,1n,0n,0n,0n,0n],[2,1,9n,1n,1n,2n,1n]]);
assert.deepEqual([0,1,2].map(i=>w.inventory(i)),[1n,2n,1n]);
