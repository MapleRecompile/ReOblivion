import {test} from 'node:test';
import assert from 'node:assert/strict';
import {firstChoice,checkDialogue,emperorDialogue} from '../../tools/dialogue_input.mjs';

function topicList(size=8192) {
  const view=new DataView(new ArrayBuffer(size));
  const pane=256,first=1024,second=2048;
  const put=(p,x)=>view.setUint32(p,x,true);
  put(pane+0x3c,2);
  put(pane+0x34,512);
  put(512,544);
  put(520,second);
  put(552,first);
  function option(tile,index) {
    put(tile+16,pane);
    put(tile+24,tile+128);
    const values={0xfa8:101+index,0xfaa:index,0xfac:632+index*48,0xfad:121,0xfc9:2,0xfca:48,0xfcb:351};
    let p=tile+128;
    for (const [key,value] of Object.entries(values)) {
      put(p,Number(key)===0xfcb?0:p+48);
      put(p+8,p+12);
      view.setFloat32(p+16,value,true);
      view.setUint16(p+36,Number(key),true);
      p+=48;
    }
  }
  option(first,0);option(second,1);
  return {view,pane,first,second,put,option};
}

test('topic choice uses display order, validates ownership and detects truncated or cyclic lists',()=>{
  const {view,pane,first,second,put,option}=topicList();
  const read=()=>firstChoice(view,pane);
  assert.deepEqual(read(),{tile:first,id:101,count:2,center:[148,328]});
  put(544,512);
  assert.throws(read,/inconsistent/);
  put(544,0);put(512,0);
  assert.throws(read,/short/);
  put(512,544);put(first+16,0);
  assert.throws(read,/unexpected/);
  put(first+16,pane);option(second,0);
  assert.throws(read,/unexpected/);
  put(pane+0x3c,65);
  assert.throws(read,/count/);
});

test('four distinct prompts must produce new audible replies and return to the quest',()=>{
  const events=[],audio=[];
  for (const [i,count] of [1,2,1,2].entries()) {
    const n=50*i+30;
    events.push({n:n-10,type:'menu',speaker:0x32a18,state:1,topics:2},
      {n,type:'click',id:101,count},{n:n+2,type:'menu',speaker:0x32a18,state:2,topics:1});
    audio.push({n:n+3,type:'play',channels:1,rate:44100,bits:16,volume:-393,
      frames:115200,offset:0,active:98500,peak:22300,loop:false});
  }
  events.push({n:206,type:'closed'});
  const stages=[{cg:17,n:8},{cg:18,n:207},{cg:19,n:245}];
  const party=[{n:250,cg:19,open:false,positions:[null,null,[560]]}];
  const check=()=>checkDialogue(events,stages,party,audio);
  assert.equal(check().replies.length,4);
  // One Present can observe the quest transition ahead of menu removal.
  stages[1].n=205;
  assert.equal(check().guardInside,250);
  stages[1].n=179;
  assert.throws(check,/incomplete/);
  stages[1].n=207;
  for (const patch of [{volume:-10000},{active:0},{offset:115200},{loop:true},{n:208},
                       {offset:-1},{offset:99000},{offset:99000,skippedActive:98500}]) {
    const prior=audio[1];
    audio[1]={...prior,...patch};
    assert.throws(check,/silent/);
    audio[1]=prior;
  }
  const positionOrigin={method:'SetCurrentPosition',returnVA:0x6962ae};
  Object.assign(audio[1],{offset:500,skippedActive:129,skippedPeak:120,positionOrigin});
  const [clip]=check().replies[1].clips;
  assert.deepEqual(clip.positionOrigin,positionOrigin);
  assert.equal(clip.skippedActive,129);
  events[5].speaker=0x32a17;
  assert.throws(check,/unconfirmed/);
  events[5].speaker=0x32a18;
  party[0].open=true;
  assert.throws(check,/incomplete/);
});

test('the last reply can expose a zero-row panel for a frame before the HUD returns',()=>{
  const {view,pane,first,put}=topicList(0xb00000);
  const table=0x11000,root=0x12000,menu=0x13000,actor=0x14000,mgr=0x15000;
  const actions=[],rt={view,guest:new Uint8Array(view.buffer),receiveInput:e=>actions.push(e)};
  put(0xabee6c,table);
  view.setUint16(0xabee72,9,true);
  put(0xae14f0,mgr);put(mgr+0x98,first);
  put(table+32,root);put(root,0xa273ac);put(root+68,menu);
  put(menu,0xa27e34);put(menu+4,root);put(menu+32,1009);
  put(menu+0x60,actor);put(actor+12,0x32a18);put(menu+0x80,1);
  // Menu-owned tiles must lie inside the guest heap.
  const owned=0x20000;
  for (let i=0;i<14;i++) {
    const child=owned+256*i;
    put(menu+40+4*i,child);
    put(child+16,root);
  }
  for (const offset of [0x34,0x3c]) put(owned+offset,get(pane+offset));
  function get(p){return view.getUint32(p,true);}
  put(first+16,owned);put(2048+16,owned);
  function flag(tile,key,value) {
    put(tile+24,tile+64);put(tile+72,tile+76);
    view.setUint16(tile+100,key,true);
    view.setFloat32(tile+80,value,true);
  }
  flag(get(menu+0x3c),0xfa1,2);
  const end=first+128+6*48;
  put(end,end+48);put(end+56,end+60);
  view.setUint16(end+84,0xfdd,true);view.setFloat32(end+64,1,true);
  const flow=emperorDialogue();
  for (let n=10;n<=22;n++) flow.present(rt,n,17,[1009]);
  assert.deepEqual(actions.map(e=>e.type),['mousemove','mousemove','mousedown','mouseup']);
  assert.equal(flow.events.at(-1).type,'click');
  put(menu+0x80,2);flow.present(rt,23,17,[1009]);
  put(owned+0x3c,0);put(owned+0x34,0);put(menu+0x80,1);
  flow.present(rt,24,17,[1009]);
  flow.present(rt,25,17,[]);
  assert.equal(actions.length,4);
  assert.equal(flow.events.at(-1).type,'closed');
});
