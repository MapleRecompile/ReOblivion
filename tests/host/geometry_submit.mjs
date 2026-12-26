// Exercise both real geometry wrappers up to the renderer call. The geometry
// and renderer memory are fixtures. Dispatch and state checks run in Wasm.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
w.initialize_sections();
w.bind_imports();
const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=a=>mem.getUint32(a,true),put=(p,v)=>mem.setUint32(p,v,true);
const geometry=0x9000000,renderer=geometry+2048;
put(renderer,0xa36bf0);
put(geometry+12,0);
put(geometry+0x200,0x12345678);
put(geometry+0x204,0x34567890);
let checks=0;
for (const strips of [false,true]) for (const second of [0,1]) {
  put(geometry,strips?0xa3e830:0xa3e100);
  const entry=get(get(geometry)+132+4*second);
  const submit=get(get(renderer)+0x160+8*second+(strips?4:0));
  assert.equal(submit,second?(strips?0x6ce2a0:0x6ce090):0x6cdf80);
  for (const a of [0,1,2]) for (const b of [0,1,2]) for (const enabled of [0,1,2]) {
    put(renderer+12,0);
    put(renderer+16,0);
    put(renderer+0x200,a);
    put(renderer+0x204,b);
    mem.setUint8(renderer+0x20c,enabled);
    w.enter(entry);
    const sp=regs[4];
    regs[1]=geometry;
    regs[6]=123;
    regs[7]=345;
    put(sp+4,renderer);
    let status=0;
    for (let step=0;step<30 && !status && w.pc()!==submit;step++) status=w.run(1);
    assert.deepEqual([get(renderer+12),get(renderer+16)],[0x12345678,0x34567890]);
    if ((a===1 || b===1) && enabled===1) {
      assert.deepEqual([status,w.pc(),regs[1],regs[4],get(regs[4]),get(regs[4]+4)],
        [0,submit,renderer,sp-16,entry+56,geometry]);
    } else assert.deepEqual([status,regs[4],regs[6],regs[7]],[1,sp+8,123,345]);
    checks++;
  }
}
console.log(checks,'translated triangle list and strip render gates passed');
