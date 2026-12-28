// Exercise the same guest entries through the original and specialized routers.
import assert from 'node:assert/strict';
import {load} from './trial_wasm.mjs';

const base=0x9000000, sp=base+256, obj=base+512, node=base+1024, tls=base+2048;
const head=0x41cd10, walk=0x41cd95;
function setup(w) {
  w.initialize_sections();
  w.bind_imports();
  const guest=new DataView(w.memory.buffer,w.guest());
  const data=new Uint8Array(guest.buffer,guest.byteOffset+base,3072);
  const cpu=new Uint8Array(guest.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(guest.buffer,cpu.byteOffset,56);
  const put=(p,v)=>guest.setUint32(p,v,true);
  function init({pc=head,key=1,bits=0,ptr=obj,stack=sp,target=0x30000,found=-1,n=8,cycle=false,bp=0}) {
    w.enter(pc);
    regs.set([0x98765432,ptr,node,0x78901234,stack,bp,tls,0x12345678]);
    regs.fill(1,9,15);
    data.fill(0);
    put(stack,target);
    put(stack+4,key);
    put(stack+20,key);
    put(obj+4,node);
    data.fill(bits,obj-base+8,obj-base+20);
    regs[55]=base;
    put(base+44,base+64);
    put(0xb54440,0);
    put(base+64,tls);
    for (let i=0;i<n;i++) {
      put(node+i*16+4,i===found?key:key+17+i);
      put(node+i*16+8,i+1<n?node+(i+1)*16:cycle?node:0);
    }
  }
  return {w,data,cpu,init,regs};
}

const {hash,w}=await load(process.argv[2]);
const first=setup(w);
const other=process.argv[3]?await load(process.argv[3]):undefined;
const second=other?setup(other.w):first;
const versions=[w.run,other?second.w.run:w.run_prefix],contexts=[first,second];
assert.equal(typeof versions[1],'function');
assert.equal(w.dynamic_base(),second.w.dynamic_base());
if (other) assert.notEqual(hash,other.hash);
let checks=0;
function check(row,budgets) {
  const sides=versions.map((fn,i)=>{
    const {w,init,cpu,data}=contexts[i];
    init(row);
    return budgets.map(b=>[fn(b),w.last(),w.pc(),w.stop_reason(),cpu.slice(),data.slice()]);
  });
  assert.deepEqual(...sides);
  checks++;
}
for(let key=0;key<256;key++) for(const bits of [0,0xff,0x80,0x55]){
  for(let cut=0;cut<=5;cut++) check({key,bits},[cut,7-cut]);
}
for(const key of [0,7,8,95,96,255]) for(const stack of [sp,sp+3])
  for(const ptr of [obj,stack-12,stack-16,0xffff,0xfffffff8])
    for(const target of [0x401001,0x30000,w.dynamic_base()]) check({key,stack,ptr,target},[4,2]);

for (const key of [0,7,17,92,128,255]) for (const found of [-1,0,2,7])
  for(const cycle of [true,false]) for(let cut=0;cut<=30;cut++)
    check({pc:walk,found,key,cycle},[cut,31-cut]);
for(const bp of [0,1,0x80000000]) for(const n of [1,3,16,48])
  check({pc:walk,bp,n},[3*n,8]);

// Validate private hook offsets only for the disassembled paired artifact.
let hooks=0;
if(!other && hash==='7fe43a23f6b1dcdbd193a08e9eb4c0fa2178b6ce13731c1f27c1749511aa16e2') {
  assert.equal(w.guest()+w.capacity(),1080994624);
  const ctrl=new Uint32Array(w.memory.buffer,1080994624,8);
  for(const bits of [0,255]) for(const address of [sp-8,sp-2,sp]) for(const dirty of [0,1]){
    const sides=versions.map(fn=>{
      first.init({bits});
      ctrl.set([address,1,dirty,0,base,first.data.length,0xffffffff,0]);
      let status;
      try {status=fn(4)} catch(e) {
        assert.ok(e instanceof WebAssembly.RuntimeError);
        assert.match(e.message,/unreachable/);
        status='watch';
      }
      assert.equal(status,address===sp?0:'watch');
      if(status===0 && dirty) assert.deepEqual([...ctrl.slice(6)],[sp-(bits?16:8),sp]);
      const result=[status,w.pc(),w.last(),first.cpu.slice(),first.data.slice(),ctrl.slice()];
      ctrl.fill(0);
      return result;
    });
    assert.deepEqual(...sides);
    hooks++;
  }
}
const bench={};
for(const [name,row,budget] of [['absent',{pc:head},4],['set',{pc:head,bits:255},4],
                                ['list8',{pc:walk,n:8},24],['list32',{pc:walk,n:32},96]]) {
  const times=[[],[]],results=[];
  for(let r=-8;r<21;r++) for(const i of r%2?[0,1]:[1,0]) {
    const {init,regs,w,cpu,data}=contexts[i], fn=versions[i];
    init(row);
    const start=performance.now();
    let status=0;
    for(let j=0;j<65536;j++){
      regs[1]=obj;
      regs[2]=node;
      regs[4]=sp;
      regs[5]=0;
      regs[8]=row.pc;
      status|=fn(budget);
    }
    const ms=performance.now()-start;
    assert.equal(status,0);
    if(r>=0) times[i].push(ms);
    if(r===20) results[i]=[cpu.slice(),data.slice(),w.pc(),w.last()];
  }
  assert.deepEqual(...results);
  bench[name]=times.map(t=>+t.sort((a,b)=>a-b)[10].toFixed(5));
}
console.log(JSON.stringify({hash,candidate:other?.hash,checks,hooks,bench}));
