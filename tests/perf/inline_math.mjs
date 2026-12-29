// Compare the public, single-turn JS provider with real translated RETs
// and the six private Wasm operations on another instance of the same engine.
import assert from 'node:assert/strict';
import test from 'node:test';
import {readFileSync} from 'node:fs';
import {fixture,ret,sp,word} from '../../tools/perf/scalar_batch.mjs';

const root=process.env.REOBLIVION_SCALAR_BATCH,build=process.env.REOBLIVION_SCALAR_BUILD;
const options={skip:!root || !build?'run python -m unittest tests.test_inline_math':false};
const dll='d3dx9_27.dll',base=0x11000;
const mul='D3DXMatrixMultiply',vec='D3DXVec4Transform',trans='D3DXMatrixTranspose';
const normal='D3DXVec3TransformNormal',coord='D3DXVec3TransformCoord',norm='D3DXVec3Normalize';
const inverse='D3DXMatrixInverse',rotate='D3DXMatrixRotationYawPitchRoll';
const a=base+32,b=a+96,v=b+96,out=v+80,det=out+80;
const ar=[1,2,3,4, 5,6,7,8, 9,10,11,12, 13,14,15,16];
const br=[0,2,0,0, 3,0,0,0, 0,0,4,1, 0,0,6,2];
const vr=[-0,1.75,-3,1];
const methods=[[mul,out,a,b],[vec,out,v,b],[trans,out,a],[normal,out,v,b],[coord,out,v,b],[norm,out,v]];
const other=[[inverse,out,det,b],[rotate,out,0x3f000000,0xbf100000,0x3f400000]];
const sizes=[64,16,64,12,12,12];

function seed({rt},offset=0) {
  rt.guest.fill(0xcd,base,base+512);
  for(const [p,values] of [[a,ar],[b,br],[v,vr]])
    values.forEach((x,i)=>rt.view.setFloat32(p+offset+4*i,x,true));
}

function snapshot({rt,cpu,w}) {
  const {threads,calls}=rt.stats();
  return {threads,calls,cpu:cpu.slice(),reason:w.stop_reason(),site:w.last(),
    outputs:rt.guest.slice(base,base+512),low:rt.guest.slice(65532,65604),
    tail:rt.guest.slice(-80),stack:rt.guest.slice(sp-96,sp+1024)};
}

test('inline math dispatch matches individual guest imports byte for byte',options,async t=>{
  const setup=await fixture(root,build);
  const old=await setup(false),fast=await setup(true);
  const {rt,regs}=fast,end=rt.guest.length;
  const both=fn=>{fn(old);fn(fast);};
  const prepare=(rows,at=sp)=>both(ctx=>ctx.prepare(rows,at));
  let checks=0;
  function run(n,hits,{total=n,budget=65536,limit=n,error,label=''}={}) {
    const progress={},before=rt.mathCount(),local=rt.inlineMathCount();
    function step(fn) {
      if(error) {assert.throws(fn,error);return;}
      return fn();
    }
    const expected=step(()=>{
      let stop;
      for(let i=0;i<n;i++) stop=old.rt.poll(budget);
      return stop;
    });
    const actual=step(()=>rt.pollBatch(limit,budget,progress));
    const key=label || 'case '+checks;
    assert.deepEqual(actual,expected,key);
    assert.equal(progress.count,n,key);
    assert.equal(rt.mathCount()-before,total,key);
    const diff=rt.inlineMathCount()-local;
    if(hits!==undefined) assert.equal(diff,hits,key);
    else assert.ok(diff>=0 && diff<=total,key);
    assert.deepEqual(snapshot(fast),snapshot(old),key);
    checks++;
    return actual;
  }

  // Default math batching is enabled. The local arithmetic toggle is
  // independent and must never override an explicit mathBatch(false).
  both(ctx=>seed(ctx));
  prepare(methods);
  run(6,0);
  assert.throws(()=>rt.inlineMathBatch(1),TypeError);
  rt.inlineMathBatch(true);
  prepare(methods);
  run(6,6);
  rt.mathBatch(false);
  prepare(methods);
  run(1,0,{limit:6,total:0});
  rt.mathBatch(true);
  run(5,5);
  rt.inlineMathBatch(false);
  prepare([methods[2],methods[5]]);
  run(2,0);
  rt.inlineMathBatch(true);

  // Shift all guest data and the RET stack. Include arbitrary byte-level
  // overlaps in both directions and each edge of the active stdcall frame.
  for(const offset of [0,1,2,3]) for(const [i,[name,,...inputs]] of methods.entries()){
    const args=inputs.map(p=>p+offset),size=sizes[i],stack=sp+offset;
    const first=stack+4,last=stack+12+4*args.length;
    const valid=[65536,end-size,out+offset,first-size,last,args[0],args[0]-1,args[0]+1,args[0]+size-1];
    if(args.length>1) valid.push(args[1],args[1]-1,args[1]+7);
    for(const target of valid){
      both(ctx=>seed(ctx,offset));
      prepare([[name,target,...args]],stack);
      run(1,1,{label:JSON.stringify({name,offset,target})});
      assert.equal(regs[0],target);
      assert.equal(regs[4],last);
    }
    for(const target of [65535,end-size+1,0xfffffff0,first-size+1,last-1]){
      both(ctx=>seed(ctx,offset));
      prepare([[name,target,...args]],stack);
      run(1,0,{label:JSON.stringify({name,offset,target})});
      assert.equal(regs[0],0);
    }
    for(const [k] of args.entries()) for(const bad of [65535,end-(k?64:size)+1,0xfffffff0]){
      both(ctx=>seed(ctx,offset));
      const invalid=args.slice();invalid[k]=bad;
      prepare([[name,out,...invalid]],stack);
      run(1,0);
      assert.equal(regs[0],0);
    }
  }
  // A valid input can end at the very last guest byte. Exercise each
  // operand in isolation, independent of the destination range checks.
  for(const [i,[name,,...inputs]] of methods.entries()){
    for(const k of inputs.keys()){
      const size=k?64:sizes[i],args=inputs.slice();
      both(ctx=>{seed(ctx);ctx.rt.guest.copyWithin(end-size,inputs[k],inputs[k]+size);});
      args[k]=end-size;
      prepare([[name,out,...args]]);
      run(1,1);
    }
  }
  // Both matrices may occupy the same source, even when the output
  // straddles two rows. Avoid observing rounded values through JS here.
  for(const shift of [-15,-4,0,2,16,29]){
    both(ctx=>seed(ctx));
    prepare([[mul,a+shift,a,a]]);
    run(1,1);
  }

  // Raw transpose preserves signaling NaNs, infinities, signed zero and
  // subnormals, including an in-place round trip and partial overlap.
  const special=[0,0x80000000,1,0x807fffff,0x7f7fffff,0x7f800000,0xff800000,
                 0x7fc12345,0x7fa54321,0xffc23456,0xff800016];
  for(let i=0;i<special.length;i++){
    const payload=Array.from({length:16},(_,j)=>special[(i+j)%special.length]);
    both(ctx=>{
      seed(ctx);
      payload.forEach((bits,k)=>ctx.put(a+4*k,bits));
    });
    prepare([[trans,a,a],[trans,a,a],[trans,a+1,a]]);
    run(2,2);
    assert.deepEqual(payload.map((_,j)=>rt.view.getUint32(a+4*j,true)),payload);
    run(1,1);
  }
  // Include a late nonfinite product after three clean matrix rows.
  // A slow-path retry must not read a partially overwritten input.
  for(const bits of special) for(const [name,,...args] of methods){
    if(name===trans) continue;
    both(ctx=>{seed(ctx);ctx.put(name===mul?a+60:v+4,bits);});
    prepare([[name,args[0]+1,...args]]);
    run(1,undefined,{label:name+' '+bits.toString(16)});
  }
  for(const sign of [0,0x80000000]){
    both(ctx=>{
      seed(ctx);
      for(let j=0;j<3;j++) ctx.put(v+4*j,sign);
      for(let j=0;j<4;j++) ctx.put(b+16*j+12,sign);
    });
    prepare([[norm,v,v],[coord,out,v,b]]);
    run(2,undefined);
  }
  both(ctx=>{
    seed(ctx);
    // Equal and opposite large products must cancel before +1.
    for(const [p,f] of [[v,2**90],[v+4,-(2**90)],[v+8,1],[v+12,0],
                        [b,1],[b+16,1],[b+32,1]]) ctx.rt.view.setFloat32(p,f,true);
  });
  prepare([[vec,out,v,b]]);run(1,1);
  assert.equal(rt.view.getFloat32(out,true),1);

  // The inverse and trigonometric algorithms always go through JS.
  // Their results and the local results must be visible to the next call.
  both(ctx=>seed(ctx));
  prepare([...other,[mul,out,out,b],[trans,out,out],[inverse,a,det,out],[norm,v,v]]);
  run(1,0);
  assert.equal(rt.view.getFloat32(det,true),-12);
  run(5,3);
  both(ctx=>{seed(ctx);ctx.rt.guest.fill(0,b,b+64);});
  prepare([other[0]]);run(1,0);
  assert.equal(regs[0],0);

  // Overwrite the next output pointer, not the active frame. Its invalid
  // argument now commits a zero via JS rather than reusing any prefetch.
  both(ctx=>{seed(ctx);ctx.rt.guest.fill(0,v,v+12);});
  prepare([[norm,sp+24,v],methods[3]]);
  run(2,1);
  assert.equal(regs[0],0);
  assert.equal(rt.view.getUint32(sp+24,true),0);
  both(ctx=>seed(ctx));
  prepare([methods[2],['D3DXGetImageInfoFromFileInMemory',a,128,out],methods[0]]);
  assert.equal(run(2,1,{limit:3,total:1}).reason,'unsupported or incomplete D3DX image');
  prepare([methods[0],['InterlockedIncrement',word],other[1],methods[2],
    ['InterlockedExchange',word,37],methods[5]]);
  run(5,2,{limit:6,total:3});
  run(1,1);

  prepare(methods);
  assert.equal(run(1,0,{total:0,budget:1,limit:6}).reason,'budget');
  run(6,6);
  for(const row of [methods[0],methods[2]]){
    prepare([methods[5],row]);
    both(ctx=>ctx.put(sp+20,1));
    run(2,1,{total:1,error:/return PC/});
    both(ctx=>{
      ctx.start(end-8);ctx.put(end-8,ctx.pc(row[0]));ctx.put(end-4,ret);
    });
    run(1,0,{total:0,error:/guest stack/});
  }
  const before=[rt.inlineMathCount(),rt.mathCount()];
  const observed=[];
  both(ctx=>{
    ctx.prepare(methods);
    const events=[];
    assert.equal(ctx.rt.run({limit:6,observe:e=>events.push(e)}).reason,'call-budget');
    assert.deepEqual(events.map(e=>e.symbol),methods.map(([name])=>dll+'!'+name));
    observed.push(events);
  });
  assert.deepEqual(observed[1],observed[0]);
  assert.deepEqual([rt.inlineMathCount(),rt.mathCount()],before);
  t.diagnostic(checks+' paired guest batches, '+rt.inlineMathCount()+' inline / '+rt.mathCount()+' math commits');

  // The fourth attempt traps after a mix of JS and Wasm completions. A
  // suspended child forces the next call to consume exactly 29 turns.
  // Match the archived frame's symbol counts. Order and operands are
  // synthetic, with a JS rotation between the first two inline calls.
  const report='reports/tes4-1.0.228-cb6aa2fb/pan-imports-1920x1080-a7ac99989bec-local.json';
  const {calls,frame}=JSON.parse(readFileSync(report)).reload.soak.at(-1).panPairs[0].first;
  const order=[methods[0],other[1],...methods.slice(1),other[0]],seq=[];
  const count=name=>calls[dll+'!'+name];
  for(let i=0;i<Math.max(...order.map(([name])=>count(name)));i++)
    for(const row of order) if(i<count(row[0])) seq.push(row);
  assert.equal(seq.length,3689);
  async function trapped(local) {
    let remaining;
    const ctx=await setup(local,w=>({...w,run(n){
      if(remaining && --remaining===0) throw Error('guest trap');
      return w.run(n);
    }}));
    ctx.call('CreateThread',0,0,0x475d30,0,4,0);
    if(local) ctx.rt.inlineMathBatch(true);
    seed(ctx);
    const {top}=ctx.prepare(seq,sp+1);
    remaining=4;
    const progress={},states=[];
    function checkpoint(n) {
      if(local){
        assert.equal(ctx.rt.mathCount(),n);
        assert.equal(ctx.rt.inlineMathCount(),seq.slice(0,n).filter(([op])=>op!==rotate && op!==inverse).length);
      }
      states.push(snapshot(ctx));
    }
    if(!local) for(let i=0;i<3;i++) ctx.rt.poll();
    assert.throws(()=>local?ctx.rt.pollBatch(64,65536,progress):ctx.rt.poll(),/guest trap/);
    if(local) assert.equal(progress.count,4);
    checkpoint(3);
    let done=3;
    while(done<seq.length){
      const limit=Math.min(64,seq.length-done,2048-done%2048);
      const n=Math.min(limit,32-done%32);
      if(local) {
        assert.ok(ctx.rt.pollBatch(limit,65536,progress).handled);
        assert.equal(progress.count,n);
      } else for(let i=0;i<n;i++) assert.ok(ctx.rt.poll().handled);
      done+=n;
      checkpoint(done);
    }
    assert.equal(ctx.regs[4],top);
    assert.equal(ctx.regs[8],ret);
    const totals=ctx.rt.stats().calls;
    for(const [name] of order) assert.equal(totals[dll+'!'+name],count(name));
    if(local) t.diagnostic('frame '+frame+' mix: '+ctx.rt.inlineMathCount()+' inline / '+ctx.rt.mathCount()+' math commits');
    return {states,stack:ctx.rt.guest.slice(sp,top)};
  }
  assert.deepEqual(await trapped(true),await trapped(false));

  // Intercept the first D3DX math stub. Later fixed slots must still
  // resolve to the right operations when the base of the mask moves.
  for(const mutableBindings of [false,true]){
    const services=[{dll,mutableBindings,words:name=>name===vec?3:undefined,call:()=>123}];
    const ctx=await setup(true,undefined,{services});
    seed(ctx);
    ctx.rt.inlineMathBatch(true);
    ctx.prepare([methods[1],methods[2],methods[0]]);
    const progress={};
    assert.ok(ctx.rt.pollBatch(3,65536,progress).handled);
    assert.equal(progress.count,1);
    assert.equal(ctx.regs[0],123);
    assert.equal(ctx.rt.inlineMathCount(),0);
    assert.equal(ctx.rt.mathCount(),0);
    assert.ok(ctx.rt.pollBatch(2,65536,progress).handled);
    assert.equal(progress.count,mutableBindings?1:2);
    assert.equal(ctx.rt.mathCount(),mutableBindings?0:2);
    assert.equal(ctx.rt.inlineMathCount(),mutableBindings?0:2);
    if(!mutableBindings) assert.equal(ctx.rt.view.getFloat32(out,true),6);
  }
});
