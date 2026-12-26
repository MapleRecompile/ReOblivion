// Exercise translated condition result paths from their selector blocks.
// The caller's object lookup and host debugging UI are outside this test.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const object=0x9000000,out=object+256;
let checks=0;
function check(entry,exit,resultReg,expected,{offset,bias=0,fallback=42,init=42}={}) {
  for (const value of [...Array(256).keys(),...(offset?[]:[-1,0x80000000])]) {
    w.enter(entry);
    regs[0]=offset?object:value;
    if (offset) mem.setUint8(object+offset,value);
    regs[resultReg]=out;
    mem.setFloat64(out,init,true);
    const sp=regs[4];
    for (let step=0;step<12 && w.pc()!==exit;step++)
      assert.equal(w.run(1),0,'unexpected stop at '+w.pc().toString(16));
    const want=expected[value-bias]??fallback;
    assert.deepEqual([w.pc(),mem.getFloat64(out,true),regs[4]],[exit,want,sp],
      JSON.stringify({entry:entry.toString(16),value,want}));
    checks++;
  }
}
check(0x4eaeae,0x4eaee5,6,[1,2,2,3,4],{bias:6,init:0,fallback:0});
check(0x4eaf89,0x4eafbe,7,[1,2,2,3,4],{bias:1,init:0,fallback:0});
check(0x4ec44c,0x4ec46f,7,[0,null,null,1,1,0,0]);
check(0x4ec4f6,0x4ec521,7,[1,2,1,2,null,3],{offset:0x90});
check(0x4ec5a6,0x4ec5d1,7,[1,1,2,2,null,3],{offset:0x90});
check(0x4ec65d,0x4ec7b4,6,[0,1,2,3,4,13,14,15,16,17,18,19,5,20,7,8,10,11,6,9,12,
  21,22,23,24,25,26,27,28,29,30,31,32],{offset:0x20,fallback:-1});
console.log(checks,'translated condition selectors passed');
