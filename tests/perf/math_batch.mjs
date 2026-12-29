// Use translated RET chains and the fixed PE thunks. Compare the original
// per-call host against the private batching variant, not two copies of it.
import assert from 'node:assert/strict';
import test from 'node:test';
import {fixture,sp,word,ret} from '../../tools/perf/scalar_batch.mjs';

const root=process.env.REOBLIVION_SCALAR_BATCH,build=process.env.REOBLIVION_SCALAR_BUILD;
const options={skip:!root || !build?'prepare tools.perf.math_batch and set REOBLIVION_SCALAR_BUILD':false};
const dll='d3dx9_27.dll';
const a=0x11003,b=a+96,v=b+80,out=v+48,det=out+88;
const matrix=[0,2,0,0, 3,0,0,0, 0,0,4,1, 0,0,6,2];
const normalize='D3DXVec3Normalize',normal='D3DXVec3TransformNormal',coord='D3DXVec3TransformCoord';
const vec4='D3DXVec4Transform',transpose='D3DXMatrixTranspose',multiply='D3DXMatrixMultiply';
const inverse='D3DXMatrixInverse',rotation='D3DXMatrixRotationYawPitchRoll';
const angle=x=>new Uint32Array(Float32Array.of(x).buffer)[0];
const methods=[
  [multiply,out,a,b],[transpose,out,a],[normalize,out,v],[normal,out,v,b],
  [coord,out,v,b],[inverse,out,det,b],[rotation,out,...[0.31,-0.125,2.1].map(angle)],[vec4,out,v,a]
];

function seed(rt) {
  rt.guest.fill(0xcc,a-32,det+16);
  const write=(p,values)=>values.forEach((x,i)=>rt.view.setFloat32(p+4*i,x,true));
  write(a,[1,0,0,0, 0,1,0,0, 0,0,1,0, 2,3,4,1]);
  write(b,matrix);
  write(v,[2,-1,3,1]);
}

test('batch all eight D3DX math stubs with overlapping inputs, rejected outputs and exact poll accounting',options,async()=>{
  const setup=await fixture(root,build);
  async function scenario(fast) {
    const {rt,cpu,w,regs,put,prepare,pc,start}=await setup(fast);
    const end=rt.guest.length,log=[];
    function run(n,hits=n,{limit=n,budget=65536,fail}={}) {
      let stop;
      const progress={},before=fast && rt.mathCount();
      function execute() {
        if (fast) stop=rt.pollBatch(limit,budget,progress);
        else for(let i=0;i<n;i++) stop=rt.poll(budget);
      }
      if (fail) { assert.throws(execute,fail);stop=fail.source; }
      else execute();
      if (fast) {
        assert.equal(progress.count,n);
        assert.equal(rt.mathCount()-before,hits);
      }
      const {calls,threads}=rt.stats();
      log.push({stop,calls,threads,cpu:cpu.slice(),reason:w.stop_reason(),site:w.last(),
        outputs:rt.guest.slice(a-32,det+16),stack:rt.guest.slice(sp-96,sp+240),
        tail:rt.guest.slice(end-68)});
      return stop;
    }
    for (const [name,,...args] of methods) {
      const size=name===vec4?16:name.startsWith('D3DXVec3')?12:64;
      const stack=sp+3,startFrame=stack+4,endFrame=stack+12+args.length*4;
      for (const target of [out,a,a-1,a+7,b+3,v+1,end-size,startFrame-size,endFrame]) {
        seed(rt);
        prepare([[name,target,...args]],stack);
        run(1);
        assert.equal(regs[0],target,name);
        assert.equal(regs[4],endFrame);
      }
      for (const target of [0,65535,end-size+1,0xfffffff0,startFrame-size+1,endFrame-1]) {
        seed(rt);
        prepare([[name,target,...args]],stack);
        const before=rt.guest.slice(a-32,det+16);
        run(1);
        assert.equal(regs[0],0,name);
        assert.deepEqual(rt.guest.slice(a-32,det+16),before);
      }
    }
    // In-place transpose must preserve the original bits of every word.
    const payload=[0x80000000,1,0xff800000,...Array.from({length:13},(_,i)=>0x7f800001+i)];
    payload.forEach((x,i)=>put(a+i*4,x));
    prepare([[transpose,a,a],[transpose,a,a]]);
    run(2);
    assert.deepEqual(payload.map((_,i)=>rt.view.getUint32(a+i*4,true)),payload);
    seed(rt);
    prepare([[inverse,b,det,b]]);
    run(1);
    assert.equal(rt.view.getFloat32(det,true),-12);
    for (const row of [[inverse,out,det,b],[inverse,out,out+63,a],[inverse,out,sp+1,a],
                       [inverse,out,det,end-63],[multiply,out,0,b],[coord,out,v,end-63],
                       [normal,out,end-11,b],[vec4,out,end-15,b],[normalize,out,65535]]) {
      seed(rt);
      rt.guest.fill(0,b,b+64);
      const before=rt.guest.slice(a-32,det+16);
      prepare([row]);
      run(1);
      assert.equal(regs[0],0);
      assert.deepEqual(rt.guest.slice(a-32,det+16),before);
    }
    // Reject overlap with this frame only. A legitimate earlier write can
    // change the next call's output address before that frame is decoded.
    seed(rt);
    rt.guest.fill(0,v,v+12);
    prepare([[normalize,sp+24,v],[normal,out,v,b]]);
    run(2);
    assert.equal(regs[0],0);
    assert.equal(rt.view.getUint32(sp+24,true),0);
    // A non-math D3DX import in the middle of the 32-slot PC range must
    // surface the original pending event without consuming the next stub.
    prepare([[transpose,out,a],['D3DXGetImageInfoFromFileInMemory',a,128,out],methods[0]]);
    assert.equal(run(2,1,{limit:3}).reason,'unsupported or incomplete D3DX image');
    seed(rt);
    seed(rt);
    prepare([[normalize,v,v],[normal,v,v,b],[coord,v,v,b],[vec4,v,v,a],
      ['InterlockedIncrement',word],[rotation,out,0,0,0],[multiply,out,out,b],
      [inverse,out,det,out],[transpose,out,out],['InterlockedExchange',word,7],[normalize,v,v]]);
    run(10,8,{limit:11});
    run(1);
    prepare(methods);
    if (fast) rt.mathBatch(false);
    run(1,0,{limit:8});
    if (fast) rt.mathBatch(true);
    run(7);
    prepare(methods);
    assert.equal(run(1,0,{limit:8,budget:1}).reason,'budget');
    run(8);
    prepare([[normalize,out,v],[multiply,a,b,a]]);
    put(sp+20,1);
    run(2,1,{fail:/return PC/});
    start(end-8);put(end-8,pc(multiply));put(end-4,ret);
    run(1,0,{fail:/guest stack/});
    prepare(methods);
    const events=[],before=fast && rt.mathCount();
    assert.equal(rt.run({limit:8,observe:e=>events.push(e)}).reason,'call-budget');
    assert.deepEqual(events.map(e=>e.symbol),methods.map(([name])=>dll+'!'+name));
    if (fast) assert.equal(rt.mathCount(),before);
    log.push(events);
    return log;
  }
  assert.deepEqual(await scenario(true),await scenario(false));

  // Counts from frame 51 of pan-imports-1920x1080-a7ac99989bec-local.
  // The operands and ordering are synthetic. A suspended guest thread
  // forces the 32-turn scheduler quantum, including at trap recovery.
  async function frame(fast) {
    let remaining;
    const ctx=await setup(fast,w=>({...w,run(n){
      if (remaining && --remaining===0) throw Error('guest trap');
      return w.run(n);
    }}));
    const {call,rt,prepare,regs,cpu}=ctx;
    call('CreateThread',0,0,0x475d30,0,4,0);
    seed(rt);
    const counts=[1410,750,525,524,403,72,4,1];
    const seq=[];
    for (let i=0;i<counts[0];i++)
      for (let j=0;j<methods.length;j++) if (i<counts[j]) seq.push(methods[j]);
    const {top}=prepare(seq);
    remaining=4;
    const progress={};
    if (!fast) for (let i=0;i<3;i++) rt.poll();
    assert.throws(()=>fast?rt.pollBatch(64,65536,progress):rt.poll(),/guest trap/);
    if (fast) {
      assert.equal(progress.count,4);
      assert.equal(rt.mathCount(),3);
    }
    for (let done=3;done<seq.length;) {
      const n=Math.min(32-done%32,seq.length-done);
      if (fast) {
        assert.ok(rt.pollBatch(Math.min(64,seq.length-done),65536,progress).handled);
        assert.equal(progress.count,n);
        assert.equal(rt.mathCount(),done+n);
      } else for (let i=0;i<n;i++) assert.ok(rt.poll().handled);
      done+=n;
    }
    assert.equal(regs[4],top);
    assert.equal(regs[8],ret);
    const {threads,calls}=rt.stats();
    for (const [i,[name]] of methods.entries()) assert.equal(calls[dll+'!'+name],counts[i]);
    return {threads,calls,cpu:cpu.slice(),outputs:rt.guest.slice(a-32,det+16)};
  }
  assert.deepEqual(await frame(true),await frame(false));

  for (const mutableBindings of [true,false]) {
    const services=[{dll,mutableBindings,words:n=>n===multiply?3:undefined,call:()=>123}];
    const {rt,regs,prepare}=await setup(true,undefined,{services});
    prepare(methods);
    const progress={};
    assert.equal(rt.pollBatch(8,65536,progress).handled,true);
    assert.equal(progress.count,1);
    assert.equal(rt.mathCount(),0);
    assert.equal(regs[0],123);
    if (mutableBindings) {
      assert.ok(rt.pollBatch(7,65536,progress).handled);
      assert.equal(progress.count,1);
      assert.equal(rt.mathCount(),0);
    }
  }
});
