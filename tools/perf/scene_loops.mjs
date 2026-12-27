// Run the same reviewed blocks with and without direct intra-loop edges.
// Compare every CPU byte, including flags, and the writable guest ranges.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const dirs=process.argv.slice(2);
assert.equal(dirs.length,2,'provide unlinked and --scene-loops builds');
const base=0x9000000,scan=0x714c37,copy=0x6d34b8;
async function load(dir) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(dir,'oblivion.wasm')),{});
  const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
  const bytes=new Uint8Array(w.memory.buffer,w.guest()+base,2048);
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const data=new DataView(bytes.buffer,bytes.byteOffset,bytes.byteLength);
  w.initialize_sections();
  function init(pc,n,hit=-1,offset=1024,step=16) {
    w.enter(pc);
    for (let i=0;i<bytes.length;i++) bytes[i]=i*17+31;
    if (pc===scan) {
      regs[1]=base+64;
      regs[6]=base;
      regs[7]=0xdeadbeef;
      data.setUint32(8,n,true);
      if (hit>=0) data.setUint32(64+4*hit,regs[7],true);
    } else {
      regs[0]=base+64;
      regs[1]=step;
      regs[2]=base+offset;
      regs[3]=n;
      regs[7]=12;
    }
  }
  function run(budget) {
    return [w.run(budget),w.last(),w.pc(),w.flags(),cpu,bytes];
  }
  function bench(pc) {
    const n=1<<19;
    init(pc,n);
    const blocks=pc===scan?2*n:n;
    const begin=performance.now();
    const status=w.run(blocks);
    const cost=performance.now()-begin;
    assert.deepEqual([status,w.last(),w.pc()],[0,pc===scan?scan+4:copy,pc===scan?0x714c46:0x6d34cf]);
    return cost;
  }
  return {init,run,bench};
}
const [original,candidate]=await Promise.all(dirs.map(load));
let checks=0;
for (const params of [[scan,20],[scan,20,0],[scan,20,11],[scan,20,19],
                      [copy,20],[copy,20,-1,65,12],[copy,20,-1,1025,-16],[copy,20,-1,70,0]]) {
  const [pc,n,hit]=params;
  const total=pc===copy?n:hit===undefined?2*n:2*hit+1;
  for (let budget=0;budget<=total;budget++) {
    original.init(...params);
    candidate.init(...params);
    for (const count of [budget,total-budget,1]) {
      assert.deepEqual(candidate.run(count),original.run(count));
      checks++;
    }
  }
}
const results=[];
for (const pc of [scan,copy]) {
  const times=[[],[]];
  for (let round=0;round<14;round++) for (const i of round%2?[1,0]:[0,1]) {
    const ms=[original,candidate][i].bench(pc);
    if (round>=3) times[i].push(ms);
  }
  results.push({pc:pc.toString(16),iterations:1<<19,medianMs:times.map(t=>t.sort((a,b)=>a-b)[5])});
}
console.log(JSON.stringify({dirs,checks,results}));
