// CPU-side programmable rendering only. Both versions use fresh renderers and
// deterministic fake GPU objects. The counters are commands, not GPU timings.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {prepareProgram} from './program_fixture.mjs';

const args=process.argv.slice(2);
const [base='.',candidate='.',size='10',count='4',period='4',states='2']=args.filter(x=>!x.startsWith('--'));
const cpu=args.includes('--cpu'),vary=args.includes('--vary-samplers');
// @file replays a sequence of anonymous pipeline IDs and sampler counts.
// Culling, mask, stride, materials and uniform contents remain synthetic.
const trace=count.startsWith('@')?JSON.parse(await readFile(count.slice(1),'utf8')):null;
const batch=Number(size),slots=trace?null:Number(count),runLength=trace?null:Number(period);
const stateCount=trace?trace.samplers.length:Number(states);
assert.ok(Number.isInteger(batch) && batch>0 && batch<=530);
assert.ok(Number.isInteger(stateCount) && stateCount>=1 && stateCount<=256);
const slotCounts=trace?.samplers??Array(stateCount).fill(slots);
assert.ok(slotCounts.every(n=>Number.isInteger(n) && n>=0 && n<=16));
const draws=trace?.draws??5300,rounds=13;
assert.ok(Number.isSafeInteger(draws) && draws>0 && draws<=1000000);
const sequence=new Uint8Array(draws);
if (trace) {
  let cursor=0;
  for (const [id,n] of trace.runs) {
    assert.ok(Number.isInteger(id) && id>=0 && id<stateCount);
    assert.ok(Number.isInteger(n) && n>0 && cursor+n<=draws);
    sequence.fill(id,cursor,cursor+n);
    cursor+=n;
  }
  assert.equal(cursor,draws);
} else {
  assert.ok(Number.isSafeInteger(runLength) && runLength>=1);
  for (let i=0;i<draws;i++) sequence[i]=Math.floor(i/runLength)%stateCount;
}
const literalArgs=args.filter(x=>x.startsWith('--defaults='));
assert.ok(literalArgs.length<=1);
const defaults=literalArgs[0]?.slice('--defaults='.length).split(',').map(Number);
if (defaults) assert.equal(defaults.length,2,'expected --defaults=VS,PS');
const registers=args.includes('--registers');
const prepare=dir=>prepareProgram(dir,slotCounts,sequence,batch,{cpu,vary,defaults,registers});
const runs=[await prepare(base),await prepare(candidate)],times=[[],[]];
const results=[];
for (let r=-3;r<rounds;r++) {
  for (const i of r%2?[1,0]:[0,1]) {
    const result=runs[i].run();
    results[i]=result;
    if (r>=0) times[i].push(result.ms);
    assert.equal(result.calls.draw,draws);
  }
  assert.equal(results[0].sum,results[1].sum);
  assert.deepEqual(results[0].stats,results[1].stats);
  if (args.includes('--same-commands')) assert.deepEqual(results[0].calls,results[1].calls);
}
for (const run of runs) run.close();
const medianMs=times.map(ms=>ms.sort((a,b)=>a-b)[rounds>>1]);
console.log(JSON.stringify({rounds,draws,batch,slots,runLength,stateCount,cpu,vary,defaults,registers,medianMs,commands:results.map(r=>r.calls)}));
