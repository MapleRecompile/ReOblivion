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
  return {get,put,entries,cpu,order:()=>Array.from(mem.slice(list/4,list/4+5)),run:market=>sortConstants(cpu,market)};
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

function rendererFixture() {
  const mem=new Uint32Array(0xc00000/4),bytes=new Uint8Array(mem.buffer);
  const cpu=new Uint32Array(9);
  const put=(p,v)=>mem[p/4]=v,get=p=>mem[p/4];
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  put(0x9eb06c,0xc00160);put(0x9eb074,0xc00180);put(0x9eb0d0,0xc002f0);
  cpu[4]=sp;
  return {cpu,mem,bytes,put,get,...prisonStates({get,mem,valid})};
}

test('texture lookup preserves mip flags and declines incomplete uploads and busy renderers',()=>{
  const {cpu,mem,bytes,put,texture}=rendererFixture();
  const renderer=0x20000,source=0x22000,data=0x23000;
  put(0xae8000,renderer);put(renderer+0x184,0xffffffff);
  put(renderer+0x8b8,manager);put(manager,0xa386b8);
  put(source+0x10c,data);put(data,0xa36160);
  mem.set([0x30000,256,128,4],data/4+20);
  mem.set([0x6d7082,source,sp+30,sp+31,sp+36],sp/4);
  cpu[1]=manager;
  bytes.fill(0xff,sp+20,sp+40);
  assert.equal(texture(cpu),false);
  bytes[source+0x190]=1;
  put(renderer+0x188,1);
  assert.equal(texture(cpu),false);
  put(renderer+0x188,0);put(data+84,250);
  assert.equal(texture(cpu),false);
  assert.equal(bytes[sp+31],255);
  put(data+84,256);
  assert.ok(texture(cpu));
  assert.deepEqual([cpu[0],cpu[4],cpu[8]],[0x30000,sp+20,0x6d7082]);
  assert.deepEqual([bytes[sp+29],bytes[sp+30],bytes[sp+31],bytes[sp+36]],[255,0,1,0]);
  cpu[4]=sp;put(data,0xa36210);
  assert.ok(texture(cpu));
  assert.equal(bytes[sp+31],0);
});

test('shader extra data lookup checks the live sorted list and recreates the guest stack',()=>{
  const obj=0x20000,name=0x21000,entries=0x22000;
  for (const [key,want] of [[1,entries],[128,entries+16],[254,entries+32],[255,0]]) {
    const {cpu,mem,bytes,put,get,constants}=rendererFixture();
    put(manager,0xa5d700);put(obj,0xa3e100);put(obj+16,list);put(obj+20,3);
    put(obj+0x84,0xffffffff);put(0xacee70,name);bytes[name]=key;
    for (const [i,code] of [1,128,254].entries()) {
      const entry=entries+i*16;
      put(list+i*4,entry);put(entry+8,entry+64);bytes[entry+64]=code;
    }
    mem.set([0x6df0fc,0x23456,obj],sp/4);
    cpu.set([0,manager,0,1,sp,5,6,obj]);
    put(obj+0xfc,1);
    assert.equal(constants(cpu),false);
    assert.equal(get(manager+32),0);
    put(obj+0xfc,0);
    assert.ok(constants(cpu));
    assert.deepEqual([cpu[0],cpu[4],cpu[5],cpu[6],cpu[8]],[want,sp-16,0x23456,manager,0x933a22]);
    assert.deepEqual([get(sp-16),get(sp-12),get(sp+4),get(manager+32)],[6,5,0x23401,0x23456]);
  }
});

test('landscape sorting and extra data reads require the market and known callers',()=>{
  for (const site of [0x8b9cc5,0x8bba7c,0x8bab93]) {
    const {put,cpu,run,entries,order}=constants();
    put(sp,site);
    assert.equal(run(false),false);
    assert.deepEqual(order(),entries);
    assert.ok(run(true));
    assert.equal(cpu[8],site);
    const [a,b,c,d,e]=entries;
    assert.deepEqual(order(),[c,e,a,d,b]);
  }
  const obj=0x20000;
  for (const [site,vt] of [[0x8b97ec,0xa3e830],[0x8b98b2,0xa5f540],[0x6df0fc,0xa3aec0]]) {
    const {cpu,mem,put,get,constants}=rendererFixture();
    put(manager,0xa5e160);put(obj,vt);put(0xacee70,0x21000);
    mem.set([site,0x23456,obj],sp/4);
    cpu.set([0,manager,0,1,sp,5,6,obj]);
    assert.equal(constants(cpu,true),false);
    put(obj+0x84,0xffffffff);
    assert.equal(constants(cpu,false),false);
    assert.equal(get(manager+32),0);
    assert.ok(constants(cpu,true));
    assert.deepEqual([cpu[0],cpu[4],cpu[8],get(manager+32)],[0,sp-16,0x933a22,0x23456]);
  }
});
