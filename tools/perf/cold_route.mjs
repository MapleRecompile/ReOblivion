// A: original driver. B: identical compiled units with an exact cold tag.
import {readFile} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {join} from 'node:path';
import assert from 'node:assert/strict';

const [dir,report,order='AB']=process.argv.slice(2);
assert.ok(['AB','BA'].includes(order));
const bytes=await readFile(join(dir,'oblivion.wasm'));
const hash=createHash('sha256').update(bytes).digest('hex');
assert.equal(hash,JSON.parse(await readFile(join(dir,'objects.json'))).wasm.sha256);
const {instance:{exports:w}}=await WebAssembly.instantiate(bytes,{});
w.initialize_sections();
w.bind_imports();
const regs=new Uint32Array(w.memory.buffer,w.regs(),9);
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const base=0x9000000,sp=base+1024,count=65536;
const stack=new Uint32Array(w.memory.buffer,w.guest()+sp,count);
const hot=[0x6e2710,0x41fca0,0x818730,0x69d5c0,0x7a3c10];
const chosen=new Set(JSON.parse(await readFile(report)).selection.pcs.map(Number));
assert.ok(hot.every(pc=>chosen.has(pc)));
const calls={A:w.run,B:w.run_prefix};
const getter=[0x41fca0,0x69d5c0],scalar=[0x6e2710,0x818730,0x7a3c10];
const data=new Uint32Array(w.memory.buffer,w.guest()+base,64);
data[15]=0x81234567;
data[20]=0xfedcba98;
function init(pcs,n,target) {
  w.enter(pcs[0]);
  for(let i=0;i<n;i++) stack[i]=pcs[(i+1)%pcs.length];
  if (target!==undefined) stack[n-1]=target;
  regs[4]=sp;
  regs[1]=base;
  regs[0]=0xfedcba98;
}
function compare(fn,pcs,n,target,budgets,invalid=false) {
  init(pcs,n,target);
  if (invalid) regs[1]=w.memory.buffer.byteLength-w.guest();
  return budgets.map(b=>{
    let code;
    try {code=fn(b);}
    catch (e) {
      assert.ok(e instanceof WebAssembly.RuntimeError && /out of bounds/i.test(e.message));
      code='trap';
    }
    return [code,w.pc(),w.last(),w.stop_reason(),cpu.slice(),data.slice(),stack.slice(0,n)];
  });
}
let checks=0;
const results={};
for(const [name,pcs] of Object.entries({scalar,getter,mixed:hot})) {
  for(const [target,reason]of [[0x20000,1],[w.dynamic_base(),2],[0x401001,3],[0xfffffffe,4]]) {
    for(let cut=0;cut<=64;cut++) {
      const args=[pcs,64,target,[cut,64-cut,1]];
      const reference=compare(calls.A,...args);
      assert.deepEqual(compare(calls.B,...args),reference);
      assert.equal(reference[1][1],target|0);
      assert.equal(reference[2][0],reason);
      checks+=3;
    }
  }
  const times={A:[],B:[]};
  for(let i=-12;i<21;i++) for(const tag of i%2?order:[...order].reverse()) {
    init(pcs,count);
    const start=performance.now();
    const code=calls[tag](count);
    const ms=performance.now()-start;
    assert.equal(code,0);
    assert.equal(regs[4],sp+4*count);
    assert.equal(regs[8],pcs[count%pcs.length]);
    if(i>=0) times[tag].push(ms);
  }
  results[name]=['A','B'].map(k=>+times[k].sort((a,b)=>a-b)[10].toFixed(6));
}
for (const pc of getter) {
  const args=[[pc],1,0x20000,[1],true];
  const reference=compare(calls.A,...args);
  assert.deepEqual(compare(calls.B,...args),reference);
  assert.equal(reference[0][0],'trap');
  checks++;
}
console.log(JSON.stringify({hash,order,count,checks,results}));
