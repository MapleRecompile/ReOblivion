import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonStates} from '../../web/host/prison_states.mjs';

const sp=0x11000,manager=0x12000,desc=0x14000,pass=0x15000,list=0x16000;
function fixture(ret=0x6d8132) {
  const mem=new Uint32Array(0xc00000/4),cpu=new Uint32Array(9);
  const bytes=new Uint8Array(mem.buffer),words=new Uint16Array(mem.buffer);
  const put=(p,v)=>mem[p/4]=v,get=p=>mem[p/4];
  const valid=(p,n)=>p>=65536 && !(p&3) && p<=mem.byteLength-n;
  const {stageState}=prisonStates({mem,get,valid});
  cpu.set([0,manager,0,0,sp,desc,0,desc+12,0x40018c]);
  put(manager,0xa386d0);
  for (const addr of [0xae69d8,0xae71d4,0xae70f8]) put(addr,manager);
  put(0xaced38,8);put(0xaced40,16);
  put(0xa387a0,0x6e03f0);put(0xa387b0,0x6e0080);
  words.fill(65535,0xae7180/2,0xae7180/2+33);
  words[0xae7180/2+1]=0;words[0xae7180/2+4]=2;words[0xae7180/2+24]=7;
  words[0xae71c4/2+2]=4;
  for (let i=0;i<8;i++) {
    put(manager+0x920+64*i,1);
    put(manager+0x930+64*i,1);
  }
  mem.set([ret,0,1,1,0,desc,0,12,13,0x6d823a,0,14,15,16,0x6d723e,0],sp/4);
  return {cpu,put,bytes,words,run:()=>stageState(cpu)};
}

test('unchanged texture and sampler states unwind both loops, a changed sampler re-enters its loop',()=>{
  for (const changed of [false,true]) {
    const {cpu,put,bytes,run}=fixture();
    bytes[desc+46]=bytes[desc+94]=1;
    put(desc+20,8);put(desc+68,1);
    bytes[desc+128]=1;
    put(0xae716c,1);put(desc+108,7);put(manager+0xd20,changed?6:7);
    assert.ok(run());
    assert.deepEqual([cpu[0],cpu[3],cpu[4],cpu[5],cpu[6],cpu[7],cpu[8]],
      changed?[0,13,sp+44,12,0,desc,0x6d823a]:[0,16,sp+64,12,15,14,0x6d723e]);
  }
});

test('changed current state or unknown layout declines without modifying registers',()=>{
  for (const [p,v] of [[sp,0],[sp+12,2],[sp+16,1],[manager,0],[sp+36,0],[sp+56,0]]) {
    const {cpu,put,run}=fixture(),before=cpu.slice();
    put(p,v);
    assert.equal(run(),false);
    assert.deepEqual(cpu,before);
  }
  const {cpu,put,run,bytes}=fixture();
  bytes[desc+46]=1;put(desc+20,3);
  assert.ok(run());
  assert.deepEqual([cpu[4],cpu[8]],[sp+20,0x6d8132]);
});

test('unused texture cleanup retains live bindings and altered defaults',()=>{
  for (const p of [0,manager+0xfa0+60,manager+0x920+64*7,0xa387b0]) {
    const {cpu,put,run}=fixture(0x6d6516);
    put(sp+24,0x6c46da);
    if (p) put(p,9);
    assert.ok(run());
    assert.deepEqual([cpu[4],cpu[8]],p?[sp+20,0x6d6516]:[sp+28,0x6c46da]);
  }
});

test('transform restore checks the active descriptor and skips only identical states',()=>{
  for (const flag of [0,256]) {
    const {cpu,put,bytes,run}=fixture(0x6c4584);
    cpu[7]=pass;put(sp+8,11);put(sp+36,0x6df0b7);
    put(pass,0xa3607c);put(pass+24,1);put(pass+36,list);
    put(list,list+16);put(list+28,desc);
    bytes[desc+51]=1;put(desc+40,flag);
    assert.ok(run());
    assert.deepEqual([cpu[6],cpu[8]],flag?[0,0x6c4584]:[7,0x6c45de]);
  }
});

function constants() {
  const mem=new Uint32Array(0xc00000/4),cpu=new Uint32Array(9);
  const put=(p,v)=>mem[p/4]=v,get=p=>mem[p/4];
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  const {sortConstants}=prisonStates({get,valid,mem});
  put(manager,0xa5d700);put(manager+16,list);put(manager+20,0x50008);put(manager+24,0x10005);
  put(sp,0x859bc4);put(0xb53d1c,1);put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);
  const entries=[0,1,2,3,4].map(i=>desc+i*64);
  entries.forEach((p,i)=>{
    put(list+4*i,p);put(p+4,1+i);put(p+8,i===2 || i===4?1:0);
  });
  cpu[1]=manager;cpu[4]=sp;cpu[8]=0x400190;
  return {get,put,entries,cpu,order:()=>Array.from(mem.slice(list/4,list/4+5)),run:()=>sortConstants(cpu)};
}

test('shader constants swap with the first unflagged slot and preserve all references',()=>{
  const {cpu,get,entries,order,run}=constants();
  const [a,b,c,d,e]=entries;
  assert.ok(run());
  assert.deepEqual(order(),[c,e,a,d,b]);
  assert.deepEqual(entries.map(p=>get(p+4)),[1,2,3,4,5]);
  assert.deepEqual([cpu[4],cpu[8]],[sp+4,0x859bc4]);
});

test('shader map guards finish before any assignment, even on a bad final entry',()=>{
  const {put,get,cpu,run,order}=constants();
  for (const [p,value] of [[manager,0],[manager+24,4],[sp,0x859bc5],[0xb53d1c,0],
      [0xb53d18,1],[0x9eb078,0],[list+16,0],[list+16,list],[desc+260,0],[desc+264,2]]) {
    const saved=get(p);
    put(p,value);
    const before=order();
    assert.equal(run(),false);
    assert.deepEqual(order(),before);
    assert.deepEqual([cpu[4],cpu[8]],[sp,0x400190]);
    put(p,saved);
  }
});
