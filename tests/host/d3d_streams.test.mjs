import test from 'node:test';
import assert from 'node:assert/strict';
import {indexedDraw} from '../../web/host/d3d_draw.mjs';
import {deviceState} from '../../web/host/d3d_state.mjs';

test('active split streams follow current semantics and bindings without mutating earlier packets',()=>{
  const state=deviceState({},640,480),packets=[],reads=[],uploads=[];
  const target={drawProgrammable(packet){packets.push(packet);return 0;}};
  function binding(slot) {
    const buffer={size:2048,format:101,gpu:{slot},ensure(){uploads.push(slot);return 0;}};
    return {buffer,stride:20,offset:0};
  }
  const slots=[0,1,2,3,4,5,6,7],records=slots.map(binding),index=binding(-1);
  const buffers={binding(slot){reads.push(slot);return slot===-1?index:records[slot];}};
  const inputs=slots.map(usageIndex=>({usage:5,usageIndex})).reverse();
  const elements=slots.map(slot=>[slot,0,2,0,5,slot]);
  // Two different input semantics consume the same slot. Read and upload it once.
  inputs.push({usage:0,usageIndex:0});
  elements.push([7,12,1,0,0,0]);
  const program={elements,vs:{result:{reflection:{inputs}}},ps:{result:{reflection:{samplers:[]}}}};
  const draw=()=>{
    uploads.length=reads.length=0;
    return indexedDraw(target,buffers,null,state,0,true,null,[4,1,0,4,0,2],program);
  };
  assert.equal(draw(),0);
  assert.deepEqual(reads,[...slots,-1]);
  assert.deepEqual(uploads,[0,-1,1,2,3,4,5,6,7]);
  assert.deepEqual(packets[0].streams.map(s=>s.slot),slots);

  // A stale mapping must not survive a same-length reflection/declaration edit.
  inputs[0].usageIndex=4;
  elements[0][0]=3;
  records[3]=binding(33);
  records[3].offset=16;
  records[0].buffer.lock={};
  assert.equal(draw(),0);
  assert.deepEqual(reads,[1,2,3,4,5,6,7,-1]);
  assert.deepEqual(packets[1].streams[2],{slot:3,stride:20,offset:16,vertices:{slot:33}});
  assert.deepEqual(packets[0].streams[3],{slot:3,stride:20,offset:0,vertices:{slot:3}});

  elements[7][5]=4;
  assert.match(draw().pending,/ambiguous/);
  assert.deepEqual(reads,[]);
  elements[7][5]=7;
  inputs[0].usageIndex=8;
  assert.match(draw().pending,/missing/);
  assert.deepEqual(reads,[]);
  inputs.length=0;
  assert.match(draw().pending,/missing/);
  assert.equal(packets.length,2);
});
