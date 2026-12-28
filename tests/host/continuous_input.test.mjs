import {test} from 'node:test';
import assert from 'node:assert/strict';
import {continuousGear} from '../../tools/continuous_input.mjs';
import {passageCheckpoint} from '../../tools/passage_input.mjs';

test('one guest crosses the checkpoint with no repeated Present, event or extra F5',()=>{
  const seen=[],guest={};
  function route(_,options) {
    const id=options.walk?'pit':'prison';
    return {passage:{start:0},end:id==='pit'?3:2,
      soundProfile:{emit:e=>seen.push([id,e])},summary:()=>({id}),
      present(rt,n) {assert.equal(rt,guest);seen.push([id,n]);},
      observe(rt,e) {assert.equal(rt,guest);seen.push([id,e]);}};
  }
  const chain=continuousGear({dialogue:{},walk:{gear:{}}},route);
  assert.equal(chain.end,6);
  for (let i=0;i<=chain.end;i++) {
    chain.present(guest,i,{});
    if (i===2) chain.observe(guest,'key');
    if (i===3) chain.soundProfile.emit('sound');
  }
  assert.deepEqual(seen,[['prison',0],['prison',1],['prison',2],['prison','key'],
    ['pit',0],['pit','sound'],['pit',1],['pit',2],['pit',3]]);
  assert.equal(chain.record.pitAt,3);
  assert.deepEqual(chain.summary(),{id:'pit',prison:{id:'prison'}});
});

test('only a continuous handoff expects the live escort to have advanced to stage 20',()=>{
  for (const fromPrison of [false,true]) {
    const cp=passageCheckpoint(true,true,true,true,null,false,false,{fromPrison});
    const end=cp.begin(0);
    assert.equal(end,fromPrison?3150:2250);
    const row={cg:fromPrison?20:19,mq:10,open:false,player:[786,-7,-111],menus:[1004]};
    cp.present({},0,row);
    cp.summary(end);
    assert.equal(cp.record.resumed,!fromPrison);
    cp.record.frames[0].cg=fromPrison?19:20;
    assert.throws(()=>cp.summary(end),/checkpoint/);
  }
});
