import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {guarded} from './arena_entries.mjs';
import {probe} from './spike_entries.mjs';
import {load} from './trial_wasm.mjs';
import pins from './dispatch_builds.json' with {type:'json'};

const edges=JSON.parse(readFileSync(0,'utf8'));
assert.equal(edges.length,32);
const base=await load(process.argv[2]),trial=await load(process.argv[3]);
assert.equal(base.hash,pins['stack-single']);
assert.notEqual(base.hash,trial.hash);
function run(w,fn) {
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,64+4096);
  const step=probe(w,fn);
  return [1,2].map(n=>guarded(prefix,(pc,k)=>step(pc,k,n)));
}
const a=run(base.w,base.w.run);
const b=run(trial.w,trial.w.run_prefix??trial.w.run);
const hits=new Set();
let checks=0,traps=0,complete=0;
for (const [pc,target] of edges) for(let k=0;k<8;k++) for(let i=0;i<2;i++){
  const ref=a[i](pc,k);
  assert.deepEqual(b[i](pc,k),ref,'branch '+pc.toString(16)+' seed '+k+' budget '+(i+1));
  checks++;
  if(typeof ref.reason==='string') traps++;
  else {
    assert.equal(ref.reason,0);
    assert.equal(ref.last,i?target:pc);
    if (!i) assert.equal(ref.pc,target);
    else {hits.add(pc);complete++;}
  }
}
console.log({checks,traps,complete,edges:hits.size,hash:trial.hash});
assert.equal(hits.size,edges.length);
