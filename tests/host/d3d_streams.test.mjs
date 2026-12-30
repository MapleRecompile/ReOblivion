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

  // A late upload failure must discard the partially prepared packet.
  const last=records[7].buffer;
  last.ensure=()=>0x80004005;
  assert.equal(draw(),0x80004005);
  assert.equal(packets.length,2);
  last.ensure=()=>{last.gpu={slot:77};return 0;};
  assert.equal(draw(),0);
  assert.equal(packets[2].streams.at(-1).vertices,last.gpu);
  assert.deepEqual(packets[1].streams.at(-1).vertices,{slot:7});
  assert.equal(records[3].buffer.gpu.slot,33);

  elements[7][5]=4;
  assert.match(draw().pending,/ambiguous/);
  assert.deepEqual(reads,[]);
  elements[7][5]=7;
  inputs[0].usageIndex=8;
  assert.match(draw().pending,/missing/);
  assert.deepEqual(reads,[]);
  inputs.length=0;
  assert.match(draw().pending,/missing/);
  assert.equal(packets.length,3);
});

test('every nonempty vertex slot mask packs distinct streams in ascending order',()=>{
  const state=deviceState({},640,480);
  const slots=[0,1,2,3,4,5,6,7];
  const buffers={binding:slot=>({offset:0,stride:20,
    buffer:{size:2048,gpu:{slot},format:101,ensure:()=>0}})};
  // Keep a multi-stream declaration even for a shader using only slot 0.
  const elements=slots.map(slot=>[slot,0,2,0,5,slot]);
  const inputs=[];
  const program={elements,vs:{result:{reflection:{inputs}}},ps:{result:{reflection:{samplers:[]}}}};
  const target={drawProgrammable:packet=>packet.streams};
  for (let mask=1;mask<256;mask++) {
    const used=slots.filter(slot=>mask&(1<<slot));
    inputs.length=0;
    for (const usageIndex of used.toReversed()) inputs.push({usage:5,usageIndex});
    // A second semantic can consume the same vertex buffer.
    elements[8]=[used[0],12,1,0,0,0];
    inputs.push({usage:0,usageIndex:0});
    const streams=indexedDraw(target,buffers,null,state,0,true,null,[4,0,0,4,0,2],program);
    assert.deepEqual(streams.map(s=>s.slot),used);
    assert.deepEqual(streams.map(s=>s.vertices.slot),used);
  }
});

test('wide declarations check live semantics, unused duplicates and higher-index fallback',()=>{
  const state=deviceState({},640,480),reads=[];
  const target={drawProgrammable:packet=>packet.streams};
  const buffers={binding(slot){
    reads.push(slot);
    return {offset:0,stride:20,buffer:{size:2048,gpu:{slot},format:101,ensure:()=>0}};
  }};
  const inputs=[0,6,7,3,5,1,2].map(usage=>({usage,usageIndex:0}));
  const elements=inputs.map(({usage},i)=>[i%2?6:2,0,2,0,usage,0]);
  elements.push([4,0,2,0,10,0],[7,0,2,0,10,0],[5,0,2,0,5,1]);
  const program={elements,vs:{result:{reflection:{inputs}}},ps:{result:{reflection:{samplers:[]}}}};
  function draw() {
    reads.length=0;
    return indexedDraw(target,buffers,null,state,0,true,null,[4,0,0,4,0,2],program);
  }
  const initial=draw();
  assert.deepEqual(reads,[2,6,-1]);
  elements[7][4]=0;
  assert.match(draw().pending,/ambiguous/);
  assert.deepEqual(reads,[]);
  elements[7][4]=32; // Must not alias usage 0 through a masked bit shift.
  elements[0][0]=8;
  assert.match(draw().pending,/missing/);
  assert.deepEqual(reads,[]);
  elements[0][0]=3;
  elements[0][4]=13;
  assert.match(draw().pending,/missing/);
  inputs[0].usage=13;
  assert.deepEqual(draw().map(s=>s.slot),[2,3,6]);
  inputs[4].usageIndex=1;
  assert.deepEqual(draw().map(s=>s.slot),[2,3,5,6]);
  inputs[4].usageIndex=2;
  assert.match(draw().pending,/missing/);
  elements[9][5]=2;
  assert.deepEqual(draw().map(s=>s.slot),[2,3,5,6]);
  inputs[4].usageIndex=0;
  assert.deepEqual(draw().map(s=>s.slot),[2,3,6]);
  // The same usage at index 1 must not collide with index 0.
  inputs.push({usage:13,usageIndex:1});
  elements.push([7,0,2,0,13,1]);
  assert.deepEqual(draw().map(s=>s.slot),[2,3,6,7]);
  elements.push([2,4,1,0,13,1]);
  assert.match(draw().pending,/ambiguous/);
  assert.deepEqual(reads,[]);
  assert.deepEqual(initial.map(s=>s.slot),[2,6]);
});
