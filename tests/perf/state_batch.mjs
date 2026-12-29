// Compare private batches with unmodified single-call polling. RET and all
// dynamic COM slots execute on independent instances of the same game build.
import assert from 'node:assert/strict';
import test from 'node:test';
import {fixture,ret,sp} from '../../tools/perf/scalar_batch.mjs';
import {deviceFixture,program} from './batch_device.mjs';

const root=process.env.REOBLIVION_SCALAR_BATCH,build=process.env.REOBLIVION_SCALAR_BUILD;
const options={skip:!root || !build?'run python -m unittest tests.test_state_batch':false};
const invalid=0x8876086c,lost=0x88760868,out=0x13000;
const render='IDirect3DDevice9#57.SetRenderState';

test('D3D9 state batches preserve device state, HRESULTs, stops and scheduler accounting',options,async()=>{
  const setup=await fixture(root,build);
  async function scenario(fast) {
    const ctx=await setup(fast);
    const {rt,w,regs,cpu,put,pc}=ctx;
    const state=deviceFixture(ctx,{locked:true});
    const {dev,get,device,display,table,stack}=state;
    const log=[];
    function compare(n,hits=n,{limit=n,budget=65536,error}={}) {
      const progress={},before=fast && rt.stateCount();
      let event;
      function run() {
        if(fast) event=rt.pollBatch(limit,budget,progress);
        else for(let i=0;i<n;i++) event=rt.poll(budget);
      }
      if(error) {
        assert.throws(run,error);
        event=error.source;
      } else run();
      if(fast){
        assert.equal(progress.count,n);
        assert.equal(rt.stateCount()-before,hits);
      }
      const {calls,threads,com,shaders,renderState}=rt.stats();
      log.push({event,calls,threads,com,shaders,renderState,state:rt.drawSnapshot(),
        cpu:cpu.slice(),site:w.last(),reason:w.stop_reason(),stack:rt.guest.slice(sp-24,sp+512)});
      return event;
    }
    const r=dev(57,7,0),s=dev(69,15,8,0x80000000),t=dev(67,7,32,0xffe00001);
    const vs=dev(92,0),ps=dev(107,0),thread=[pc('GetCurrentThreadId')];
    stack([r,s,t]);
    compare(1,0,{limit:3}); // disabled until explicitly selected
    if(fast) {
      assert.equal(rt.stateCount(),0);
      assert.throws(()=>rt.stateBatch(1),TypeError);
      rt.stateBatch(true);
    }
    compare(2);
    // Repeated debug tokens are events. Repeated ordinary values count as
    // writes but must not spuriously invalidate the cached state.
    const end=stack([r,r,thread,s,t,dev(57,165,0),dev(57,165,0),dev(57,165,3),vs,ps],sp+3);
    compare(10,9);
    assert.equal(regs[4],end);
    const {renderState:stats,state:snapshot}=log.at(-1);
    assert.equal(stats.debugTokens,3);
    assert.equal(stats.debugMonitor,true);
    assert.equal(snapshot.render.get(7),0);
    assert.equal(snapshot.sampler.get(15*64+8),0x80000000);
    assert.equal(snapshot.stage.get(7*64+32),0xffe00001);
    for(const row of [dev(57,0xffffffff,1),dev(69,16,1,0),dev(69,0,65,1),
                      dev(67,8,1,2),dev(67,0,65,3),dev(92,device),dev(107,device)]) {
      stack([row]);compare(1);
      assert.equal(regs[0],invalid);
    }
    // Shader changes report a lost device, while other state remains writable.
    display.offline=true;
    for(const [row,hr] of [[dev(57,7,1),0],[dev(69,1,1,2),0],[dev(67,3,1,4),0],[vs,lost],[ps,lost]]) {
      stack([row]);compare(1);
      assert.equal(regs[0],hr);
    }
    display.offline=false;
    stack([thread,r,t]);put(device,table+4);
    assert.equal(compare(2,0,{limit:3}).reason,'invalid COM receiver');
    put(device,table);
    compare(2);

    for(const row of [vs,r,s]){
      // An invalid return or truncated frame cannot charge another call.
      stack([r,row]);put(sp+24,1);
      compare(2,1,{error:/return PC/});
      ctx.start(rt.guest.length-8);
      put(regs[4],row[0]);put(regs[4]+4,ret);
      compare(1,0,{limit:2,error:/guest stack/});
    }
    stack([r,s]);
    assert.equal(compare(1,0,{limit:2,budget:1}).reason,'budget');
    compare(2);
    stack([s,r]);
    if(fast) rt.stateBatch(false);
    compare(1,0,{limit:2});
    if(fast) rt.stateBatch(true);
    compare(1);
    const events=[],before=fast && rt.stateCount();
    stack([s,t,r,ps]);
    assert.equal(rt.poll().handled,true);
    assert.equal(rt.step().handled,true);
    assert.equal(rt.run({limit:2,observe:e=>events.push(e)}).reason,'call-budget');
    assert.deepEqual(events.map(e=>e.symbol),['@com!'+render,'@com!IDirect3DDevice9#107.SetPixelShader']);
    if(fast) assert.equal(rt.stateCount(),before);
    log.push(events);

    // A release ends the batch and invalidates a previously valid receiver.
    stack([s,dev(2),r]);
    compare(2,1,{limit:3});
    assert.equal(get(device),0);
    assert.equal(compare(1,0).reason,'invalid COM receiver');
    return log;
  }
  assert.deepEqual(await scenario(true),await scenario(false));

  async function draw(fast) {
    const ctx=await setup(fast);
    const {rt,cpu,put,regs}=ctx;
    if(fast) rt.stateBatch(true); // attach must update an already armed helper
    const state=deviceFixture(ctx,{locked:true});
    const {issue,get,stack,dev,display}=state;
    program(ctx,state);
    issue(93,out);const vertex=get(out);
    issue(108,out);const pixel=get(out);
    assert.ok(vertex && pixel && vertex!==pixel);
    const packets=[];
    display.drawProgrammable=packet=>{
      packets.push({alpha:packet.alphaTest,vs:packet.constants.vs.F.slice(0,16)});
      return packets.length===1?{pending:'io',ready:Promise.resolve()}:0;
    };
    function batch(n,hits) {
      let event;
      if(fast) {
        const before=rt.stateCount(),progress={};
        event=rt.pollBatch(32,65536,progress);
        assert.equal(progress.count,n);
        assert.equal(rt.stateCount()-before,hits);
      } else for(let i=0;i<n;i++) event=rt.poll(65536);
      return event;
    }
    // Read through the actual getters between unbind and rebind. Pure
    // render state getters are unsupported, so use snapshots for those.
    stack([dev(92,0),dev(107,0),dev(93,out)]);
    assert.equal(batch(3,2).handled,true);
    assert.equal(get(out),0);
    assert.deepEqual(rt.drawSnapshot().programs,{vs:null,ps:null});
    stack([dev(92,pixel),dev(107,vertex),dev(108,out)]);
    assert.equal(batch(3,2).handled,true);
    assert.equal(get(out),0);
    assert.deepEqual(rt.drawSnapshot().programs,{vs:null,ps:null});
    put(out,0x7f800031);
    const draw=dev(82,5,0,0,4,0,2);
    const end=stack([dev(92,0),dev(107,0),dev(92,vertex),dev(107,pixel),
      dev(57,15,1),dev(57,25,5),dev(57,24,0x1ff),dev(94,0,out,1),draw,
      dev(57,24,17),draw,dev(42),dev(69,2,5,1),dev(17,0,0,0,0),dev(57,24,99)]);
    const blocked=batch(9,7);
    assert.equal(blocked.reason,'io');
    await blocked.ready;
    for(const [n,hits] of [[1,0],[2,1],[1,0],[2,1]]) assert.equal(batch(n,hits).handled,true);
    assert.equal(display.presents,1);
    assert.equal(regs[4],end-20);
    assert.equal(rt.drawSnapshot().render.get(24),17);
    assert.deepEqual(packets.map(p=>p.alpha),[{func:5,reference:255},{func:5,reference:255},{func:5,reference:17}]);
    assert.deepEqual(packets[0].vs,rt.guest.slice(out,out+16));
    return {packets,state:rt.drawSnapshot(),calls:rt.stats().calls,cpu:cpu.slice()};
  }
  assert.deepEqual(await draw(true),await draw(false));

  async function fault(fast) {
    let remaining;
    const ctx=await setup(fast,w=>({...w,run(n) {
      if(remaining && --remaining===0) throw Error('guest trap');
      return w.run(n);
    }}));
    const {rt,call,regs,cpu}=ctx;
    const {dev,stack}=deviceFixture(ctx,{locked:true});
    if(fast) rt.stateBatch(true);
    call('CreateThread',0,0,0x475d30,0,4,0);
    const end=stack(Array.from({length:34},(_,i)=>dev(57,24,i)));
    remaining=3;
    const progress={};
    if(!fast) {rt.poll();rt.poll();}
    assert.throws(()=>fast?rt.pollBatch(34,65536,progress):rt.poll(),/guest trap/);
    assert.equal(rt.drawSnapshot().render.get(24),1);
    if(fast) {
      assert.equal(progress.count,3);
      assert.equal(rt.stateCount(),2);
      rt.pollBatch(32,65536,progress);
      assert.equal(progress.count,30);
      assert.equal(rt.stateCount(),32);
    } else for(let i=0;i<30;i++) rt.poll();
    assert.equal(regs[4],end-40);
    assert.equal(rt.drawSnapshot().render.get(24),31);
    const {threads,calls,renderState}=rt.stats();
    return {threads,calls,renderState,cpu:cpu.slice()};
  }
  assert.deepEqual(await fault(true),await fault(false));

  // Suspend a 35-call child between two setter frames. The main thread
  // runs for four calls, then the child resumes on its own guest stack.
  async function switched(fast) {
    let arm=false,child;
    const ctx=await setup(fast,w=>({...w,thread_switch(slot) {
      const result=w.thread_switch(slot);
      if(result && slot===1 && child) arm=true;
      return result;
    },run(n) {
      if(arm && child) {stack(child,sp+0x2000);child=null;}
      return w.run(n);
    }}));
    const {rt,regs,call,cpu}=ctx;
    const {dev,stack}=deviceFixture(ctx,{locked:true});
    if(fast) rt.stateBatch(true);
    call('SetThreadPriority',0xfffffffe,-15);
    call('CreateThread',0,0,0x475d30,0,0,0);
    child=Array.from({length:35},(_,i)=>dev(69,2,8,i));
    const end=stack(Array.from({length:8},(_,i)=>dev(57,24,i)));
    const checkpoints=[];
    for(const n of [32,4,3]) {
      if(fast) {
        const before=rt.stateCount(),progress={};
        assert.ok(rt.pollBatch(n===3?3:40,65536,progress).handled);
        assert.equal(progress.count,n);
        assert.equal(rt.stateCount()-before,n);
      } else for(let i=0;i<n;i++) assert.ok(rt.poll().handled);
      const {threads,calls,renderState}=rt.stats();
      checkpoints.push({threads,calls,renderState,state:rt.drawSnapshot(),cpu:cpu.slice(),esp:regs[4]});
    }
    assert.equal(regs[4],sp+0x2000+35*24);
    assert.equal(checkpoints[1].esp,end-4*20);
    assert.equal(checkpoints[2].threads.switches,3);
    assert.equal(checkpoints[2].state.render.get(24),3);
    assert.equal(checkpoints[2].state.sampler.get(2*64+8),34);
    return checkpoints;
  }
  assert.deepEqual(await switched(true),await switched(false));

  for(const mode of ['untrusted','writable','mutable','intercepted']){
    const services=mode==='mutable'?[{mutableBindings:true,words:()=>undefined}]:
      mode==='intercepted'?[{dll:'@com',words:name=>name===render?3:undefined,call:()=>123}]:[];
    const ctx=await setup(true,undefined,{services});
    const {rt,regs}=ctx;
    const {dev,stack}=deviceFixture(ctx,{readOnly:mode!=='untrusted',locked:mode!=='writable'});
    rt.stateBatch(true);
    stack([dev(57,24,77),dev(69,1,1,2),dev(67,2,1,3)]);
    const progress={};
    assert.equal(rt.pollBatch(3,65536,progress).handled,true);
    assert.equal(progress.count,1,mode);
    assert.equal(rt.stateCount(),0);
    assert.equal(regs[0],mode==='intercepted'?123:0);
    if(mode==='intercepted'){
      assert.equal(rt.drawSnapshot().render.get(24),0);
      assert.equal(rt.pollBatch(2,65536,progress).handled,true);
      assert.equal(progress.count,2);
      assert.equal(rt.stateCount(),2);
    }
  }
});
