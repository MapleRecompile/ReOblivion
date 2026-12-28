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
const args=process.argv.slice(2);
const compact=args.includes('--compact') || paths.length===70;
const modules=args.filter(a=>a!=='--compact');
assert.equal(modules.length,2);
assert.equal(paths.length,compact?70:32);
const base=await load(modules[0]),trial=await load(modules[1]);
assert.equal(base.hash,pins['stack-single']);
const paired=compact ? [
  'f5ae00b5098eaedc64945db582e568e0195a1f67752d2a77e8552a3b74be98c8',
  '7a0b3f5bd06df20af302fdffa1cacb4266534788d1f390150213c8ce508f79d7'
].includes(trial.hash) : [
  '58554b5a4586e962f8942ea20ffe8d39148709e3b93be794ae6c1c292658714b',
  '9d4591e886c2e4db84ee8bf609607c46fa3dd64dcb7799bc96b7dbb11dcc204d'
].includes(trial.hash);
if (compact && !paired) assert.ok([
  'f6b0defab4f3a0db2e02cd8df9504d84104c92bc89402b27bef6f8eaa64d2ae3',
  '9064ff8f64550b849b0ccad666967a143da20fa37c622b22341dfb9c507728c0',
  '53337ca4dae0bc421ee4f619e4f6d05af94b78abee4d7c4eabe56e296c95ac36',
  'f7b15433fdf7de8f835146488eea93141fae16a6de428a9866221b051b0016c0'
].includes(trial.hash));
else if (!paired) assert.ok([
  '42f20263fb164ebb2e3ebd338149d8c9e1889471dc381890fd05af3b58528675',
  'a6482269d25771bc5a7360e134ee7bc9af6b6823561fd942b2c8be1b930d3333'
].includes(trial.hash));
assert.equal(typeof trial.w.run_prefix,paired?'function':'undefined');

function runner(w,run) {
  const step=probe(w,run);
  const prefix=new Uint8Array(w.memory.buffer,w.guest()-64,4160);
  const compare=guarded(prefix,(pc,[k,n])=>step(pc,k,n));
  return (pc,k,n)=>compare(pc,[k,n]);
}
const ref=runner(base.w,base.w.run),test=runner(trial.w,paired?trial.w.run_prefix:trial.w.run);
let checks=0,traps=0,calls=0,returns=0,continued=0,nestedStops=0;
const hits=new Set(),resumed=new Set(),errors=[];
for (const [pc,target,next,exits,seen,nested=[]] of paths) for (let k=0;k<8;k++) {
  let resume=false;
  for (let n=1;n<=(compact?11:10);n++) {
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
    if (nested.includes(expected.last)) {
      nestedStops++;
      break;
    }
    if (exits.includes(expected.last)) {
      if (expected.pc!==next) break;
      resume=true;
      returns++;
    } else if (!seen.includes(expected.pc)) break;
  }
}
console.log({checks,traps,calls,returns,continued,callers:hits.size,resumed:resumed.size,...(compact?{nestedStops}:{})});
assert.deepEqual(errors,[]);
assert.deepEqual([checks,traps,calls,returns,continued,hits.size,resumed.size,nestedStops],
  compact?[2284,4,560,400,396,70,61,72]:[934,4,256,178,174,32,24,0]);
