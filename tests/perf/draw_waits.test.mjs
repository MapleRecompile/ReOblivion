import test from 'node:test';
import assert from 'node:assert/strict';
import {drawWaits} from '../../tools/perf/draw_waits.mjs';

test('a retry keeps the original promise and counts it only once',async()=>{
  let at=4;
  const probe=drawWaits(()=>at);
  const first=Promise.resolve(1);
  const fields={vertex:2,pixel:3,decl:4};
  probe.observe('fixed',first);
  probe.start();
  probe.present(9);
  assert.equal(probe.observe('programmable',first,fields),first);
  probe.observe('programmable',first,fields);
  at=9;
  assert.equal(await first,1);
  assert.deepEqual(probe.take(),{live:0,dropped:0,rows:[
    {frame:10,kind:'programmable',...fields,us:5000,repeat:false}]});
  await probe.observe('programmable',Promise.resolve(),fields);
  assert.equal(probe.take().rows[0].repeat,true);
  const failure=Promise.reject(Error('pipeline failed'));
  await assert.rejects(probe.observe('fixed',failure),/pipeline failed/);
  assert.deepEqual(probe.take().rows,[{frame:10,kind:'fixed',us:0}]);
});
