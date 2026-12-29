import {test} from 'node:test';
import assert from 'node:assert/strict';
import {startupHost} from '../../web/host/startup.mjs';

function fixture(service,rows,scheduling,{legacy=false,dynamic}={}) {
  const buffer=new ArrayBuffer(0x40000),view=new DataView(buffer);
  const put=(p,n)=>view.setUint32(p,n,true),get=p=>view.getUint32(p,true);
  const w={memory:{buffer},guest:()=>0,capacity:()=>buffer.byteLength,
    cpu_bytes:()=>36,module_count:()=>1,regs:()=>3,module_table:()=>64,stop_address:()=>96};
  if (legacy) {
    delete w.stop_address;
    w.stop_reason=()=>get(96);
    w.pc=()=>get(100);
  }
  if (dynamic!==undefined) w.dynamic_base=()=>dynamic;
  const ret=0x401000,sp=0x18003;
  put(64,0x400000);
  put(68,0x2000);
  put(96,2);
  const host=startupHost(w,rows.map((r,i)=>({dll:'kernel32.dll',stubVA:0x20000+16*i,...r})),{locals:service,scheduling});
  function arm(i,values) {
    put(3+32,0x20000+16*i);
    put(3+16,sp);
    [ret,...values].forEach((x,j)=>put(sp+j*4,x));
  }
  return {arm,host,put,get,ret,sp};
}

for (const mutableBindings of [false,true]) test('ordinary import arrays survive waits and stack rewrites, mutable='+mutableBindings,()=>{
  const seen=[];
  const service={mutableBindings,words:name=>Number(name),
    call(name,args,thread,frame) {
      seen.push({args,thread,frame});
      return seen.length%2?{pending:'wait',handle:9,deadline:100}:0;
    }};
  const {host,arm,get,sp,ret}=fixture(service,Array.from({length:6},(_,n)=>({name:String(n)})));
  for (let i=0;i<=5;i++) {
    const a=Array.from({length:i},(_,j)=>0xffffffff-j),b=a.map(v=>v-10);
    arm(i,a);
    assert.equal(host.handle(7).reason,'wait');
    assert.equal(get(19),sp);
    arm(i,b);
    assert.equal(host.handle(7).eax,0);
    const end=sp+4*(i+1);
    assert.equal(get(19),end);
    assert.equal(get(35),ret);
    assert.notEqual(seen.at(-2).args,seen.at(-1).args);
    assert.deepEqual(seen.slice(-2),[a,b].map(args=>({args,thread:7,frame:{start:sp,end}})));
  }
  assert.deepEqual([...host.completed().values()],[1,1,1,1,1,1]);
});

test('scalar binding must respect stop, address, signature and retry frame before committing',()=>{
  const seen=[];
  const service={words:()=>1,scalar:()=>(thread,arg)=>{
    seen.push([thread,arg]);
    return seen.length===1?{waitFor:9}:arg;
  }};
  const {arm,host,put,get,sp}=fixture(service,[{name:'Retry'},{name:'Bad',stackWords:2}]);
  arm(1,[4]);
  assert.throws(()=>host.handle(),/signature/);
  arm(0,[5]);
  put(96,0);
  assert.throws(()=>host.handle(),/no pending/);
  put(96,2);
  put(35,0x20001);
  assert.throws(()=>host.handle(),/unexpected import/);
  arm(0,[7]);
  assert.equal(host.handle(2).owner,9);
  put(19,0x40000-7);
  assert.throws(()=>host.handle(),/guest stack/);
  arm(0,[8]);
  put(sp,0x402000);
  assert.throws(()=>host.handle(),/return PC/);
  assert.equal(host.completed().size,0);
  arm(0,[0xffffffff]);
  assert.equal(host.handle(2).eax,0xffffffff);
  assert.equal(get(3),0xffffffff);
  assert.deepEqual(seen,[[2,7],[2,0xffffffff]]);
  assert.deepEqual([...host.completed().values()],[1]);
});

test('batch dispatch leaves yielding calls untouched and publishes single calls once',()=>{
  const calls=[],published=[];
  const service={words:()=>1,scalar:name=>(thread,arg)=>{calls.push([name,thread,arg]);return arg;}};
  const schedule={yields:s=>s.endsWith('!Pause'),
    completed(event,yielding,site){published.push([event,yielding,site]);return event;}};
  const {host,arm,put,get,sp,ret}=fixture(service,[{name:'Pause'},{name:'Fast'}],schedule);
  arm(0,[42]);
  assert.equal(host.advance(7,get(35)),undefined);
  assert.equal(get(19),sp);
  assert.equal(host.completed().size,0);
  assert.deepEqual(calls,[]);
  const marker={handled:true};
  assert.equal(host.handle(7,0x401234,marker),marker);
  assert.deepEqual(published,[[marker,true,0x401234]]);
  arm(1,[100]);
  put(96,0);
  assert.equal(host.advance(7,get(35)),undefined);
  put(96,2);
  for(const pc of [0x20011,0x1fff0,0x20020]) assert.equal(host.advance(7,pc),undefined);
  assert.equal(host.advance(7,get(35)),true);
  assert.equal(get(3),100);
  assert.equal(get(19),sp+8);
  assert.equal(get(35),ret);
  assert.deepEqual(calls,[['Pause',7,42],['Fast',7,100]]);
  assert.deepEqual([...host.completed().values()],[1,1]);
  assert.equal(published.length,1);
});

for (const legacy of [false,true]) test('shared import index preserves holes, late slots and PC checks, legacy='+legacy,()=>{
  const calls=[];
  const service={words:()=>1,scalar:name=>name==='Direct'?(thread,x)=>{
    calls.push([name,thread,x]);
    return x;
  }:undefined,call(name,[x],thread){calls.push([name,thread,x]);return x;}};
  const slots=[['Direct',0x20000],['Other',0x20010],['Sparse',0x20030],
    ['Late',0x31000],['Late2',0x31010],['Below',0x1fff0]];
  const {arm,host,put,get,sp,ret}=fixture(service,slots.map(([name,stubVA])=>({name,stubVA})),
    undefined,{legacy,dynamic:0x31000});
  for (const pc of [0x20020,0x31020,0xffffffff,0x2000f,0x31001,0x2003f]) {
    arm(0,[5]);
    put(35,pc);
    put(100,pc);
    assert.throws(()=>host.handle(7),/unexpected import or EIP/);
    assert.equal(get(19),sp);
    assert.equal(get(35),pc);
  }
  assert.deepEqual(calls,[]);
  for (const [name,pc] of slots) {
    arm(0,[pc]);
    put(35,pc);
    if (legacy) {
      put(100,pc+16);
      assert.throws(()=>host.handle(7),/unexpected import or EIP/);
      assert.equal(get(19),sp);
      put(100,pc);
    }
    assert.equal(host.handle(7).eax,pc);
    assert.equal(get(35),ret);
    assert.deepEqual(calls.at(-1),[name,7,pc]);
  }
  assert.equal(calls.length,slots.length);
  assert.deepEqual([...host.completed().values()],slots.map(()=>1));
});
