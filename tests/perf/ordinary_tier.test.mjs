import test from 'node:test';
import assert from 'node:assert/strict';
import {compare,plan} from '../../tools/perf/ordinary_tier.mjs';

const [a,b,c,d]=[0x440010,0x440020,0x440030,0x440040];
const selection={added:[a,b,c,d],edges:[[a,b,c],[b,c],[c,d]],excluded:[]};

test('extend the tier budget only when every successor has a safe continuation',()=>{
  const cases=plan(selection);
  const count=(pc,n)=>cases.filter(([p,,budget])=>p===pc && budget===n).length;
  assert.deepEqual([a,b,c,d].map(pc=>[1,2,3,4].map(n=>count(pc,n))),
    [[8,8,8,0],[8,8,8,0],[8,8,0,0],[8,0,0,0]]);
});

function trial(fault) {
  let enabled;
  const buffer=new ArrayBuffer(65536*3+64),arena=new Uint8Array(buffer,64);
  const counters=new Uint32Array([0xffffffff,0xffffffff,0xffffffff]);
  const w={memory:{buffer},guest:()=>64,capacity:()=>arena.length,
    tier_select:on=>{enabled=on;},tier_count:i=>counters[i]};
  const cpu=new Uint8Array(16),scratch=new Uint32Array(16);
  arena[70000]=7;
  return compare(w,selection,(pc,k,budget)=>{
    const trap=k===3;
    if (pc===0x401001 && enabled) counters[2]++;
    if (budget && pc>=a && pc<=d && !trap && (enabled || fault==='off')) {
      counters[0]++;
      counters[1]+=budget;
    }
    cpu[0]=arena[70000]++;
    arena[140000]++;
    scratch[1]=k;
    if (enabled && fault==='memory') arena[140001]=1;
    if (enabled && fault==='scratch' && trap) scratch[1]=99;
    return {cpu,scratch,reason:trap?'trap':0,last:pc,next:pc,pc,stop:0};
  });
}

test('restore changed and newly touched guest pages before enabling the tier',()=>{
  const stats=trial();
  assert.equal(stats.entries,4);
  assert.equal(stats.traps,9);
  assert.equal(stats.misses,1);
  assert.equal(stats.hits,63);
  assert.equal(stats.blocks,112);
  assert.throws(()=>trial('memory'),/guest mismatch/);
  assert.throws(()=>trial('scratch'),/seed 3/);
  assert.throws(()=>trial('off'),/disabled counters/);
});

test('directed REP inputs remain single-block and preserve regular trap seeds',()=>{
  const repeat=[0x8958d8,0x42af87];
  const cases=plan({added:[a,0x71b6a6],edges:[[a,repeat[1]]],repeat});
  for (const pc of [a,...repeat,0x71b6a6]) {
    const rows=cases.filter(([p,,n])=>p===pc && n);
    assert.ok(rows.every(([,,n])=>n===1));
    const seeds=rows.map(([,seed])=>seed);
    assert.deepEqual(seeds.slice(0,8),[0,1,2,3,4,5,6,7]);
    assert.equal(seeds.includes(9),pc===0x8958d8 || pc===0x71b6a6);
  }
});
