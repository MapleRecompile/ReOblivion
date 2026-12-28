// Replay selected walk-cluster transfers through both exports of a paired module.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const {w,hash}=await load(process.argv[2]);
w.initialize_sections();
w.bind_imports();
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
const base=0x9000000,sp=base+6144;
const memory=new Uint8Array(w.memory.buffer,w.guest()+base,8192);

function replay(run,pc,seed,n,split) {
  w.enter(pc);
  memory.fill(0);
  regs[1]=regs[6]=base;
  regs[3]=seed;
  regs[4]=sp;
  guest.setUint32(sp,0x20000,true);
  for(const addr of [sp+12,base+0x100,base+0x108]) guest.setUint32(addr,seed,true);
  guest.setUint16(0xae7150,seed%6,true);
  return [split,n-split].map(budget=>{
    const reason=run(budget);
    return {reason,pc:w.pc(),last:w.last(),stop:w.stop_reason(),cpu:cpu.slice(),memory:memory.slice()};
  });
}

const paths=[[0x6e03f0,0x6e0403],[0x70137d,0x6fd080],[0x4ce791,0x41d130,0x41cd10],
             [0x700bdb,0x749d40],[0x41d410,0x41cd10],[0x41d130,0x41cd10]];
let checks=0;
for (const path of paths) for (const seed of [0,1,2,3,4,5,18,0x3f800000,0x7fc00000,0xffffffff]) {
  for (let split=0;split<=path.length;split++) {
    const a=replay(w.run_prefix,path[0],seed,path.length,split);
    const b=replay(w.run,path[0],seed,path.length,split);
    assert.deepEqual(a,b);
    assert.equal(a[1].reason,0);
    const alternate=path[0]===0x6e03f0 && seed%6===5;
    assert.equal(a[1].last,alternate?0x6e0446:path.at(-1));
    checks+=2;
  }
}
console.log(JSON.stringify({hash,checks}));
