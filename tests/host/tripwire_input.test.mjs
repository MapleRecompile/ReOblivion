import {test} from 'node:test';
import assert from 'node:assert/strict';
import {scriptState,tripwireWalk} from '../../tools/tripwire_input.mjs';

test('tripwire reads the actual script and its indexed local, not the first variable',()=>{
  const guest=new Uint8Array(4096),view=new DataView(guest.buffer),rt={guest,view};
  const put=(p,v)=>view.setUint32(p,v,true);
  const ref=100,extra=300,events=500,script=600,head=700,item=800;
  assert.equal(scriptState(rt,ref,0x51ac4),null);
  put(ref+0x48,extra);
  guest[extra+4]=0x12;
  put(extra+16,events);
  put(events,script);
  put(script+12,0x51ac4);
  put(events+12,head);
  put(head,item);
  put(head+4,head+8);
  put(head+8,item+32);
  put(item,2);
  put(item+32,1);
  view.setFloat64(item+8,20,true);
  view.setFloat64(item+40,2,true);
  assert.deepEqual(scriptState(rt,ref,0x51ac4),[2,20]);
  assert.throws(()=>scriptState(rt,ref,0x3f279),/wrong trap script/);
  put(script+12,0x6a9cd);
  view.setFloat64(item+8,1,true);
  view.setFloat64(item+40,2.85,true);
  assert.equal(scriptState(rt,ref,0x6a9cd,2),1);
  put(script+12,0x51ac4);
  view.setFloat64(item+40,2.5,true);
  assert.throws(()=>scriptState(rt,ref,0x51ac4),/invalid trap stage/);
  put(head+4,head);
  assert.throws(()=>scriptState(rt,ref,0x51ac4),/invalid trap local/);
  assert.throws(()=>tripwireWalk([[19,0,0,0]]),/path/);
});

test('tutorial 72 can complete after 82, but another message at the same highest stage stays untouched',async()=>{
  const {healthPrompt}=await import('../../tools/health_prompt.mjs');
  const root=0x14000,menu=0x15000,main=0x16000,player=0x17000;
  const fields=new Map([[0xabee6c,0x10000],[0x10000+40,root],[root+0x44,menu],[menu,0xa28384],
    [menu+4,root],[menu+32,1011],[0xad51d4,player],[player+0x5f4,main],[main+12,0x1e723]]);
  const events=[],rt={view:{getUint32:p=>fields.get(p)??0},receiveInput:e=>events.push(e)};
  const state={cg:30,mq:82,stages:[52,72,76,80,82],menus:[1004,1011]};
  function simulate(lateHealth) {
    const log={clicks:[]};
    for (const n of [2500,2515,2520])
      healthPrompt(rt,n,log,state,{main,cursor:[320,298],duration:4500,walk:()=>{},lateHealth});
    return log.clicks;
  }
  assert.deepEqual(simulate(false),[]);
  assert.deepEqual(simulate(true),[[2520,320,298]]);
  state.stages=[52,76,80,82];
  assert.deepEqual(simulate(true),[]);
  assert.equal(events.filter(e=>e.type==='mousedown').length,1);
});

test('a late live crossing continues through the last bend without moving the F5 checkpoint',()=>{
  const player=1000,cell=3000,words=new Map([[0xad51d4,player],[player+0x40,cell],[cell+12,0x380bd]]);
  const refs=[[0x3b526,0x3b525],[0x3b513,0x3b512],[0x51acd,0x51ace],[0x51ac9,0xcd4cc],
    [0x51acb,0x51abf],[0x51acc,0x51abf],[0x51aca,0x51abf]];
  refs.forEach(([id,base],i)=>{
    const node=cell+0x48+i*8,p=5000+i*512;
    words.set(node,p);
    if (i+1<refs.length) words.set(node+4,node+8);
    words.set(p+12,id);
    words.set(p+28,p+256);
    words.set(p+256+12,base);
  });
  const rt={view:{getUint32:p=>words.get(p)??0,getFloat32:()=>0},receiveInput:()=>{}};
  const path=Array.from({length:31},(_,i)=>[i===0?19:i===30?11:236,2085,1654,-292]);
  const approach={eye:{closed:true},reached:Array(29)};
  const state={x:2023,y:1651,z:-292,yaw:1.52,pitch:0.1,main:2000,menus:[1004],cg:30,mq:82};
  const live=tripwireWalk(path,false,true),solo=tripwireWalk(path),early=tripwireWalk(path,false,true);
  assert.equal(tripwireWalk(path,true).duration,4650);
  assert.throws(()=>tripwireWalk(path,true,true),/cannot save/);
  early.present(rt,4458,{...state,x:2040},approach);
  for (const leg of [early,solo,live]) leg.present(rt,4460,state,approach);
  assert.equal(early.duration,4500);
  assert.equal(solo.duration,4500);
  assert.equal(live.duration,5000);
  live.present(rt,4461,state,approach);
  assert.equal(live.record.reached.length,0);
  live.present(rt,4464,{...state,x:2032},approach);
  assert.equal(live.record.reached.at(-1).node,11);
  assert.deepEqual(live.record.keys,[[4461,true],[4464,false]]);
});
