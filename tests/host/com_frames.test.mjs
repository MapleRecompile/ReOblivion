import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestCom} from '../../web/host/com.mjs';
import {dynamicImports} from '../../web/host/modules.mjs';
import {startupHost} from '../../web/host/startup.mjs';

function fixture(mode) {
  const guest=new Uint8Array(0x90000);
  const layout={regions:{callbacks:{startVA:0x50000,endVA:0x90000},imports:{startVA:0x20000,endVA:0x50000}}};
  const com=guestCom(guest,layout);
  com.define('Test','1'.repeat(32),[['Zero',1],['Many',64],
    ['One',2],['Two',3],['Three',4],['Four',5],['Five',6],['Six',7]]);
  com.define('Other','2'.repeat(32),[]);
  const cpu=new Uint32Array(guest.buffer,32,9);
  const w={memory:guest,guest:()=>0,capacity:()=>guest.length,regs:()=>32,cpu_bytes:()=>36,
    module_count:()=>1,module_table:()=>128,stop_reason:()=>2,pc:()=>cpu[8],dynamic_base:()=>0x30000};
  com.put(128,0x400000);
  com.put(132,0x4000);
  const table=dynamicImports(w,layout,[],[com.provider]);
  com.bind(table);
  let bound=0,fallback=0;
  const provider={...com.provider,mutableBindings:mode==='mutable',
    bindFrame:mode==='generic'?undefined:name=>{
      const fn=com.provider.bindFrame(name);
      if (fn) return (...args)=>{ bound++; return fn(...args); };
    },
    call(...args) { fallback++; return com.provider.call(...args); }};
  const pe={name:'Static',dll:'kernel32.dll',stubVA:0x20000};
  const host=startupHost(w,[pe,...table],{services:[provider]});
  const events=[];
  const ptr=com.make('Test',(...params)=>{
    events.push(params);
    if (events.length===1) return {pending:'wait',handle:7,deadline:12};
    return 0xffffffff;
  });
  const other=com.make('Other',()=>0);
  const sp=0x10003,ret=0x401000;
  function arm(index,values=[]) {
    cpu[4]=sp;
    cpu[8]=table[index].stubVA;
    [ret,ptr,...values].forEach((value,i)=>com.put(sp+4*i,value));
  }
  return {cpu,ptr,other,com,host,events,sp,ret,arm,counts:()=>[bound,fallback]};
}

test('fixed COM slots preserve the stdcall frame, retries and mutable interception',()=>{
  function exercise(mode) {
    const {cpu,ptr,other,com,host,events,sp,ret,arm,counts}=fixture(mode);
    const values=Array.from({length:63},(_,i)=>0xffffffff-i);
    arm(4,values);
    const before=cpu.slice();
    const wait=host.handle(5);
    assert.equal(wait.reason,'wait');
    assert.deepEqual(cpu,before);
    assert.deepEqual([...host.completed()],[]);
    const vtable=com.get(ptr);
    com.put(ptr,0);
    assert.equal(host.handle(5).reason,'invalid COM receiver');
    com.put(ptr,vtable);
    com.put(sp+4,other);
    assert.equal(host.handle(5).reason,'invalid COM receiver');
    assert.deepEqual(cpu,before);
    values[62]=77;
    arm(4,values);
    const done=host.handle(5);
    assert.deepEqual([cpu[0],cpu[4],cpu[8]],[0xffffffff,sp+260,ret]);
    assert.equal(events[0][1][62],0xffffffff-62);
    assert.deepEqual(events[1],['Many',values,5,{start:sp,end:sp+260},ptr]);
    arm(3);
    const zero=host.handle(1);
    assert.deepEqual(events[2],['Zero',[],1,{start:sp,end:sp+8},ptr]);
    arm(2);
    assert.equal(host.handle(1).eax,0);
    arm(3);
    assert.equal(host.handle(1).reason,'invalid COM receiver');
    assert.deepEqual(counts(),mode==='fixed'?[6,1]:[0,7]);
    return {events,wait,done,zero,completed:host.completed()};
  }
  const fixed=exercise('fixed');
  assert.deepEqual(exercise('generic'),fixed);
  assert.deepEqual(exercise('mutable'),fixed);
});

test('COM binding cannot bypass host stack validation',()=>{
  const {cpu,com,host,events,sp,arm,counts}=fixture('fixed');
  arm(4);
  cpu[4]=0x90000-259;
  assert.throws(()=>host.handle(),/guest stack/);
  cpu[4]=sp;
  com.put(sp,0);
  assert.throws(()=>host.handle(),/return PC/);
  assert.deepEqual(counts(),[0,0]);
  assert.deepEqual(events,[]);
});

test('short COM frames retain independent argument arrays and reread values after a wait',()=>{
  function exercise(mode) {
    const {arm,host,cpu,events,sp,ret}=fixture(mode);
    for (let n=1;n<=6;n++) {
      const values=Array.from({length:n},(_,i)=>0xffffffff-i);
      arm(4+n,values);
      if (n===1) {
        assert.equal(host.handle().reason,'wait');
        values[0]=0x80000000;
        arm(4+n,values);
      }
      assert.equal(host.handle().eax,0xffffffff);
      assert.deepEqual([cpu[4],cpu[8]],[sp+8+n*4,ret]);
      assert.deepEqual(events[n][1],values);
    }
    assert.deepEqual(events[0][1],[0xffffffff]);
    return events;
  }
  assert.deepEqual(exercise('fixed'),exercise('generic'));
});

test('seven-word COM frames re-read the sixth argument after a blocked call',()=>{
  function retry(mode) {
    const {arm,host,cpu,events,com,sp,ret,counts}=fixture(mode);
    const args=[4,0xffffffff,32,256,800,113];
    arm(10,args);
    const before=cpu.slice();
    assert.equal(host.handle(3).reason,'wait');
    assert.deepEqual(cpu,before);
    assert.equal(host.completed().size,0);
    com.put(sp+28,0x80000000);
    const result=host.handle(3);
    assert.deepEqual([cpu[4],cpu[8]],[sp+32,ret]);
    assert.deepEqual(events[0][1],args);
    assert.deepEqual(events[1][1],[...args.slice(0,5),0x80000000]);
    assert.notEqual(events[0][1],events[1][1]);
    assert.deepEqual(counts(),mode==='fixed'?[2,0]:[0,2]);
    return {events,result,completed:host.completed()};
  }
  const expected=retry('generic');
  assert.deepEqual(retry('fixed'),expected);
  assert.deepEqual(retry('mutable'),expected);
});

test('bound COM frames read exactly their declared words up to the guest memory boundary',()=>{
  for (const n of [3,5,6]) {
    const {arm,host,cpu,events,com,ptr,ret}=fixture('fixed');
    const values=Array.from({length:n},(_,i)=>(0x80000000+i)>>>0);
    const sp=com.guest.length-4*(n+2);
    arm(4+n);
    cpu[4]=sp;
    [ret,ptr,...values].forEach((v,i)=>com.put(sp+i*4,v));
    assert.equal(host.handle(2).reason,'wait');
    assert.equal(cpu[4],sp);
    com.put(com.guest.length-4,0xffffffff);
    assert.equal(host.handle(2).eax,0xffffffff);
    assert.deepEqual(events[0][1],values);
    assert.deepEqual(events[1][1],[...values.slice(0,-1),0xffffffff]);
    assert.equal(cpu[4],com.guest.length);
    assert.equal(cpu[8],ret);
    assert.deepEqual([...host.completed().values()],[1]);
  }
});
