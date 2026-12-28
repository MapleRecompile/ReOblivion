// Real translated CALL, lookup and return. Compare traps, partial budgets,
// and stack side effects before alternating the eight-iteration path.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {join} from 'node:path';

const [dir,order='AB']=process.argv.slice(2);
assert.ok(['AB','BA'].includes(order));
const binary=await readFile(join(dir,'oblivion.wasm'));
const hash=createHash('sha256').update(binary).digest('hex');
assert.equal(hash,JSON.parse(await readFile(join(dir,'objects.json'))).wasm.sha256);
const {instance:{exports:w}}=await WebAssembly.instantiate(binary,{});
w.initialize_sections();
w.bind_imports();
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
const base=0x9000000,pc=0x6d8100,end=w.memory.buffer.byteLength-w.guest();
const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
const bytes=new Uint8Array(guest.buffer,guest.byteOffset+base,8192);
const put=(a,v)=>guest.setUint32(a,v,true);
const calls={A:w.run_prefix,B:w.run};
function setup({alt=false,align=0,index=0,miss=false,slot=1,trap=false,alias=false,
                target=0x6dff70,value=0xfedcba98}) {
  w.enter(pc);
  bytes.fill(0);
  const receiver=base+2048,table=base+1024;
  regs[0]=0x87654321;
  regs[3]=slot;
  regs[4]=alias?receiver+0x920+64*slot+32:base+7168+align;
  regs[5]=base;
  regs[7]=base+256;
  put(0xae71d4,receiver);
  put(receiver,table);
  put(table+200,target);
  for(let i=0;i<8;i++) {
    bytes[(alt?0x2c:0x5c)+i]=1;
    put(regs[7]+4*i+(alt?0:0x30),value);
    guest.setUint16(0xae71c4+2*i,i,true);
    guest.setUint16(0xae7180+2*i,index+i,true);
    const address=receiver+0x920+8*i+64*slot;
    if (!trap) put(address,miss?value^1:value);
  }
}
let checks=0,traps=0;
function path(fn,args,budgets) {
  setup(args);
  return budgets.map(n=>{
    let status;
    try {status=fn(n);}
    catch(e) {
      assert.ok(e instanceof WebAssembly.RuntimeError && /out of bounds/i.test(e.message));
      status='trap';
    }
    return [status,w.pc(),w.last(),w.stop_reason(),cpu.slice(),bytes.slice()];
  });
}
function check(args,budgets) {
  const expected=path(calls.B,args,budgets);
  assert.deepEqual(path(calls.A,args,budgets),expected);
  checks+=expected.length;
  traps+=expected.filter(row=>row[0]==='trap').length;
  return expected.at(-1);
}
for (const alt of [false,true]) for (const index of [0,8]) {
  const length=8*((index?6:9)+Number(alt));
  for (const align of [0,1,2,3]) for(let i=0;i<=length;i++) {
    const out=check({alt,index,align,value:[0,1,0x80000000,0xfedcba98][align]},[i,length-i]);
    assert.equal(out[0],0);
    assert.equal(out[1],0x6d813b);
  }
}
for (const target of [0x20000,w.dynamic_base(),0xfffffff0,0x401027]) check({target},[12]);
assert.equal(check({miss:true},[5])[1],0x6dffa0);
check({miss:true},[8]);
assert.equal(check({trap:true,slot:Math.ceil((end-base-2048-0x920)/64)},[8])[0],'trap');
check({alias:true},[8]);
check({alias:true},[7,1]);
for (const alt of [false,true]) for (const offset of [0,1,2,3]) {
  // Fail on the indexed load with both single and
  // partitioned budgets, including the in-region miss fallback.
  const slot=Math.ceil((end-base-2048-0x920)/64)+offset;
  for(const cut of [0,1,2,3])
    assert.equal(check({trap:true,slot,alt},[cut,12-cut])[0],'trap');
}
const counts=Array.from({length:4},(_,i)=>w.caller_count(i));
assert.ok(counts.every(v=>v>0));
const rounds=8192,times={A:[],B:[]};
for(let j=-6;j<21;j++) for(const tag of j%2?order:[...order].reverse()) {
  setup({});
  const run=calls[tag];
  let status=0;
  const start=performance.now();
  for(let i=0;i<rounds;i++) {
    regs[6]=0;regs[7]=base+256;regs[8]=pc;
    status|=run(72);
  }
  const ms=performance.now()-start;
  assert.equal(status,0);
  assert.equal(regs[8],0x6d813b);
  assert.equal(regs[4],base+7168);
  if (j>=0) times[tag].push(ms);
}
const median=arr=>arr.toSorted((a,b)=>a-b)[10];
console.log(JSON.stringify({hash,order,checks,traps,counts,rounds,A:median(times.A),B:median(times.B)}));
