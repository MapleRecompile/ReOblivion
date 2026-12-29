// Exercise the real x86 RET, window procedure, COM table and stdcall frames.
// The only simulated device is the display beneath the D3D9 provider.
import assert from 'node:assert/strict';
import test from 'node:test';
import {fixture,ret,sp} from '../../tools/perf/scalar_batch.mjs';

const root=process.env.REOBLIVION_SCALAR_BATCH;
const build=process.env.REOBLIVION_SCALAR_BUILD;
const options={skip:!root || !build?'prepare tools.perf.constant_batch and set REOBLIVION_SCALAR_BUILD':false};
const p=0x11000,out=0x12000,src=0x13001,dst=0x15003;
const invalid=0x8876086c,lost=0x88760868;
const slotName='IDirect3DDevice9#94.SetVertexShaderConstantF';
const words=[0x7f800031,0xff800011,0x80000000,0x00000001,0x7f800000,0xff800000,0,0xffffffff];

function createWindow({rt,put,prepare,regs,call}) {
  const title=p+80;
  rt.guest.set(Buffer.from('Window\0'),title);
  const icon=call('LoadIconA',0x400000,101),brush=call('GetStockObject',4);
  [0,0x405b00,0,0,0x400000,icon,0,brush,0,title].forEach((v,i)=>put(p+4*i,v));
  assert.equal(call('RegisterClassA',p),0xc000);
  // Unlike the synthetic RET chains, the game's callbacks require the TEB stack.
  const top=rt.view.getUint32(rt.locals.teb(1)+4,true);
  prepare([['CreateWindowExA',0,title,title,0x10ca0000,0,0,646,504,0,0,0x400000,0]],top-1024);
  for (let i=0;i<32;i++) {
    const event=rt.step(65536);
    assert.ok(event.handled);
    if (regs[8]===ret) {
      assert.equal(event.symbol,'user32.dll!CreateWindowExA');
      assert.ok(event.eax);
      return event.eax;
    }
  }
  assert.fail('window callbacks did not complete');
}

function deviceFixture(ctx,{readOnly=true,locked=false}={}) {
  const {rt,put,start,regs,call}=ctx;
  const get=q=>rt.view.getUint32(q,true);
  const hwnd=createWindow(ctx);
  const display={offline:false,presents:0,resize:()=>0,clear:()=>0,close(){},
    lost:()=>display.offline,present(){this.presents++;return 0;}};
  if (locked) Object.defineProperty(display,'lost',{configurable:false,writable:false});
  rt.attachDisplay(display,{constantReadOnly:readOnly});
  rt.guest.set(Buffer.from('d3d9.dll\0Direct3DCreate9\0'),p);
  const create=call('GetProcAddress',call('LoadLibraryA',p),p+9);
  function stack(seq,at=sp) {
    start(at);
    for (const [pc,...args] of seq) {
      assert.ok(pc);
      for (const v of [pc,ret,...args]) {put(at,v);at+=4;}
    }
    return at;
  }
  function invoke(row) {
    const end=stack([row]);
    const ev=rt.step();
    assert.equal(ev.handled,true,ev.reason);
    assert.equal(regs[4],end);
    assert.equal(regs[8],ret);
    return regs[0];
  }
  const owner=invoke([create,32]);
  [640,480,22,1,0,0,1,hwnd,0,1,75,0,0,1].forEach((v,i)=>put(p+4*i,v));
  assert.equal(invoke([get(get(owner)+16*4),owner,0,1,hwnd,0x54,p,out]),0);
  const device=get(out),table=get(device);
  const dev=(slot,...args)=>[get(table+4*slot),device,...args];
  const issue=(slot,...args)=>assert.equal(invoke(dev(slot,...args)),0);
  return {display,device,table,get,dev,stack,issue};
}

function program({rt,put},{display,issue,get}) {
  display.createBuffer=()=>({upload(){},destroy(){}});
  display.shaders={prepare:()=>({result:{reflection:{samplers:[]}}})};
  for (const [slot,token] of [[91,0xfffe0200],[106,0xffff0200]]) {
    put(p,token);put(p+4,0xffff);
    issue(slot,p,out);issue(slot+1,get(out));
  }
  rt.guest.set([0,0,0,0,2,0,0,0, 0,0,12,0,1,0,5,0, 255,0,0,0,17,0,0,0],p);
  issue(86,p,out);issue(87,get(out));
  issue(26,80,520,0,0,out,0);issue(100,0,get(out),0,20);
  issue(27,8,0,101,1,out,0);issue(104,get(out));
  issue(41);
}

test('compare scalar polling and constant batches through the guest window, dynamic COM and display',options,async()=>{
  const setup=await fixture(root,build);
  async function scenario(fast) {
    const ctx=await setup(fast);
    const {rt,regs,put,cpu,w,pc}=ctx;
    const deviceState=deviceFixture(ctx);
    const {display,device,table,get,dev,stack,issue}=deviceState;
    const vs=dev(94,0,src,1),ps=dev(109,0,src,1),id=[pc('GetCurrentThreadId')];
    const log=[];
    function compare(n,hits,{limit=n,budget=65536,fail}={}) {
      const before=fast && rt.constantCount(),progress={};
      let stop;
      const run=()=>{
        if (fast) stop=rt.pollBatch(limit,budget,progress);
        else for (let i=0;i<n;i++) stop=rt.poll(budget);
      };
      if (fail) { assert.throws(run,fail);stop=fail.source; }
      else run();
      if (fast) {
        assert.equal(progress.count,n);
        assert.equal(rt.constantCount()-before,hits);
      }
      const {calls,threads,com}=rt.stats();
      log.push({stop,calls,threads,com,cpu:cpu.slice(),site:w.last(),reason:w.stop_reason(),
        stack:rt.guest.slice(sp-32,sp+1024),source:rt.guest.slice(src-1,src+96)});
      return stop;
    }
    function bank(slot,count) {
      rt.guest.fill(0x55,dst-1,dst+16*count+1);
      issue(slot,0,dst,count);
      assert.equal(rt.guest[dst-1],0x55);
      assert.equal(rt.guest[dst+16*count],0x55);
      log.push(rt.guest.slice(dst,dst+16*count));
    }
    for (let i=0;i<24;i++) put(src+4*i,words[i%8]);
    // The same unaligned source is read twice with a guest write in between.
    const inc=[pc('InterlockedIncrement'),src+3];
    const first=rt.guest.slice(src,src+16);
    stack([vs,inc,ps,id,dev(94,252,src,4),dev(109,219,src,5)],sp+3);
    compare(6,4);
    assert.equal(regs[0],0);
    const second=rt.guest.slice(src,src+16);
    assert.notDeepEqual(first,second);
    rt.guest.fill(0,src,src+96);
    bank(95,256);
    assert.deepEqual(log.at(-1).slice(0,16),first);
    bank(110,224);
    assert.deepEqual(log.at(-1).slice(0,16),second);

    // Error HRESULTs commit; invalid receivers stay pending with the same frame.
    for (const row of [dev(94,256,src,1),dev(109,223,src,2),dev(94,0,src,0),
                       dev(109,0,0xfffffff0,1),dev(94,0,device,1),
                       dev(109,0,sp+4-15,1),dev(94,0,sp+23,1)]) {
      stack([row,id]);
      compare(1,1);
      assert.equal(regs[0],invalid);
    }
    display.offline=true;
    stack([vs,ps]);compare(2,2);
    assert.equal(regs[0],lost);
    display.offline=false;
    bank(95,256);bank(110,224);
    stack([id,ps,vs]);
    put(device,table+4);
    assert.equal(compare(2,0,{limit:3}).reason,'invalid COM receiver');
    put(device,table);
    compare(2,2);
    stack([vs,ps]);
    put(sp+28,1);
    compare(2,1,{fail:/return PC/});
    // A valid RET target alone is insufficient if the entire stdcall
    // frame would cross the guest boundary. No write can be charged.
    ctx.start(rt.guest.length-8);
    put(regs[4],vs[0]);put(regs[4]+4,ret);
    compare(1,0,{limit:2,fail:/guest stack/});
    stack([vs,ps]);
    assert.equal(compare(1,0,{limit:2,budget:1}).reason,'budget');
    compare(2,2);
    stack([vs,ps]);
    if (fast) rt.constantBatch(false);
    compare(1,0,{limit:2});
    if (fast) rt.constantBatch(true);
    compare(1,1);

    const before=fast && rt.constantCount(),events=[];
    stack([ps,vs]);
    assert.equal(rt.poll().handled,true);
    assert.equal(rt.step().symbol,'@com!'+slotName);
    stack([vs,ps]);
    assert.equal(rt.run({limit:2,observe:e=>events.push(e)}).reason,'call-budget');
    assert.equal(events[0].symbol,'@com!'+slotName);
    assert.equal(events[1].symbol,'@com!IDirect3DDevice9#109.SetPixelShaderConstantF');
    log.push(events);
    if (fast) assert.equal(rt.constantCount(),before);

    // Remove the device, save the old stub, and retry against the stale receiver.
    stack([dev(2),vs,id]);
    compare(1,0,{limit:3});
    assert.equal(get(device),0);
    assert.equal(compare(1,0,{limit:2}).reason,'invalid COM receiver');
    return log;
  }
  assert.deepEqual(await scenario(true),await scenario(false));

  async function draw(fast) {
    const ctx=await setup(fast);
    const {rt,put,regs}=ctx;
    const state=deviceFixture(ctx,{locked:true});
    const {display,dev,stack}=state;
    program(ctx,state);
    const packets=[];
    display.drawProgrammable=packet=>{
      packets.push([packet.constants.vs.F.slice(0,16),packet.constants.ps.F.slice(0,16)]);
      return packets.length===1?{pending:'io',ready:Promise.resolve()}:0;
    };
    words.forEach((v,i)=>put(src+4*i,v));
    const vs=dev(94,0,src,1),ps=dev(109,0,src+16,1);
    stack([vs,ps,dev(82,5,0,0,4,0,2),dev(42),ps,dev(17,0,0,0,0),vs]);
    function batch(n,hits) {
      const progress={};
      let event;
      if (fast) {
        const before=rt.constantCount();
        event=rt.pollBatch(7,65536,progress);
        assert.equal(progress.count,n);
        assert.equal(rt.constantCount()-before,hits);
      } else for (let i=0;i<n;i++) event=rt.poll(65536);
      return event;
    }
    const blocked=batch(3,2);
    assert.equal(blocked.reason,'io');
    await blocked.ready;
    assert.equal(batch(1,0).handled,true);
    assert.equal(batch(1,0).handled,true);
    assert.equal(batch(2,1).handled,true);
    assert.equal(display.presents,1);
    assert.equal(regs[4],sp+24*3+36+12+28);
    assert.equal(packets.length,2);
    assert.deepEqual(packets[0],packets[1]);
    assert.deepEqual(packets[0],[rt.guest.slice(src,src+16),rt.guest.slice(src+16,src+32)]);
    return {packets,calls:rt.stats().calls,cpu:ctx.cpu.slice()};
  }
  assert.deepEqual(await draw(true),await draw(false));

  async function fault(fast) {
    let remaining;
    const ctx=await setup(fast,w=>({...w,run(n){
      if (remaining && --remaining===0) throw Error('guest trap');
      return w.run(n);
    }}));
    const {rt,call,regs}=ctx;
    const {dev,stack}=deviceFixture(ctx);
    call('CreateThread',0,0,0x475d30,0,4,0);
    const end=stack(Array(34).fill(dev(94,0,src,1)));
    remaining=3;
    const progress={};
    if (!fast) { rt.poll();rt.poll(); }
    assert.throws(()=>fast?rt.pollBatch(34,65536,progress):rt.poll(),/guest trap/);
    if (fast) {
      assert.equal(progress.count,3);
      assert.equal(rt.constantCount(),2);
      rt.pollBatch(32,65536,progress);
      assert.equal(progress.count,30);
      assert.equal(rt.constantCount(),32);
    } else for (let i=0;i<30;i++) rt.poll();
    assert.equal(regs[4],end-48);
    const {threads,calls}=rt.stats();
    return {threads,calls,cpu:ctx.cpu.slice()};
  }
  assert.deepEqual(await fault(true),await fault(false));

  // A four-turn main quantum must yield to the original guest child stack,
  // then resume at the first untouched frame, including its saved registers.
  async function switched(fast) {
    let arm=false,child;
    const ctx=await setup(fast,w=>({...w,thread_switch(slot) {
      const result=w.thread_switch(slot);
      if (result && slot===1 && child) arm=true;
      return result;
    },run(n) {
      if (arm && child) {stack(child,sp+0x2000);child=null;}
      return w.run(n);
    }}));
    const {call,rt,regs}=ctx;
    const {dev,stack}=deviceFixture(ctx,{locked:true});
    call('SetThreadPriority',0xfffffffe,-15);
    call('CreateThread',0,0,0x475d30,0,0,0);
    child=Array(35).fill(dev(109,0,src,1));
    const end=stack(Array(8).fill(dev(94,0,src,1)));
    const states=[];
    for (const n of [32,4,3]) {
      if (fast) {
        const before=rt.constantCount(),progress={};
        assert.ok(rt.pollBatch(n===3?3:40,65536,progress).handled);
        assert.equal(progress.count,n);
        assert.equal(rt.constantCount()-before,n);
      } else for (let i=0;i<n;i++) assert.ok(rt.poll().handled);
      const {threads,calls}=rt.stats();
      states.push({threads,calls,cpu:ctx.cpu.slice(),esp:regs[4]});
    }
    assert.equal(regs[4],sp+0x2000+35*24);
    assert.equal(states[1].esp,end-4*24);
    assert.equal(states[2].threads.switches,3);
    return states;
  }
  assert.deepEqual(await switched(true),await switched(false));

  for (const mode of ['untrusted','changed','mutable','intercepted']) {
    const services=mode==='mutable'?[{mutableBindings:true,words:()=>undefined}]:
      mode==='intercepted'?[{dll:'@com',words:n=>n===slotName?4:undefined,call:()=>123}]:[];
    const ctx=await setup(true,undefined,{services});
    const {rt,regs}=ctx;
    const {dev,stack,display}=deviceFixture(ctx,{readOnly:mode!=='untrusted'});
    if (mode==='changed') display.lost=()=>true;
    stack([dev(94,0,src,1),dev(94,0,src,1)]);
    const progress={};
    assert.equal(rt.pollBatch(2,65536,progress).handled,true);
    assert.equal(progress.count,1);
    assert.equal(rt.constantCount(),0);
    assert.equal(regs[0],mode==='intercepted'?123:mode==='changed'?lost:0);
  }
});
