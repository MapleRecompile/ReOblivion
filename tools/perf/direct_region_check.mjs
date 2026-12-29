import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {load} from './trial_wasm.mjs';
import {combinedTransformEngine} from './reference_build.mjs';
import {guarded} from './arena_entries.mjs';
import {probe} from './spike_entries.mjs';
import {plan,routeChecks,compare,guestDiff} from './driver_entries.mjs';

const [base,trial]=process.argv.slice(2);
const {added,links,seeds}=JSON.parse(readFileSync(0,'utf8'));
const old=await load(base),fast=await load(trial);
assert.equal(old.hash,combinedTransformEngine);
assert.equal(fast.hash,'2dcf10909a392722dd8c5914e7a7f15124c6add0dea717547dd5917d28b7f955');
const summary={reference:old.hash,trial:fast.hash};
for(const k of ['guest','regs','capacity','cpu_bytes','last_address','stop_address','module_table','dynamic_base'])
  assert.equal(old.w[k](),fast.w[k](),k);

function instance(w) {
  const m=w.memory.buffer;
  const last=new Uint32Array(m,w.last_address(),1),stop=new Uint32Array(m,w.stop_address(),1);
  const guest=Buffer.from(m,w.guest(),w.capacity());
  const cpu=Buffer.from(m,w.regs(),w.cpu_bytes());
  const r=new Uint32Array(m,w.regs(),16);
  const ptr=0x9000000,area=guest.subarray(ptr-4096,ptr+8192);
  const words=new Uint32Array(m,area.byteOffset,area.length/4);
  let n,previous;
  const step=probe(w,budget=>{
    if(previous){last[0]=previous;stop[0]=2;}
    return w.run(budget);
  });
  const low=new Uint8Array(m,w.guest()-64,4160);
  const safe=guarded(low,(pc,k)=>step(pc,k,n));
  const directed=guarded(low,([pc,target,kind,offset],seed)=>{
    w.enter(pc);
    const p=ptr+seed*4,sp=p+4096;
    words.fill(p);
    r.fill(p,0,8);
    r[4]=sp;
    if(pc===0x8b36d8)r[5]=sp;
    if(kind==='stack')guest.writeUInt32LE(target,sp+offset);
    if(kind==='object')guest.writeUInt32LE(target,p+offset);
    let status;
    try {status=w.run(n);}
    catch(e) {
      if(!(e instanceof WebAssembly.RuntimeError)) throw e;
      status=e.message;
    }
    return {status,cpu,area,pc:w.pc(),last:w.last(),stop:w.stop_reason()};
  });
  return {guest,run(pc,k,budget,prior){n=budget;previous=prior;return safe(pc,k);},
          edge(row,k,budget){n=budget;return directed(row,k);}};
}
const a=instance(old.w),b=instance(fast.w);
summary.routes=routeChecks(fast.w,a.run,b.run);
summary.results=[];
for(const [n,pcs] of Object.entries(plan(added,links))) {
  const result=compare(pcs,+n,a.run,b.run);
  summary.results.push(result);
  if(result.mismatches.length) {
    console.log(JSON.stringify(result.mismatches.slice(0,10)));
    throw Error('mismatches '+result.mismatches.length+' budget '+n);
  }
}
const directed={seeds:seeds.length,checks:0,reached:0,miss:0,traps:0,disabled:0};
const reached=[];
for(const edge of seeds) {
  const [pc,t,kind,off]=edge;
  for(const enabled of [0,1]) {
    fast.w.route_select(enabled);
    for(const target of kind==='static'?[t]:[t,0x20000])for(const k of [0,1]) {
      const row=[pc,target,kind,off];
      for(const budget of [1,2]) {
        const x=a.edge(row,k,budget),y=b.edge(row,k,budget);
        const key=[pc.toString(16),t.toString(16),kind,k,enabled,budget].join('/');
        for(const field of ['status','pc','last','stop','changes'])assert.deepEqual(y[field],x[field],key+' '+field);
        for(const field of ['cpu','area'])assert.ok(y[field].equals(x[field]),key+' '+field);
        directed.checks++;
        directed.disabled+=1-enabled;
        if(typeof x.status==='string')directed.traps++;
        if(budget===1 && (x.status!==0 || x.pc!==target))break;
        if(budget===2 && target===t) {
          assert.equal(x.last,t,key);
          directed.reached++;
          if(enabled && !k && x.status===0)reached.push(edge);
        } else if(budget===2) {
          assert.equal(x.status,1,key);
          directed.miss++;
        }
      }
    }
  }
}
assert.equal(fast.w.route_count(),summary.results.reduce((sum,x)=>sum+x.checks,summary.routes)+
             directed.checks-directed.disabled);
assert.deepEqual(guestDiff(a.guest,b.guest),[]);
console.log(JSON.stringify({...summary,directed:{...directed,distinct:reached.length},
                            guestBytes:a.guest.length}));
