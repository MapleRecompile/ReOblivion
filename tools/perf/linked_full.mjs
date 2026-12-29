// Compare bounded visits to the real state list using two independently linked engines.
import assert from 'node:assert/strict';
import {makeInit,globalPtr} from './linked_inputs.mjs';
import {load} from './trial_wasm.mjs';

const ref=await load(process.argv[2]),trial=await load(process.argv[3]);
assert.equal(ref.hash,'ec00c32b8cf3c1d3cd28f88cfaeb8637479eff1dba2a27b72b52971e36a2735d');
assert.equal(trial.hash,'6e0e159820b071ceb7785310753de1a887a5084fe8523dbe4e7fcde5254ead49');
function setup({w}) {
  w.initialize_sections();
  w.bind_imports();
  const base=0x9000000;
  const guest=Buffer.from(w.memory.buffer,w.guest(),w.capacity());
  const cpu=Buffer.from(w.memory.buffer,w.regs(),w.cpu_bytes());
  const page=guest.subarray(base,base+4096),global=guest.subarray(globalPtr-64,globalPtr+64);
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,16);
  const init=makeInit((p,x)=>guest.writeUInt32LE(x,p),regs,base,()=>{
    w.enter(0x6d7510);page.fill(0xa7);global.fill(0xcd);
  });
  return {guest,step(input,n){
    init(input);
    return {reason:w.run(n),pc:w.pc(),last:w.last(),stop:w.stop_reason(),cpu,page,global};
  }};
}
const a=setup(ref),b=setup(trial);
let checks=0,nodes=0,enabledChecks=0;
function compare(input,n,expected) {
  for(const enabled of [0,1]) {
    trial.w.route_select(enabled);
    const x=a.step(input,n),y=b.step(input,n);
    const key=JSON.stringify({input,n,enabled});
    for(const k of ['reason','pc','last','stop']) assert.equal(y[k],x[k],k+key);
    for(const k of ['cpu','page','global']) assert.ok(x[k].equals(y[k]),k+key);
    const merged=trial.w.linked_nodes()-nodes;
    if(!enabled || expected!==undefined) assert.equal(merged,enabled?expected:0,key);
    assert.ok(merged>=0 && merged*5<=n,key);
    nodes+=merged;
    checks++;
    enabledChecks+=enabled;
  }
}
for(const length of [1,2,3,8,10,31,32,33,63]) {
  const budgets=new Set([0,1,2,3,4,5,length*5-1,length*5]);
  if(length>1) for(const n of [6,7,9,10]) budgets.add(n);
  for(let offset=0;offset<4;offset++) for(const changed of new Set([-1,0,length>>1,length-1]))
    for(const n of budgets) compare({length,offset,changed},n,changed<0?Math.floor(n/5):undefined);
}
for(const alias of ['global','object','vtable','node','slot'])
  for(const n of [1,2,3,4,5]) compare({length:1,alias},n,0);
for(const n of [4,5,32,159,160,161,319,320,321,1003]) compare({length:3,cycle:true},n,Math.floor(n/5));
assert.equal(trial.w.route_count(),enabledChecks);
assert.ok(a.guest.equals(b.guest));
assert.ok(nodes>0);
console.log(JSON.stringify({baseline:ref.hash,candidate:trial.hash,checks,enabledChecks,nodes,
  hits:trial.w.linked_hits(),attempts:trial.w.linked_attempts(),guestBytes:a.guest.length}));
