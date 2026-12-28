import {test} from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {instrument} from '../../tools/perf/walk_blocks.mjs';
import {instrumentStrings} from '../../tools/perf/string_hist.mjs';

test('capture only counter rows after the outdoor timing hook',async()=>{
  const src=await readFile(new URL('../../tools/trace.mjs',import.meta.url),'utf8');
  assert.throws(()=>instrumentStrings(src+src),/unexpected trace/);
  assert.throws(()=>instrumentStrings(''),/unexpected trace/);
  const combined=instrument(instrumentStrings(src),true);
  assert.ok(combined.indexOf('walkProbe.present(')<combined.indexOf('w.prefix_counts()'));

  const w={memory:{buffer:new ArrayBuffer(152)},prefix_counts:()=>4};
  const data=new Uint32Array(w.memory.buffer);
  data.fill(9);
  const record=new Function('w','build','player','runtime','index',instrumentStrings('player.present(runtime,index);'));
  const build={escape:{exterior:{down:5}},walkBlocks:{}};
  for (let i=0;i<=44;i++) {
    data[1]++;
    data[36]+=2;
    record(w,build,{present(){},quest:{controlsAt:10}},null,15+i);
  }
  assert.deepEqual(build.walkBlocks.prefixHist.map(row=>[row[0],row[35]]),[[10,11],[1,2],[43,86]]);
  assert.deepEqual([...data],[9,...Array(36).fill(0),9]);
});
