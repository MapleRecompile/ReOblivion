import assert from 'node:assert/strict';
import {test} from 'node:test';
import {breachWalk} from '../../tools/breach_input.mjs';
import {passageCheckpoint} from '../../tools/passage_input.mjs';

test('the breach follows a passive 100 frame gear check and releases W on a prompt',()=>{
  assert.throws(()=>passageCheckpoint(true,false,false,false,undefined,true),/restored gear/);
  const check=passageCheckpoint(true,false,false,false,{restore:true},true);
  assert.equal(check.begin(0),850);
  const walk=breachWalk(),events=[];
  const view=new DataView(new ArrayBuffer(0xb00000));
  view.setUint32(0xad51d4,0x1000,true);
  view.setUint32(0x1040,0x2000,true);
  const rt={view,receiveInput:e=>events.push(e)};
  const state={menus:[1004],yaw:0,pitch:0,x:0,y:3200,z:-830};
  for (let i=0;i<=100;i++) walk.present(rt,i,state);
  assert.deepEqual(events,[]);
  for (let i=101;i<=108;i++) walk.present(rt,i,state);
  assert.equal(events[0].type,'mousemove');
  assert.equal(events[0].dx,785);
  assert.equal(walk.record.down,107);
  walk.present(rt,109,{...state,menus:[1004,1011]});
  assert.deepEqual(events.filter(e=>e.code),[{type:'keydown',code:'KeyW'},{type:'keyup',code:'KeyW'}]);
  assert.equal(walk.record.up,109);
});
