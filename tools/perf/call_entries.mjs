// Retire the real caller, the bounded part of its callee, and at most one
// block after a matching return. Compare each cut point in fresh CPU states.
import assert from 'node:assert/strict';
import {isDeepStrictEqual} from 'node:util';
import {readFileSync} from 'node:fs';
import {guarded} from './arena_entries.mjs';
import {probe} from './spike_entries.mjs';
import {load} from './trial_wasm.mjs';
import pins from './dispatch_builds.json' with {type:'json'};

const paths=JSON.parse(readFileSync(0,'utf8'));
const base=await load(process.argv[2]),trial=await load(process.argv[3]);
assert.equal(base.hash,pins['stack-single']);
const paired=[
  '58554b5a4586e962f8942ea20ffe8d39148709e3b93be794ae6c1c292658714b',
  '9d4591e886c2e4db84ee8bf609607c46fa3dd64dcb7799bc96b7dbb11dcc204d'
].includes(trial.hash);
if (!paired) assert.ok([
  '42f20263fb164ebb2e3ebd338149d8c9e1889471dc381890fd05af3b58528675',
  'a6482269d25771bc5a7360e134ee7bc9af6b6823561fd942b2c8be1b930d3333'
].includes(trial.hash));
assert.equal(typeof trial.w.run_prefix,paired?'function':'undefined');
assert.equal(paths.length,32);
function runner(w,run) {
  const step=probe(w,run);
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,4160);
  const compare=guarded(prefix,(pc,[k,n])=>step(pc,k,n));
  return (pc,k,n)=>compare(pc,[k,n]);
}
const ref=runner(base.w,base.w.run),test=runner(trial.w,paired?trial.w.run_prefix:trial.w.run);
let checks=0,traps=0,calls=0,returns=0,continued=0;
const hits=new Set(),resumed=new Set(),errors=[];
for (const [pc,target,next,exits,seen] of paths) for (let k=0;k<8;k++) {
  let resume=false;
  for (let n=1;n<=10;n++) {
    const expected=ref(pc,k,n);
    const actual=test(pc,k,n);
    const fields=Object.keys(expected).filter(key=>!isDeepStrictEqual(expected[key],actual[key]));
    if (fields.length) errors.push([pc.toString(16),k,n,expected.last.toString(16),actual.last.toString(16),fields]);
    checks++;
    if(typeof expected.reason==='string'){traps++;break;}
    assert.equal(expected.reason,0);
    if (resume) {
      assert.equal(expected.last,next);
      continued++;
      resumed.add(pc);
      break;
    }
    if(n===1) {
      assert.equal(expected.last,pc);
      assert.equal(expected.pc,target);
      calls++;
      hits.add(pc);
    }
    if(exits.includes(expected.last) && expected.pc===next) {
      resume=true;
      returns++;
    } else if (!seen.includes(expected.pc)) break;
  }
}
console.log({checks,traps,calls,returns,continued,callers:hits.size,resumed:resumed.size});
assert.deepEqual(errors,[]);
assert.deepEqual([checks,traps,calls,returns,continued,hits.size,resumed.size],
  [934,4,256,178,174,32,24]);
