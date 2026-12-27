import {test} from 'node:test';
import assert from 'node:assert/strict';
import {watchMenu,unavailableMenuWave} from '../../tools/menu_input.mjs';

function guest(initial=4) {
  const memory=new WebAssembly.Memory({initial});
  return {memory,guest:()=>0,capacity:()=>memory.buffer.byteLength,regs:()=>16};
}

test('watching a click preserves the block budget, status and exact owner binding',()=>{
  const w=guest(),mem=new Uint32Array(w.memory.buffer);
  const owner=0x20000,sp=0x30000;
  mem[5]=owner;
  mem[8]=sp;
  mem[(owner+32)/4]=1044;
  mem[(owner+56)/4]=0x28000;
  mem.set([0x575ac0,5,0x28000],sp/4);
  const steps=[];
  w.pc=()=>steps.length===1?0x5a8050:0x5a80ed;
  w.run=n=>{steps.push(n);return steps.length===4?2:0;};
  const watch=watchMenu(w);
  watch.driver.run(90);
  watch.enable(true);
  assert.equal(watch.driver.run(2),0);
  assert.equal(watch.driver.run(5),2);
  assert.deepEqual(steps,[90,1,1,1]);
  assert.deepEqual(watch.events,[{pc:0x5a8050,caller:0x575ac0,menu:1044,id:5,bound:true}]);
  steps.length=1;
  mem[(owner+56)/4]=0;
  watch.driver.run(1);
  assert.equal(watch.events[1].bound,false);
});

test('wave diagnostic only declines known menu requests from the observed call site',()=>{
  const w=guest(),view=new DataView(w.memory.buffer);
  const probe=unavailableMenuWave(w);
  const call=(name,flags=65536,caller=0x691ba5)=>{
    view.setUint32(0x11000,caller,true);
    new Uint8Array(w.memory.buffer,0x12000).set(new TextEncoder().encode(name+'\0'));
    return probe.provider.call('mmioOpenA',[0x12000,0x13000,flags],1,{start:0x11000,end:0x11010});
  };
  const prefix='data/sound/fx/ui/menu/',ok=prefix+'ui_menu_ok.wav';
  assert.deepEqual(call(ok),{eax:0});
  assert.deepEqual(call(prefix+'focus/ui_menu_focus_01.wav'),{eax:0});
  assert.deepEqual(call(prefix+'ui_menu_cancel.wav'),{eax:0});
  for (const r of [call(ok,0),call(ok,65536,0x400000),call(prefix+'../ui_menu_ok.wav'),call('other.wav')])
    assert.ok(r.pending);
  assert.equal(probe.opens,3);
  const torch='data/sound/fx/ambient/fire_torchmounted_lp/amb_torchmounted_lp_01.wav';
  assert.ok(call(torch).pending);
  const log=probe.declineWorldFX();
  for (const denied of [call(torch,0),call(torch,65536,0x400000),call('data/sound/fx/../x.wav'),
    call('data/music/a.wav'),call(torch+'.bak')]) assert.ok(denied.pending);
  assert.deepEqual(call(torch.toUpperCase()),{eax:0});
  assert.deepEqual(log,[torch]);
  for (let i=1;i<128;i++) assert.deepEqual(call(torch),{eax:0});
  assert.match(call(torch).pending,/limit/);
  assert.equal(log.length,128);
  assert.equal(probe.opens,3);
});

test('New Game requires the matching dialog, tile, ordered replies and native caller',async()=>{
  const {newGameRoute}=await import('../../tools/new_game_input.mjs');
  function exercise(fault) {
    const w=guest(176),mem=new DataView(w.memory.buffer),sp=0x30000,owner=0x20000;
    const put=(p,v)=>mem.setUint32(p,v,true);
    let pc;
    w.pc=()=>pc;
    w.run=()=>0;
    put(w.regs()+4,owner);
    put(w.regs()+16,sp);
    const route=newGameRoute(w,{startVA:0x10000,endVA:0x30000});
    assert.throws(()=>route.continueRun({noWorldFX:true}),/not confirmed/);
    route.present({receiveInput(){}},6,19);
    for (const id of [5,4]) {
      put(sp,0x575ac0);
      put(owner+32,1044);
      put(owner+48,0x22000);
      put(sp+4,3);
      put(sp+8,0x22000);
      pc=0x5a8050;
      route.driver.run(1);
      put(owner,0xa2952c);
      put(owner+32,1001);
      put(owner+0x5c,fault==='callback'?0:0x5a7940);
      put(owner+0x60,1);
      put(owner+36+4*id,0x24000);
      put(sp+4,id);
      put(sp+8,fault==='tile'?0x23000:0x24000);
      pc=0x5ae470;
      route.driver.run(1);
      pc=0x5a7947;
      put(w.regs(),fault==='reply'?1:id-3);
      route.driver.run(1);
    }
    pc=0x51e6e0;
    put(sp,fault==='caller'?0:0x5a7a1c);
    put(sp+4,1);
    put(0xae144b,1);
    put(0xad51d4,0x18000);
    put(0x187f4,fault==='flag'?0:1);
    route.driver.run(1);
    route.continueRun({noWorldFX:true});
    assert.deepEqual(route.result.worldFXUnavailable,[]);
    return route.result;
  }
  for (const fault of ['callback','tile']) assert.throws(()=>exercise(fault),/unexpected message click/);
  assert.equal(exercise().entry,0x51e6e0);
  for (const fault of ['reply','caller','flag']) assert.throws(()=>exercise(fault),/unexpected New Game transition/);
});

test('filtered callback tracking tolerates alias PCs and preserves the remaining budget',()=>{
  const w=guest(),pcs=[0x40ab34,0x402222,0x401234,0x402234,0x411234,0x601234];
  let i=0,left;
  w.pc=()=>pcs[i];
  w.watch_filter=()=>0x10000;
  const flags=new Uint8Array(w.memory.buffer,w.watch_filter(),4096);
  w.watch_left=()=>left;
  w.run_watched=n=>{
    do { i++; n--; } while (n && !flags[pcs[i]&4095]);
    left=n;
    return 0;
  };
  const visited=[];
  const watch=watchMenu(w,pc=>{visited.push(pc);return pc===0x411234;},[0x411234]);
  watch.enable(true);
  assert.equal(watch.driver.run(3),0);
  assert.equal(i,3);
  assert.equal(watch.driver.run(2),0);
  assert.equal(i,4);
  assert.equal(left,1);
  assert.deepEqual(visited,[pcs[0],pcs[2],pcs[3],pcs[4]]);
});
