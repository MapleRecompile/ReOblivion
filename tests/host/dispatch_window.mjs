// Exercise the driver's hot image range and the cold sentinel/stub path
// with an actual translated block as the preceding instruction.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const [base,size]=new Uint32Array(w.memory.buffer,w.module_table(),2);
const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
const data=new DataView(w.memory.buffer,w.guest(),w.capacity());
const scan=0x42d4c0;
w.initialize_sections();
w.bind_imports();
w.enter(scan);
const sentinel=data.getUint32(cpu[4],true);
const cases=[[sentinel,1],[sentinel+1,4],[0,4],[0xffffffff,4],
  [base-1,4],[base,3],[base+size-1,3],[base+size,4],[scan+1,3]];
for (const [start,end] of [[Number(imports[0].stubVA),Number(imports.at(-1).stubVA)+16],
                            [w.dynamic_base(),w.dynamic_base()+65536]]) {
  cases.push([start-16,4],[start,2],[start+1,4],[end-16,2],[end-1,4],[end,4]);
}
for (const [target,reason] of cases) {
  cpu[0]=0x9000000;
  data.setUint8(cpu[0],1);
  cpu[8]=scan;
  assert.equal(w.run(1),0);
  assert.equal(w.last(),scan);
  cpu[8]=target;
  assert.equal(w.run(0),0);
  assert.equal(w.last(),scan);
  assert.equal(w.run(1),reason,target.toString(16));
  assert.equal(w.stop_reason(),reason);
  assert.equal(w.pc()>>>0,target);
  // In-image holes reach dispatch, but external exits preserve the site.
  assert.equal(w.last()>>>0,reason===3?target:scan);
}
console.log(cases.length,'dispatch boundaries preserve stop reason, EIP and last block');
