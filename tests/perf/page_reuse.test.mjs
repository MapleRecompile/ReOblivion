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

test('first-use bursts exclude warm and reloaded pages and separate unfinished intervals',()=>{
  const pages=pageReuse([1]);
  const read=(name,offset,size=1)=>pages.read({name,offset,size});
  read('A',0);
  pages.present();
  pages.startDemand();
  pages.present();
  read('b',65535,2);
  read('a',0); // evicted but present at confirmation
  read('B',65536);
  read('C',0);
  pages.present();
  const before=pages.snapshot();
  read('C',65536,3*65536); // same-size peak keeps the earlier attribution
  pages.present();
  read('B',131072);
  const {unique,firstUse}=pages.snapshot();
  assert.equal(unique,8);
  assert.deepEqual(firstUse,{baseline:1,intervals:[0,3,3],peak:{present:2,pages:3,files:{b:2,c:1},ranges:{b:[[0,2]],c:[[0,1]]}},
    pending:{b:1}});
  assert.deepEqual(before.firstUse.intervals,[0,3]);
  assert.deepEqual(before.firstUse.pending,{});
  pages.startDemand();
  assert.deepEqual(pages.snapshot().firstUse,{baseline:8,intervals:[],peak:null,pending:{}});
});

test('peak ranges preserve file gaps and ignore access order, earlier pages and pending reads',()=>{
  const trace=pageReuse([1]);
  const touch=(...indexes)=>indexes.forEach(i=>trace.read({name:'Textures',offset:65536*i,size:1}));
  touch(2);
  trace.startDemand();
  touch(7);
  trace.present();
  touch(10,2,8,6,5,7,5,9);
  trace.present();
  touch(4);
  const snapshot=trace.snapshot();
  assert.deepEqual(snapshot.firstUse.peak.ranges,{textures:[[5,2],[8,3]]});
  snapshot.firstUse.peak.ranges.textures[0][0]=99;
  assert.equal(trace.snapshot().firstUse.peak.ranges.textures[0][0],5);
});

test('two cold loading traces identify identical peak page sets across presentation jitter',async()=>{
  const {readFile}=await import('node:fs/promises');
  const report=JSON.parse(await readFile(new URL('../../reports/tes4-1.0.228-cb6aa2fb/support-local-trace.json',import.meta.url)));
  const {repeat,pageReuse:{firstUse:{peak,intervals}}}=report;
  assert.equal(report.wasmSha256,repeat.wasmSha256);
  assert.deepEqual(peak.ranges,repeat.peak.ranges);
  assert.equal(intervals[peak.present-1],Math.max(...intervals));
  for (const current of [peak,repeat.peak]) {
    assert.equal(current.pages,219);
    assert.equal(Object.values(current.files).reduce((n,k)=>n+k,0),current.pages);
    for (const [name,count] of Object.entries(current.files)) {
      let previous=-1,total=0;
      for (const [index,length] of current.ranges[name]) {
        assert.ok(index>previous && length>0);
        previous=index+length;
        total+=length;
      }
      assert.equal(total,count);
    }
  }
  for (const run of [report,repeat]) {
    assert.equal(run.stop.pc,'0x7d3d00');
    assert.equal((run.frames??run).strips,run.presentCalls-run.startPresent);
    assert.ok((run.frames??run).nullStageDraws>0);
  }
});

test('window preserves first-touch order across files, excluding startup, pending and repeated pages',()=>{
  const pages=pageReuse();
  const read=(name,page,count=1)=>pages.read({name,offset:page*65536,size:count*65536});
  read('A',1);
  assert.throws(()=>pages.firstRanges(1,1),RangeError);
  pages.startDemand();
  read('B',8);
  pages.present();
  read('a',1,3);
  read('B',8,2);
  read('A',4);
  pages.present();
  read('A',5);
  pages.present();
  read('A',6);
  assert.deepEqual(pages.firstRanges(2,3),[['a',2,2],['b',9,1],['a',4,2]]);
  assert.deepEqual(pages.firstRanges(3,3),[['a',5,1]]);
  for (const pair of [[0,1],[2,1],[2,4],[1,2.5]]) assert.throws(()=>pages.firstRanges(...pair),RangeError);
});
