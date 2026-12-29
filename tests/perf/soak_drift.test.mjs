import test from 'node:test';
import assert from 'node:assert/strict';
import {driftProbe,keyboard} from '../../tools/perf/soak_drift.mjs';

test('drift trace retains bounded movement, keyboard and contact history',()=>{
  const view=new DataView(new ArrayBuffer(0xad51d8));
  view.setUint32(0xad51d4,100,true);
  const probe=driftProbe({view},1000,()=>[
    {layer:1,normal:[0,0,1],distance:0},{layer:3,normal:[1,0,0],distance:-.3}]);
  const keys=new Uint8Array(256);
  for (let i=0;i<80;i++) {
    if (i===19) {
      keys[17]=keys[30]=keys[32]=128;
      keyboard(keys,0);
      keys.fill(0);
      keyboard(keys,0);
    }
    view.setFloat32(144,i<20?0:3,true);
    probe.record(i,1000+i*125,i===19?70:16,[0,0,0]);
  }
  assert.deepEqual(probe.rows.map(r=>r[0]),[12,14,16,18,20,22,24,26,28]);
  assert.deepEqual(probe.rows[4],[20,2500,70,2,11,3,0,0,0,3,[[3,1,0,0,-.3],[1,0,0,1,0]]]);
  assert.deepEqual(probe.rows[5].slice(2,5),[16,0,0]);
});

test('missing contacts leave a rolling trace, without aborting gameplay',()=>{
  const view=new DataView(new ArrayBuffer(0xad51d8));
  const probe=driftProbe({view},0);
  for (let i=0;i<1000;i++) probe.record(i,250*i,20,[0,0,0]);
  assert.equal(probe.rows.length,4);
  assert.equal(probe.rows.at(-1).at(-1),null);
});
