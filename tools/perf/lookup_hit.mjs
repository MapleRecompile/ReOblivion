// Compare the original run with the experimental run_prefix on identical
// guest memory. Time chains of real RETs, not one JS call per guest entry.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {join} from 'node:path';

const [folder,order='AB']=process.argv.slice(2);
assert.ok(['AB','BA'].includes(order));
const bytes=await readFile(join(folder,'oblivion.wasm'));
const hash=createHash('sha256').update(bytes).digest('hex');
assert.equal(hash,JSON.parse(await readFile(join(folder,'objects.json'))).wasm.sha256);
const {instance:{exports:w}}=await WebAssembly.instantiate(bytes,{});
w.initialize_sections();
w.bind_imports();
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
const put=(a,v)=>guest.setUint32(a,v,true);
const base=0x9000000,sp=base+0x1100,pc=0x6dff70,table=0xae7180;
const local=new Uint8Array(guest.buffer,guest.byteOffset+base,0x1200);
const run={A:w.run,B:w.run_prefix};

function setup({index=2,edx=1,slot=0,requested=0xfedcba98,flag=0,miss=false,
                align=0,address=base+0x400,tableAlias=false}) {
  w.enter(pc);
  const ret=guest.getUint32(regs[4],true);
  const stack=sp+align;
  local.fill(0xa5);
  regs[0]=0x11223344;
  regs[1]=address-0x920-8*index-64*edx;
  regs[2]=0xabcdef01;
  regs[3]=2;
  regs[4]=stack;
  regs[6]=0x12345678;
  regs[7]=0x7fffffff;
  put(address,miss?requested^1:requested);
  guest.setUint16(table+2*slot,index,true);
  put(stack,ret);
  put(stack+4,edx);
  put(stack+8,tableAlias?(stack-4-table)/2:slot);
  put(stack+12,requested);
  put(stack+16,flag);
}

let checks=0;
function check(input,blocks) {
  function path(key,budgets) {
    setup(input);
    return budgets.map(n=>{
      const status=run[key](n);
      assert.equal(status,n>blocks?1:0);
      return [w.pc(),w.last(),w.stop_reason(),w.flags(),cpu.slice(),local.slice()];
    });
  }
  if (blocks===5 || input.index>=8) {
    assert.deepEqual(path('B',[6]),path('A',[6]));
    checks++;
  }
  for (let cut=0;cut<=blocks;cut++) {
    const budgets=[cut,blocks-cut];
    assert.deepEqual(path('B',budgets),path('A',budgets));
    checks+=2;
  }
}
for (let index=0;index<8;index++) for (let align=0;align<4;align++) {
  const args={index,align,address:base+0x400+(align^1),slot:index+3};
  for (const requested of [0,0xff,0x80000001,0xffffffff]) check({...args,requested},5);
  check({...args,edx:0xffffffff,flag:0xffff0000},5);
  check({...args,flag:1},3);
  check({...args,miss:true},2);
  check({...args,index:8},2);
  check({...args,index:0xffff},2);
}
check({tableAlias:true},5);
for (const index of [9,15,16,17,0x7fff,0x8000,0x8001,0x8007,0x8008,0x8009,0xfffe])
  check({index,flag:1},2);
// Overlapping saved registers can change the loaded value or be clobbered
// by the store before POP. Stop at the first side exit or at RET.
for (let delta=-15;delta<=16;delta++) {
  const input={address:sp+delta};
  setup(input);
  assert.equal(w.run(2),0);
  check(input,w.pc()===0x6dffa0?2:guest.getUint8(sp+16)?3:5);
}

const count=65536;
const stack=new Uint32Array(guest.buffer,guest.byteOffset+sp,count*5);
function measure(key,period) {
  w.enter(pc);
  regs[1]=base;
  regs[4]=sp;
  put(base+0x930,0xdeadbeef);
  put(table,0x00080002);
  let budget=0;
  for (let i=0;i<count;i++) {
    const early=period!==0 && i%period===0;
    stack.set([pc,0,+early,0xdeadbeef,0],5*i);
    budget+=early?2:5;
  }
  const start=performance.now();
  const status=run[key](budget);
  const elapsed=performance.now()-start;
  assert.equal(status,0);
  assert.equal(regs[4],sp+count*20);
  assert.equal(w.pc(),pc);
  assert.equal(w.last(),0x6dffc3);
  return elapsed;
}
const results={};
for (const [name,period] of [['equal',0],['fourOfFiveEqual',5],['indexOutOfRange',1]]) {
  const times={A:[],B:[]};
  for (let i=-6;i<21;i++) for (const key of i%2?order:[...order].reverse()) {
    const elapsed=measure(key,period);
    if (i>=0) times[key].push(elapsed);
  }
  results[name]=['A','B'].map(key=>+times[key].sort((a,b)=>a-b)[10].toFixed(6));
}
console.log(JSON.stringify({hash,order,checks,count,results}));
