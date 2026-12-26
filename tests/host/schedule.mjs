// Invoke the translated predicate including its clock read and x87 conversion.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const clock=0x9000000,schedule=clock+256;
mem.setUint32(0xad5074,clock,true);
const days=[[0],[1],[2],[3],[4],[5],[6],[1,2,3,4,5],[0,6],[1,3,5],[2,4]];
let checked=0;
for (const previous of [0,1]) for (let current=0;current<7;current++) {
  mem.setFloat32(clock+0x24,current+70,true);
  for (let selector=0;selector<256;selector++) {
    mem.setUint8(schedule+0x2d,selector);
    w.enter(0x55b550);
    const sp=regs[4];
    mem.setUint32(sp+4,previous,true);
    regs[1]=schedule;
    regs[6]=0x76543210;
    const result=w.run(100);
    const expected=Number(days[selector]?.includes((current+7-previous)%7)??false);
    assert.deepEqual([result,regs[0]&255,regs[4],regs[6]],[1,expected,sp+8,0x76543210],
      JSON.stringify({current,previous,selector,pc:w.pc().toString(16)}));
    checked++;
  }
}
console.log(checked,'translated day checks passed');
