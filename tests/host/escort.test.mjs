import test from 'node:test';
import assert from 'node:assert/strict';
import {checkEscort} from '../../tools/gate_input.mjs';

test('escort progression needs the intermediate stages and movement of all four actors',()=>{
  const stages=[6,9,10,12,13].map(cg=>({cg,mq:10}));
  const party=[{cg:6,positions:Array.from({length:4},()=>[-500,1100,480])},
    {cg:13,positions:[[180,-64,-35],[238,-102,-38],[-500,517,206],[214,-12,-37]]}];
  checkEscort(stages,party);
  assert.throws(()=>checkEscort(stages.filter(s=>s.cg!==9),party));
  for (let i=0;i<4;i++) {
    const copy=structuredClone(party);
    copy[1].positions[i]=copy[0].positions[i];
    assert.throws(()=>checkEscort(stages,copy));
    copy[1].positions[i]=null;
    assert.throws(()=>checkEscort(stages,copy));
  }
});
