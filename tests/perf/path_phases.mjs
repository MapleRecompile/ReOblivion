import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';

const module=await WebAssembly.compile(await readFile(process.argv[2]));
const guest=65536,bytes=0xb00000,stack=0x10100;
const memory=new WebAssembly.Memory({initial:(guest+bytes)/65536});
const regs=new Uint32Array(memory.buffer,256,9);
const enter=0xc00010,leave=0xc00020,search=0xae4f80,submit=0xae5180;
const marks=[],unexpected=()=>assert.fail('unexpected helper callback');
let allow=false;
const env={memory,run:()=>2,constant:unexpected,mathOp:unexpected,stateOp:unexpected,
  scan_pairs:unexpected,advance(){
    if(!allow) return 0;
    regs[8]=new Uint32Array(memory.buffer,guest+regs[4],1)[0];
    regs[4]+=8;
    return 1;
  },charge(n){assert.equal(n,1);},pathMark(...args){marks.push(args);}};
const w=new WebAssembly.Instance(module,{env}).exports;
w.setup(guest,bytes,regs.byteOffset,32,36,0x400000,0x750000,0,0,0,enter,leave,0,0,0);
new Uint32Array(memory.buffer,36,1)[0]=2;
function step(op,pc,lock,parent,result=true) {
  new Uint32Array(memory.buffer,guest+stack,3).set([pc,lock,parent]);
  regs[4]=stack;
  regs[8]=op;
  assert.equal(w.burst(65536,1,2,0x10000),65536+(result?4099:2));
}
w.lockMode(1);
step(enter,0x497b2a,submit,0x66d46a,false);
allow=true;
step(enter,0x497b2a,submit,0x66d46b);
step(enter,0x497b2a,submit,0x66d46a);
step(leave,0x401027,submit,0x66d67c);
allow=false;
w.lockSet(0,search,0,0,0);
w.lockSet(1,0xad5b00,0,0,0);
step(enter,0x669f9d,search,0);
step(enter,0x41cd8e,0xad5b00,0);
step(leave,0x401027,0xad5b00,0x66a142);
step(leave,0x401027,search,0x66a142);
assert.deepEqual(marks,[[1,2,0n,0n],[2,2,0n,0n],[3,2,1n,0n],[4,2,4n,1n]]);
assert.equal(w.pathLookups(),1n);
