// Test both selectors against the known set of PCs, including the gaps.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const {wasm,pcs,held,bench,ordered=false}=JSON.parse(readFileSync(0,'utf8'));
const {instance}=await WebAssembly.instantiate(Buffer.from(wasm,'hex'));
const {seen,direct,local,jump}=instance.exports;
const keys=new Set(pcs),lo=Math.min(...keys),hi=Math.max(...keys);
let checks=0;
function check(pc) {
  const hit=keys.has(pc);
  for (const select of [direct,local,jump]) {
    const context=(pc*17+0xbad01234)|0;
    seen.value=0x1234;
    assert.equal(select(context,pc),Number(hit));
    assert.equal(seen.value,hit?context^pc:0x1234);
    checks++;
  }
}
for (let pc=lo-1;pc<=hi+1;pc++) check(pc);
for (const pc of [0,1,0x7fffffff,0x80000000,0xffffffff,lo+0x80000000]) check(pc);
assert.ok(held.length && held.every(pc=>keys.has(pc)));
const result={checks,keys:keys.size,holes:hi-lo+1-keys.size,held:held.length};
if (bench) {
  // Histograms lack ordering. A measured trace must keep every call
  // in order, including duplicates at the boundary of each repetition.
  const repeats=ordered?Math.ceil(240000/held.length):1024;
  const data=new Uint32Array(held.length*repeats);
  for (let i=0;i<data.length;i++) data[i]=held[i%held.length];
  let seed=12345;
  if (!ordered) for (let i=data.length-1;i>0;i--) {
    seed=(Math.imul(seed,1664525)+1013904223)>>>0;
    const j=seed%(i+1);
    [data[i],data[j]]=[data[j],data[i]];
  }
  function time(select) {
    let hits=0;
    const start=process.threadCpuUsage();
    for (let i=0;i<data.length;i++) hits+=select(i,data[i]);
    const {user,system}=process.threadCpuUsage(start);
    assert.equal(hits,data.length);
    assert.equal(seen.value,(data.length-1)^data.at(-1));
    return (user+system)*1000/data.length;
  }
  const a=[],b=[],c=[],delta=[],branch=[];
  for (let i=-8;i<20;i++) {
    let x,y,z;
    if (i%2) { x=time(direct); y=time(local); z=time(jump); }
    else { z=time(jump); y=time(local); x=time(direct); }
    if (i>=0) { a.push(x); b.push(y); c.push(z); delta.push(x-y); branch.push(x-z); }
  }
  function median(values) {
    values.sort((a,b)=>a-b);
    return (values[9]+values[10])/2;
  }
  Object.assign(result,{directNs:median(a),localNs:median(b),savedNs:median(delta),
    faster:delta.filter(v=>v>0).length,jumpNs:median(c),jumpSavedNs:median(branch),jumpFaster:branch.filter(v=>v>0).length});
}
console.log(JSON.stringify(result));
