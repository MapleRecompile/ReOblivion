// Drive the original parent walk, TileMenu type query, ID conversion and
// HUD, main and options menu binding. Only the tile tree and menu instance are synthetic.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const tile=0x9000000,root=tile+256,parent=root+256,hud=parent+256;
mem.setUint32(tile+0x10,root,true);
mem.setUint32(root,0xa273ac,true);
mem.setUint32(root+0x10,parent,true);
mem.setUint32(parent+0x10,0,true);
const fields=new Uint32Array(w.memory.buffer,w.guest()+hud,32);
const bindings=[
  [0xa284c4,[1,2,3,4,5,6,7,14,8,91,16,18,20]],
  [0xa291a4,[2,null,3,4,5,6,7,8]],
  [0xa29694,[2,5,6,7,8,9]]
];
let checks=0;
for (const [table,order] of bindings) for (const owner of [hud,0]) for (let id=-1;id<128;id++) {
  mem.setUint32(root+0x44,owner,true);
  fields.fill(0xcccccccc);
  fields[0]=table;
  const expected=fields.slice();
  if (owner && order.includes(id)) expected[10+order.indexOf(id)]=tile;
  w.enter(0x57d29d);
  const sp=regs[4];
  regs[7]=tile;
  mem.setFloat32(sp+0x14,id,true);
  for (let n=0;n<100 && w.pc()!==0x57d2bc;n++)
    assert.equal(w.run(1),0,'unexpected stop at '+w.pc().toString(16));
  assert.deepEqual([w.pc(),regs[4]],[0x57d2bc,sp]);
  assert.deepEqual(fields,expected,JSON.stringify({table,owner,id}));
  checks++;
}
console.log(checks,'translated HUD, main and options tile bindings passed');
