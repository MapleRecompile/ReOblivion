import {test} from 'node:test';
import assert from 'node:assert/strict';
import {drawStates} from '../../tools/perf/draw_states.mjs';

const target={programStats:()=>({draws:1}),shaders:{stats:()=>({translations:2})}};

test('bind repeats require the same pass, pipeline, group and both offsets by value',()=>{
  const probe=drawStates(),open={pass:{}},row={pipeline:{},group:{}};
  const offsets=new Uint32Array([0,256]),draw=()=>probe.draw(open,row,offsets,{});
  probe.mark(NaN,target);
  draw();
  probe.mark(0,target);
  draw();
  assert.equal(probe.counts.bindRepeats,0);
  draw();
  offsets[0]=512;
  draw();
  offsets[1]=768;
  draw();
  row.group={};
  draw();
  row.pipeline={};
  draw();
  open.pass={};
  draw();
  assert.equal(probe.counts.bindRepeats,1);
  probe.mark(1,target);
  draw();
  probe.mark(2,target);
  assert.deepEqual(probe.rows.map(r=>r.bindRepeats),[1,0]);
});

test('stencil and scissor overrides never cross passes, reset is a real command',()=>{
  const probe=drawStates(),open={pass:{}},row={pipeline:{},group:{}};
  const rect=[1,2,3,4];
  const draw=(reference,scissor)=>probe.draw(open,row,[0,256],{stencil:{reference},scissor});
  probe.mark(0,target);
  draw(0,rect);
  draw(0,[...rect]);
  rect[0]=2;
  draw(1,rect);
  draw(1,null);
  draw(1,rect);
  open.pass={};
  draw(1,rect);
  probe.mark(1,target);
  const [stats]=probe.rows;
  assert.equal(stats.scissorRepeats,1);
  assert.equal(stats.stencilRepeats,4);
  assert.equal(stats.scissorRequests,6);
  assert.equal(stats.stencilRequests,6);
});

test('walk boundaries discard startup and stop at 44 complete intervals',()=>{
  const probe=drawStates();
  probe.counts.bufferBytes=48;
  assert.throws(()=>probe.mark(1,target),/non-consecutive/);
  for (let i=0;i<=48;i++) {
    probe.mark(i,target);
    probe.counts.bufferBytes+=64;
  }
  assert.equal(probe.rows.length,44);
  assert.ok(probe.rows.every(row=>row.bufferBytes===64 && !row.translations));
});

test('implicit dynamic defaults use the attachment dimensions and survive pipeline changes',()=>{
  const probe=drawStates(),open={pass:{}},row={pipeline:{},group:{}};
  const packet={color:{width:64,height:32},scissor:[0,0,64,32],stencil:{reference:0}};
  const draw=()=>probe.draw(open,row,[0,256],packet,{width:1920,height:1080});
  probe.mark(0,target);
  draw();
  row.pipeline={};
  packet.scissor=null;
  draw();
  packet.scissor=[0,0,64,31];
  draw();
  probe.mark(1,target);
  assert.equal(probe.rows[0].scissorRepeats,2);
  assert.equal(probe.rows[0].stencilRepeats,3);
});
