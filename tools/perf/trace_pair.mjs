// Bounded dynamic call -> lookup -> RET -> caller paths and four RET targets.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';
import pins from './dispatch_builds.json' with {type:'json'};

const base=await load(process.argv[2]),trial=await load(process.argv[3]);
assert.equal(base.hash,pins['stack-single']);
assert.notEqual(trial.hash,base.hash);
const start=0x9000000;
const known=[0x6d8117,0x6dff70,0x6dff83,0x6dffb2,0x6dffbf,0x6dffc3,0x6d8132];

function setup(w) {
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
  const data=new Uint8Array(w.memory.buffer,w.guest()+start,8192);
  const guest=new DataView(w.memory.buffer,w.guest());
  const put=(p,x)=>guest.setUint32(p,x,true);
  return (run,{pc=known[0],offset=0,target=known[1],index=0,fault=false,seed=0},budgets)=>{
    w.enter(pc);
    data.fill(0);
    const sp=start+(pc===0x6d63d0?4096:6144)+offset,vt=start+4096;
    const object=start+offset;
    regs.fill(0);
    // At 6dff83 the saved EBX contributes index * 64 to the lookup address.
    regs[3]=fault?0x1800000:0;
    regs[4]=sp;
    regs[6]=7;
    regs[7]=start+4096;
    if(pc===0x6d63d0) {
      // Reproduce zone_hop_edges seeds 3 and 7. The argument at sp+4
      // selects 0x6cae6a80, outside the guest and the Wasm backing store.
      new Uint32Array(data.buffer,data.byteOffset,data.length/4).fill(start);
      regs.fill(start);
      regs[0]=0;
      regs[3]=seed&4?1:start;
      regs[4]=sp;
      const flags=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
      for(let i=9;i<15;i++) flags[i]=(seed>>((i-9)%3))&1;
    } else if(pc===0x401027) {
      put(sp,target);
    } else {
      put(0xae71d4,object);
      put(object,vt);
      put(vt+0xc8,target);
      guest.setUint16(0xae71c4+14,0,true);
      guest.setUint16(0xae7180,index,true);
    }
    const frames=[];
    for(const n of budgets) {
      let status;
      try {status=run(n);} catch(e) {
        if (!(e instanceof WebAssembly.RuntimeError)) throw e;
        status=e.message;
      }
      frames.push({last:w.last(),pc:w.pc(),stop:w.stop_reason(),status,cpu:cpu.slice(),data:data.slice()});
      if(status) break;
    }
    return frames;
  };
}

const original=setup(base.w),candidate=setup(trial.w);
let checks=0,traps=0;
function verify(args,budgets) {
  const ref=original(base.w.run,args,budgets);
  for(const run of [trial.w.run,trial.w.run_prefix])
    assert.deepEqual(candidate(run,args,budgets),ref,JSON.stringify({args,budgets}));
  checks++;
  if(typeof ref.at(-1).status==='string') traps++;
  return ref;
}
function splits(args,path) {
  const frames=verify(args,path.map(()=>1));
  assert.deepEqual(frames.map(r=>r.last),path);
  assert.ok(frames.every(r=>r.status===0));
  for(let n=1;n<=path.length;n++) for(let s=0;s<=n;s++)
    assert.deepEqual(verify(args,[s,n-s]).at(-1),frames[n-1]);
}
for(let offset=0;offset<4;offset++) {
  splits({offset},known);
  splits({offset,index:8},[known[0],known[1],known[5],known[6]]);
  for(const target of [0x401da8,0x401a9e,0x48fa52,0x48facf])
    splits({pc:0x401027,target,offset},[0x401027,target]);
  for(const target of [base.w.dynamic_base(),0x401001,0x30000,0x20000]) {
    for(const pc of [known[0],0x401027]) {
      const exit=verify({pc,target,offset},[2])[0];
      assert.equal(exit.pc,target);
      assert.ok(exit.status);
    }
  }
  for(const budgets of [[3],[1,2],[2,1],[1,1,1]]) {
    const end=verify({fault:true,offset},budgets).at(-1);
    assert.match(String(end.status),/out of bounds/i);
  }
}
for(const seed of [3,7]) for(const n of [1,2]) {
  const end=verify({pc:0x6d63d0,seed},[n])[0];
  assert.equal(end.last,0x6d63d0);
  assert.match(String(end.status),/out of bounds/i);
}
console.log({hash:trial.hash,checks,traps});
