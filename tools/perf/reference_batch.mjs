// Exercise real 934459 CALLs, the scalar sidecar and the lookup engine together.
// node tools/perf/reference_batch.mjs <private-host> <lookup-build>
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import {join} from 'node:path';
import {load} from './trial_wasm.mjs';

const [host,dir]=process.argv.slice(2);
const raw=readFileSync(join(host,'scan.wasm'));
const {w,hash}=await load(dir);
w.initialize_sections();
w.bind_imports();
const m=w.memory.buffer,guest=new DataView(m,w.guest(),w.capacity());
const cpu=new Uint8Array(m,w.regs(),w.cpu_bytes()),r=new Uint32Array(m,w.regs(),16);
const put=(p,v)=>guest.setUint32(p,v,true),get=p=>guest.getUint32(p,true);
const iat=0x9eb078,inc=get(iat),dec=get(iat+4),call=0x934459,resume=0x934463;
assert.ok(inc && dec && inc!==dec);
const moduleInfo=new DataView(m,w.module_table(),12);
const charges=[];
const unexpected=()=>assert.fail('unexpected non-reference import');
const s=new WebAssembly.Instance(new WebAssembly.Module(raw),{env:{
  memory:w.memory,run:w.run,scan_pairs:w.scan_pairs,charge:(...args)=>charges.push(args),
  advance:unexpected,constant:unexpected,mathOp:unexpected,
}}).exports;
s.setup(w.guest(),w.capacity(),w.regs(),w.last_address(),w.stop_address(),
  moduleInfo.getUint32(0,true),moduleInfo.getUint32(4,true),inc,dec,0,0,0,0,0,0);
const base=0x20000,array=base+128,obj=i=>base+512+20*i,stack=base+2048;
const data=new Uint8Array(m,w.guest()+base,4096);
const imports=new Uint8Array(m,w.guest()+iat-64,128),original=imports.slice();
const trapAddress=w.memory.buffer.byteLength-w.guest()+4096;
function init({n=1,leadingActive=0,offset=0,bad='',pos=0,direct=false}) {
  w.enter(direct?resume:call);
  data.fill(0xc7);
  imports.set(original);
  const sp=stack+offset,list=array+offset;
  r.set([3,0x44,0x29,base,sp,list,obj(0),pos]);
  r.set([1,0,1,0,0,1,0],9);
  put(base+16,list);put(sp+16,0);put(sp+20,n+1);
  for(let i=0;i<=n;i++){
    put(list+4*i,obj(i));put(obj(i)+4,3);
    guest.setUint8(obj(i)+8,+(i<leadingActive));
  }
  // The initial increment changes the first object's count before scanning.
  switch(bad) {
    case 'release': put(obj(0)+4,0); break;
    case 'zero': put(obj(0)+4,0xffffffff); break;
    case 'wrap': put(obj(1)+4,0xffffffff); break;
    case 'inc': put(iat,w.dynamic_base()); break;
    case 'dec': put(iat+4,w.dynamic_base()); break;
    case 'old': r[6]=trapAddress; break;
    case 'stack': r[4]=trapAddress; break;
    case 'list': put(base+16,trapAddress); break;
    case 'aliasList': put(base+16,sp+12); break;
    case 'aliasSlot': put(base+16,obj(0));put(obj(0)+4,obj(1)-1); break;
    case 'slotStack': put(list+4,sp-8); break;
    case 'slotIat': put(list+4,iat-4); break;
    case 'same': put(list+4,obj(0)); break;
    case 'null': put(list+4,0); break;
    case 'next': put(list+4,trapAddress); break;
    case 'split': put(list+4,obj(1)+2); break;
    case 'afterPair': put(list+8,trapAddress); break;
    case 'trapAfterPair':
      // The unaligned list pointer's high byte aliases the old reference.
      // INC makes the list valid. DEC restores 0xff after EBP has captured
      // the first slot, so the next iteration traps on the second slot.
      r[3]=base+1;r[6]=base+16;
      put(base+17,list);put(base+20,0xff);
      guest.setUint8(base+24,0);
      assert.ok((get(base+17)+8+w.guest())<2**32 && get(base+17)>trapAddress);
      break;
    case 'end': put(sp+20,1); break;
    case 'teb': case '': break;
    default: assert.fail(bad);
  }
}

let checks=0,hits=0,traps=0,misses=0;
function run(on,args,budget,limit) {
  init(args);
  charges.length=0;
  s.scanBatch(on);
  const count=s.scanCount(),stats=Array.from({length:5},(_,i)=>s.stats(i));
  let status;
  const top=w.__stack_pointer?.value;
  try { status=s.burst(budget,limit,1,args.bad==='teb'?0:base+3000); }
  catch(error) {
    if (!(error instanceof WebAssembly.RuntimeError)) throw error;
    status=error.message;
    if(top!==undefined) w.__stack_pointer.value=top;
  }
  const delta=stats.map((v,i)=>Number(s.stats(i)-v));
  const done=s.count(),pairs=Number(s.scanCount()-count);
  assert.equal(delta[0]+delta[1],done);
  assert.ok(done<=limit && (pairs===0 || 2*pairs+1<=done));
  const last=[s.previous(),s.eip(),s.esp()];
  if (typeof status==='number') {
    assert.deepEqual(charges,done?[[done,...last]]:[]);
    assert.equal(status>>>16,done+((status&65535)!==4099));
  }
  return {pairs,state:{status,done,delta,last,charges:charges.slice(),site:w.last(),
    reason:w.stop_reason(),cpu:cpu.slice(),data:data.slice(),imports:imports.slice()}};
}

function compare(args,budget,limit,expected) {
  const label=JSON.stringify({args,budget,limit});
  const a=run(0,args,budget,limit),b=run(1,args,budget,limit);
  assert.equal(a.pairs,0,label);
  assert.equal(b.pairs,expected,label);
  assert.deepEqual(b.state,a.state,label);
  if(typeof a.state.status==='string') traps++;
  checks++;hits+=b.pairs;misses+=+(b.pairs===0);
  return b.state;
}

// Validate the engine export independently of the sidecar's caller guards.
// Each failed preflight must leave the same live call ready for the next try.
const previous=new Uint32Array(m,w.last_address(),1),stop=new Uint32Array(m,w.stop_address(),1);
const snapshot=()=>[cpu.slice(),data.slice(),imports.slice(),w.last(),w.stop_reason()];
let rejected=0;
function refuse(budget=12,pairs=1,add=inc,sub=dec) {
  const before=snapshot();
  assert.equal(w.scan_pairs(budget,pairs,add,sub),0);
  assert.deepEqual(snapshot(),before);
  rejected++;
}
run(0,{},12,1);
assert.deepEqual([w.last(),w.stop_reason(),r[8]],[call,2,resume]);
refuse(8);refuse(12,0);refuse(12,1025);refuse(12,1,dec,inc);
for (const [view,index,value] of [[r,8,call],[previous,0,resume],[stop,0,0]]) {
  const saved=view[index];
  view[index]=value;
  refuse();
  view[index]=saved;
}
for (const p of [iat,iat+4]) {
  const saved=get(p);
  put(p,w.dynamic_base());
  refuse();
  put(p,saved);
}
assert.equal(w.scan_pairs(12,1024,inc,dec),1);
assert.equal(s.scanCount(),0n);
for(const offset of [0,1,2,3]) {
  for(const pos of [0,1]) for(let budget=0;budget<=11;budget++)
    for(let limit=0;limit<=3;limit++)
      compare({offset,pos},budget,limit,+(limit===3 && budget>=9+pos));
  for(const bad of ['release','zero','inc','dec','old','stack','list','aliasList',
                     'aliasSlot','slotStack','slotIat','same','null','next','split','end','teb'])
    compare({offset,bad},10,3,0);
  compare({offset,bad:'wrap'},10,3,1);
  compare({offset,direct:true},10,2,0);
  compare({offset,n:2,bad:'afterPair'},10,5,1);
  // Leave one object beyond the last possible poll to bound the exit path.
  for(let limit=1;limit<=43;limit++)
    compare({offset,n:22},12,limit,(limit-1)>>1);
  for(let leadingActive=0;leadingActive<=20;leadingActive++) {
    const args={offset,n:20,leadingActive,pos:0xffffffff};
    compare(args,10,41,20);
    compare(args,9,41,leadingActive);
  }
}
const trapped=compare({n:2,bad:'trapAfterPair'},12,5,1);
assert.equal(typeof trapped.status,'string');
assert.equal(trapped.done,3);
assert.deepEqual(trapped.last,[call,resume,stack]);
assert.deepEqual(trapped.charges,[]);
const last=compare({n:20},12,41,20);
assert.deepEqual(last.delta,[21,20,0,0,0]);
assert.deepEqual(last.charges,[[41,call,resume,stack]]);
assert.equal(get(obj(0)+4),3);assert.equal(get(obj(20)+4),4);
assert.equal(get(stack-8),resume);assert.equal(get(stack-4),obj(20)+4);
assert.equal(get(stack+16),20);assert.equal(get(stack+24),obj(20));
assert.equal(r[8],resume);
assert.ok(traps && hits && misses);
assert.equal(Number(s.scanCount()),hits);
console.log(JSON.stringify({hash,helper:createHash('sha256').update(raw).digest('hex'),checks,hits,misses,traps,rejected}));
