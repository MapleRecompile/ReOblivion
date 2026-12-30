// Verify every byte against the linked target names, independently of both selectors.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const {wasm,pcs,held,source,start,end,addedBytes,bench}=JSON.parse(readFileSync(0,'utf8'));
const {instance}=await WebAssembly.instantiate(Buffer.from(wasm,'hex'));
const {seen,direct,window}=instance.exports;
const keys=new Set(pcs),lo=Math.min(...keys),hi=Math.max(...keys);
let checks=0;
function check(pc) {
  const hit=keys.has(pc);
  for (const select of [direct,window]) {
    const context=(pc*17+0xbad01234)|0;
    seen.value=0x1234;
    assert.equal(select(context,pc),Number(hit));
    assert.equal(seen.value,hit?context^pc:0x1234);
    checks++;
  }
}
for (let pc=lo-1;pc<=hi+1;pc++) check(pc);
for (const pc of [0,1,0x7fffffff,0x80000000,0xffffffff,lo+0x80000000]) check(pc);
assert.ok(held.every(pc=>keys.has(pc)));
const inside=pc=>pc>=start && pc<=end;
const result={unit:lo,start,end,addedBytes,checks,keys:keys.size,holes:hi-lo+1-keys.size,
  windowKeys:pcs.filter(inside).length,source,held:held.length,windowHits:held.filter(inside).length};
if (bench) {
  assert.ok(held.length);
  // Repeat whole traces without shuffling or truncating. Only histograms
  // lack an execution order and use a deterministic permutation.
  const data=new Uint32Array(held.length*Math.ceil(240000/held.length));
  for (let i=0;i<data.length;i+=held.length) data.set(held,i);
  if (source!=='trace') {
    let seed=12345;
    for (let i=data.length-1;i>0;i--) {
      seed=(Math.imul(seed,1664525)+1013904223)>>>0;
      const j=seed%(i+1);
      [data[i],data[j]]=[data[j],data[i]];
    }
  }
  function time(select) {
    let hits=0;
    const before=process.threadCpuUsage();
    for (let i=0;i<data.length;i++) hits+=select(i,data[i]);
    const {user,system}=process.threadCpuUsage(before);
    assert.equal(hits,data.length);
    assert.equal(seen.value,(data.length-1)^data.at(-1));
    return (user+system)*1000/data.length;
  }
  const a=[],b=[],delta=[];
  for (let i=-8;i<20;i++) {
    let x,y;
    if (i%2) { x=time(direct); y=time(window); }
    else { y=time(window); x=time(direct); }
    if (i>=0) { a.push(x); b.push(y); delta.push(x-y); }
  }
  function median(values) {
    values.sort((a,b)=>a-b);
    return (values[9]+values[10])/2;
  }
  Object.assign(result,{callsPerRound:data.length,directNs:median(a),windowNs:median(b),
    savedNs:median(delta),faster:delta.filter(v=>v>0).length});
}
console.log(JSON.stringify(result));
