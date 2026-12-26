import {test} from 'node:test';
import assert from 'node:assert/strict';
import {watchMenu,unavailableMenuWave} from '../../tools/menu_input.mjs';

function guest() {
  const memory=new WebAssembly.Memory({initial:4});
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
});
