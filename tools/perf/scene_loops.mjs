// Run the same reviewed blocks with and without direct intra-loop edges.
// Compare every CPU byte, including flags, and the writable guest ranges.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const dirs=process.argv.slice(2);
assert.equal(dirs.length,2,'provide unlinked and --scene-loops builds');
const base=0x9000000,scan=0x714c37,copy=0x6d34b8;
const gather=0x6d3390,bytesCopy=0x6d4103,list=0x6d7620,pair=0x6d34f0,quad=0x6d3480;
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
    } else if (pc===gather) {
      // Keep the index array, descriptor, stack and both streams in the
      // compared region. REP MOVSD/MOVSB may see unaligned or aliased data.
      regs[0]=base+512;
      regs[2]=base+offset;
      regs[3]=base+64;
      regs[4]=base+128;
      regs[7]=base+256;
      data.setUint16(64+8,n,true);
      data.setUint32(64+0x14,step,true);
      data.setUint32(64+0x1c,12,true);
      data.setUint32(64+0x20,16,true);
      data.setUint32(128+0x18,3,true);
      data.setUint32(128+0x24,regs[7],true);
      for (let i=0;i<n;i++) data.setUint16(256+i*2,n-i-1,true);
    } else if (pc===list) {
      regs[0]=base+64;
      regs[1]=base;
      regs[2]=0xdeadbeef;
      regs[4]=base+1024;
      data.setUint32(1024+8,base+32,true);
      for (let i=0;i<n;i++) {
        data.setUint32(64+12*i,i===hit?regs[2]:i,true);
        data.setUint32(72+12*i,i+1<n?regs[0]+12*(i+1):0,true);
      }
    } else if (pc===bytesCopy) {
      regs[0]=base+offset;
      regs[5]=64-offset;
      regs[7]=n;
    } else {
      regs[0]=base+64;
      regs[1]=step;
      regs[2]=base+offset;
      regs[3]=n;
      regs[7]=pc===pair?8:pc===quad?16:12;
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
    assert.deepEqual([status,w.last(),w.pc()],[0,pc===scan?scan+4:pc,exits.get(pc)]);
    return cost;
  }
  return {init,run,bench};
}
const [original,candidate]=await Promise.all(dirs.map(load));
const exits=new Map([[scan,0x714c46],[copy,0x6d34cf],[pair,0x6d3501],[quad,0x6d349d],
  [bytesCopy,0x6d410c],[list,0x6d762b],[gather,0x6d33d3]]);
let checks=0;
for (const params of [[scan,20],[scan,20,0],[scan,20,11],[scan,20,19],
                      [copy,20],[copy,20,-1,65,12],[copy,20,-1,1025,-16],[copy,20,-1,70,0],
                      [list,20],[list,20,0],[list,20,9],[list,20,19],
                      [bytesCopy,20],[bytesCopy,20,-1,65],[bytesCopy,20,-1,63],
                      [pair,20],[pair,20,-1,65,0],[quad,20],[quad,20,-1,1023,-16],
                      [gather,20],[gather,20,-1,513,11],[gather,20,-1,1025,0]]) {
  const [pc,n,hit=-1]=params;
  // The gather reloads the index pointer only between iterations. A
  // successful lookup exits before following the next index or node.
  let total=n,exit=exits.get(pc);
  if (pc===gather) total=2*n-1;
  if (pc===scan || pc===list) {
    total=hit<0?2*n:2*hit+1;
    if (hit>=0) exit=pc===list?0x6d7642:0x714c48;
  }
  for (let budget=0;budget<=total;budget++) {
    original.init(...params);
    candidate.init(...params);
    for (const [i,count] of [budget,total-budget,1].entries()) {
      const state=candidate.run(count);
      assert.deepEqual(state,original.run(count));
      if (i===1) assert.equal(state[2],exit);
      checks++;
    }
  }
}
const results=[];
for (const pc of [scan,copy,pair,quad,bytesCopy]) {
  const times=[[],[]];
  for (let round=0;round<14;round++) for (const i of round%2?[1,0]:[0,1]) {
    const ms=[original,candidate][i].bench(pc);
    if (round>=3) times[i].push(ms);
  }
  results.push({pc:pc.toString(16),iterations:1<<19,medianMs:times.map(t=>t.sort((a,b)=>a-b)[5])});
}
console.log(JSON.stringify({dirs,checks,results}));
