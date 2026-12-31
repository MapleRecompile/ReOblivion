import test from 'node:test';
import assert from 'node:assert/strict';
import {prisonAnimation} from '../../web/host/prison_animation.mjs';

const sp=0x11000,obj=0x12000,owner=0x13000,source=0x14000,blend=0x15000,targets=0x16000;
const missing=0xff7fffff;
function fixture() {
  const mem=new Uint32Array(0xc00000/4),f=new Float32Array(mem.buffer);
  const get=p=>mem[p/4],put=(p,v)=>mem[p/4]=v;
  const valid=(p,n)=>p>=65536 && !(p&3) && p+n<=mem.byteLength;
  put(0x9eb4e0,0x3f800000);put(0x9ebfbc,0x3ff00000);
  put(0xa3dae0,missing);put(0xa3a9dc,0x7f7fffff);
  put(0x9eb078,0xc00190);put(0x9eb07c,0xc001a0);
  put(0xa3d8fc,0x724350);put(0xa42444,0x776430);
  put(sp,0x475880);put(sp+4,obj+4);put(sp+24,obj);put(sp+64,0x977a58);
  put(sp+68,0xffffffff);put(sp+72,0x475aa1);f[sp/4+19]=4;
  put(owner,0xa3c828);put(owner+8,72);put(owner+60,blend);put(owner+64,targets);put(owner+68,1);
  put(targets,obj);put(obj,0xa3af90);put(obj+4,2);put(obj+256,2);
  put(blend,0xa3d8b0);put(blend+12,0x10205);put(blend+24,source);f[blend/4+8]=3;
  put(source,0xa423f8);f.set([10,11,12,0,0,2,0],source/4+3);put(source+40,missing);
  const cpu=Uint32Array.of(0,obj+4,0,0,sp,0,obj,owner,0xc00190);
  return {get,put,mem,f,cpu,...prisonAnimation({get,mem,valid})};
}

test('single-source bones use live rotation, separate times and optional translation and scale',()=>{
  const {apply,mem,cpu,get,put,f}=fixture();
  const original=cpu.slice(),m=obj/4+70;
  assert.ok(apply(cpu));
  assert.deepEqual([...f.slice(m,m+13)],[-1,0,0,0,1,0,0,0,-1,10,11,12,1]);
  assert.deepEqual([...f.slice(sp/4+7,sp/4+14)],[10,11,12,0,0,1,0]);
  assert.deepEqual([cpu[0],cpu[4],cpu[8],get(obj+4),f[blend/4+2],f[source/4+2]],[2,sp+8,0x47595a,2,4,3]);
  cpu.set(original);
  assert.equal(apply(cpu),false);
  f[blend/4+8]=5;
  put(owner+8,8);put(source+12,missing);
  f.set([3,0,0,0],source/4+6);
  f[m+12]=2;
  assert.ok(apply(cpu));
  assert.deepEqual([...f.slice(m,m+13)],[1,0,0,0,1,0,0,0,1,10,11,12,2]);
  assert.equal(mem[sp/4+7],missing);
});

test('keyed or ambiguous blends and unsafe calls leave the guest frame and bone intact',()=>{
  const {get,put,mem,cpu,apply}=fixture();
  const before=cpu.slice(),data=mem.slice(sp/4,(targets+4)/4);
  for (const [at,value] of [[sp+72,0],[targets,owner],[obj+4,0],[obj+256,0],[blend+12,0x20001],
    [source+44,owner],[source+32,0],[source+28,missing],[source+40,0],[0xa42444,0],[0x9eb07c,0]]) {
    const saved=get(at);put(at,value);
    assert.equal(apply(cpu),false);
    put(at,saved);
    assert.deepEqual(cpu,before);
    assert.deepEqual(mem.slice(sp/4,(targets+4)/4),data);
  }
});

for (const sparse of [false,true]) test((sparse?'sparse':'dense')+' face deltas preserve stride and the original addition order',()=>{
  const {morph,mem,cpu,put,f}=fixture(),vt=sparse?0xa210c8:0xa210b8;
  cpu.set([obj,obj,vt,0,sp]);
  mem.set([0x5516a0,owner,3,blend],sp/4);
  f[sp/4+4]=0.5;
  mem.set([targets,16,3],owner/4);mem.set([vt,source,3,3],obj/4);
  f.fill(1,targets/4,targets/4+12);
  if (sparse) {
    put(blend,blend+32);put(blend+116,0x7ff050);put(blend+12,source+128);
    f.set([1,2,3,1,2,3,1,2,3, 3,6,9,5,8,11,7,10,13],source/4+32);
    mem.set([2,2,3],source/4);
    assert.equal(morph(cpu,true),false);
    assert.ok(f.slice(targets/4,targets/4+12).every(x=>x===1));
    put(source+8,0);
  } else f.set([2,4,6,4,6,8,6,8,10],source/4);
  put(obj+4,targets);
  assert.equal(morph(cpu,sparse),false);
  put(obj+4,source);
  assert.ok(morph(cpu,sparse));
  assert.deepEqual([...f.slice(targets/4,targets/4+12)],sparse?
    [4,5,6,1,1,1,1,1,4,6,8,1]:[2,3,4,1,3,4,5,1,4,5,6,1]);
  assert.deepEqual([cpu[4],cpu[8]],[sp+20,0x5516a0]);
});

test('neutral vertices preserve raw XYZ bits, padding and the final guest iteration',()=>{
  for (const step of [12,20]) {
    const {mem,cpu,put,neutral,get}=fixture();
    cpu.set([owner,owner,0xa2115c,obj,sp,123,targets,0]);
    put(sp,0x5438ca);put(sp+20,step);
    put(owner,0xa2115c);put(owner+12,targets);
    put(obj+520,blend);put(blend+8,3);
    mem.set([0x7fc00001,2,3,4,5,6,7,8,9],source/4);
    assert.equal(neutral(cpu),false);
    put(owner+12,source);
    assert.ok(neutral(cpu));
    assert.deepEqual([...mem.slice(targets/4,targets/4+3)],[0x7fc00001,2,3]);
    if (step>12) assert.equal(get(targets+12),0);
    assert.deepEqual([...mem.slice((targets+step)/4,(targets+step)/4+3)],[4,5,6]);
    assert.equal(get(targets+step*2),0);
    assert.deepEqual([...cpu],[source+24,blend,3,obj,sp,123,targets+2*step,2,0x5438d7]);
    assert.equal(get(sp),123);
  }
});

test('face weight scans stop at every active value and leave a zero to set FP flags',()=>{
  for (const expression of [false,true]) {
    const {mem,cpu,weights,zeros,put,get}=fixture(),bank=owner+(expression?256:72);
    put(obj,blend);put(blend+156,0x895bd0);put(obj+640,owner);
    put(owner,0xa202e4);put(bank,0xa2059c);put(bank+12,source);
    put(bank+16,expression?16:13);put(0xa205e4,0x542cb0);
    put(sp,expression?0x5516f3:0x5514c3);put(sp+4,0);
    cpu.set([owner,owner,0xa202e4,0,sp,obj,0,0]);
    mem.fill(0,source/4,source/4+16);
    put(source+12,0x3f800000);
    weights(cpu,expression);
    assert.deepEqual([zeros(),cpu[7],get(sp+4)],[2,2,2]);
    put(source+12,0x80000000);
    weights(cpu,expression);
    assert.equal(zeros(),2);
    put(source+12,0);put(blend+156,0);
    weights(cpu,expression);
    assert.equal(zeros(),2);
    put(blend+156,0x895bd0);
    weights(cpu,expression);
    assert.equal(cpu[7],expression?15:12);
  }
});
