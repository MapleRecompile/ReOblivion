// Offline execution of real indirect transfer blocks. The receiver and
// register values are synthetic. Stop before executing the destination.
import assert from 'node:assert/strict';
import {readFile,writeFile} from 'node:fs/promises';
import {join} from 'node:path';
import {load} from '../../tools/perf/trial_wasm.mjs';
import {traceIndirect} from '../../tools/analyze/indirect.mjs';
import {verifiedMenu} from '../../web/host/menu_settings.mjs';
import {indirectHints} from '../../web/host/indirect.mjs';
import {timestamp} from '../../web/host/cpu.mjs';

const dir=process.argv[2]??'build/release',profile='tes4-1.0.228-cb6aa2fb';
const audit=JSON.parse(await readFile('analysis/'+profile+'/player/aot-gaps.json'));
const {w,hash}=await load(dir);
w.initialize_sections();
w.bind_imports();
const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
const view=new DataView(w.memory.buffer,w.guest(),w.capacity());
const read=p=>view.getUint32(p,true),put=(p,x)=>view.setUint32(p,x,true);
const obj=0x19000000,sp=obj+0x10000,buffer=obj+0x2000;
const text=await readFile(join(dir,'menu_blocks_local.mjs'),'utf8');
const supplement=await verifiedMenu(w,text,()=>timestamp({microseconds:()=>0x1000001}));
const {driver,sample}=traceIndirect(w,audit,hash,{supplement});
function step(block) {
  assert.equal(w.pc(),block);
  assert.equal(driver.run(1),0);
}

for (let i=0;i<131;i++) {
  const entry=0xab6ee0+i*40,handler=read(entry+24);
  w.enter(0x50cba9);
  cpu[4]=sp;cpu[6]=entry;cpu[1]=handler;
  assert.equal(driver.run(1),0);
  assert.equal(w.pc(),handler);
  assert.equal(read(cpu[4]),0x50cbc4);
  assert.equal(indirectHints({view,registers:cpu},{pc:handler,esp:cpu[4]}).returnPC,0x50cbc4);
}
assert.equal(sample.edges.length,129);
assert.equal(sample.edges.reduce((n,e)=>n+e.hits,0),131);

const tails=[
  [0x6e4f9b,0x90],[0x7b3fbd,0x54],[0x7b45a9,0x54],[0x7c73db,0],
  [0x7c74b4,8],[0x7e7a20,0x24],[0x7e7c3f,16],[0x7e7cb8,24],
  [0x7ff630,16],[0x809c30,8],[0x809c40,12],[0x809fc0,12],
];
for (const [block,offset] of tails) {
  for (const table of [0xa437a0,0xa3cf90]) {
    w.enter(block);
    cpu[0]=cpu[6]=obj;cpu[1]=block===0x7c74b4?obj+12:obj;cpu[4]=sp;
    put(obj,table);put(obj+8,obj);put(0xb4ead4,obj);put(sp,0x401010);
    step(block);
    assert.equal(w.pc(),read(table+offset));
    assert.equal(cpu[1],obj);
  }
}
assert.equal(new Set(sample.edges.map(e=>e.site)).size,13);
assert.equal(sample.overflow,false);

// RDTSC must resume once at the exact successor without replaying stores.
w.enter(0x7c0dc5);
cpu[0]=obj;cpu[4]=sp;put(obj+0x1a4,buffer);
step(0x7c0dc5);
assert.equal(w.pc(),0x7c0ddc);
assert.deepEqual([...cpu.slice(0,3)],[0xe80003e8,buffer,3]);
put(buffer,123);
step(0x7c0ddc);
assert.equal(read(buffer),123);
assert.equal(read(buffer+4),0xe80003e8);
assert.equal(read(obj+0x1a4),buffer+16);
w.enter(0x78cf0b);
assert.throws(()=>driver.run(1),/int3 · 0x78cf0b/);
assert.equal(w.pc(),0x78cf0b);
if (process.argv[3]) await writeFile(process.argv[3],JSON.stringify({
  profile,wasmSha256:hash,supplementSha256:audit.supplementSha256,synthetic:true,indirectEdges:sample,
})+'\n');
console.log('131 console calls and 24 virtual tail jumps,',sample.edges.length,'unique edges, RDTSC and INT3 passed');
