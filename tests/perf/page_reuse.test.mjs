import {test} from 'node:test';
import assert from 'node:assert/strict';
import {pageReuse} from '../../tools/perf/page_reuse.mjs';

test('logical page reuse respects boundaries, file identity and recency',()=>{
  const trace=pageReuse([2,3]);
  const read=(name,offset,size)=>trace.read({name,offset,size});
  read('A',65535,2); // a0, a1
  read('a',0,65536); // refresh a0
  read('B',0,1);     // evict a1 from the smaller cache
  read('a',0,1);
  read('A',65536,65536);
  read('C',65536,0);
  assert.deepEqual(trace.snapshot(),{pageBytes:65536,touches:6,unique:3,files:{a:2,b:1},
    lru:[{pages:2,reloads:1,hits:2},{pages:3,reloads:0,hits:3}]});
  assert.throws(()=>read('a',-1,1),RangeError);
  assert.throws(()=>read('a',Number.MAX_SAFE_INTEGER,1),RangeError);
  assert.throws(()=>pageReuse([0]),RangeError);
});
