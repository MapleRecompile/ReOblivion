import {test} from 'node:test';
import assert from 'node:assert/strict';
import {guestHeaps} from '../../web/host/heap.mjs';
import {liveTables} from '../../tools/analyze/live_tables.mjs';

test('only count eligible words inside active allocations, retaining evidence across stages',()=>{
  const guest=new Uint8Array(0x10200);
  const {call,visitAllocations,reserve}=guestHeaps(guest,{startVA:0x10000,endVA:guest.length});
  const rt={guest,visitAllocations,visitCommitted() {}};
  const id=call('HeapCreate',[0,0,0]),a=call('HeapAlloc',[id,0,15]),b=call('HeapAlloc',[id,0,4]);
  const at=(p,...words)=>new Uint32Array(guest.buffer,p,words.length).set(words);
  const v=0xa00200,u=0xa00100;
  at(a,v,u,v,v);
  at(b,u);
  at(reserve(16).ptr,v);
  const audit={imports:{wasmSha256:'test'},virtualPreflight:[
    {target:'a',result:'review-table'},{target:'b',result:'inside-instruction'}],
    vtables:[
      {table:u,stores:[1],missing:[{target:'b'}]},
      {table:v,stores:[2],missing:[{target:'a'},{target:'a'},{target:'b'}]}]};
  assert.throws(()=>liveTables(rt,audit,'wrong'),/aot_gaps/);
  const probe=liveTables(rt,audit,'test');
  probe.sample('one');
  call('HeapReAlloc',[id,0,a,4]);
  probe.sample('two');
  call('HeapFree',[id,0,a]);
  probe.sample('freed');
  at(b,v);
  call('HeapDestroy',[id]);
  probe.sample('destroyed');
  const stats=probe.summary();
  assert.deepEqual(stats.stages.map(r=>r.tables),[1,1,0,0]);
  assert.deepEqual(stats.rows,[{table:v,headStages:2,targets:['a'],hits:[
    {stage:'one',head:1,inner:1},{stage:'two',head:1,inner:0}]}]);
  assert.equal(stats.headTargets,1);
  assert.equal(stats.seenTargets,1);
});

test('scan disjoint virtual spans and count known menu controls separately',()=>{
  const words=Uint32Array.of(0xa291a4,0xa28500,0xa28500,0xa284c4,0xa28500);
  const rt={guest:new Uint8Array(words.buffer),visitAllocations(){},
    visitCommitted(visit){visit(0,8,true);visit(8,8,false);}};
  const probe=liveTables(rt,{imports:{wasmSha256:'x'},
    virtualPreflight:[{target:'target',result:'review-table'}],
    vtables:[{table:'0xa28500',stores:[1],missing:[{target:'target'}]}]},'x');
  probe.sample('test');
  const {stages,rows}=probe.summary();
  assert.deepEqual(stages[0].check,{main:1,hud:1});
  assert.deepEqual(rows[0].hits,[{stage:'test',head:0,inner:2}]);
});

test('a live table does not inherit the missing entries of its unmapped neighbor',()=>{
  const words=Uint32Array.of(0xa38f78);
  const rt={guest:new Uint8Array(words.buffer),visitAllocations(){},
    visitCommitted(visit){visit(0,4,true);}};
  const probe=liveTables(rt,{imports:{wasmSha256:'x'},
    virtualPreflight:[{target:'0x006E5E10',result:'review-table'}],
    vtables:[{table:'0x00A38FD8',destructorBoundary:true,stores:[],missing:[{target:'0x006E5E10'}]}]},'x');
  probe.sample('first');
  assert.equal(probe.summary().seenTargets,0);
  words[0]=0xa38fd8;
  probe.sample('second');
  assert.equal(probe.summary().headTargets,1);
  assert.deepEqual(probe.summary().rows[0].hits,[{stage:'second',head:1,inner:0}]);
});

test('passage scans once per stage from 19 even if the stage returns',()=>{
  const rt={guest:new Uint8Array(4),visitAllocations(){},visitCommitted(){}};
  const probe=liveTables(rt,{imports:{wasmSha256:'x'},virtualPreflight:[],vtables:[]},'x');
  for (const stage of [undefined,18,19,19,20,22,20,23,24,256,25.2]) probe.passage(stage);
  assert.deepEqual(probe.summary().stages.map(s=>s.stage),
    ['passage-19','passage-20','passage-22','passage-23','passage-24']);
});

test('sample combat and menu evidence once even when CharacterGen stays at 29',()=>{
  const rt={guest:new Uint8Array(4),visitAllocations(){},visitCommitted(){}};
  const probe=liveTables(rt,{imports:{wasmSha256:'x'},virtualPreflight:[],vtables:[]},'x');
  probe.passage(28,24);
  probe.passage(29,24);
  probe.passage(29,28,[1011],{attacks:[]});
  for (let i=0;i<10;i++) {
    probe.passage(29,28,[1004],{closed:1,attacks:[3]});
    probe.passage(29,28,[1011],{closed:1,attacks:[3]});
    probe.passage(29,28,[1008],{closed:1,attacks:[3]},{activate:8});
  }
  assert.deepEqual(probe.summary().stages.map(s=>s.stage),
    ['passage-28','passage-29','mq01-24','mq01-28','pit-attack','pit-notification','pit-container']);
});
