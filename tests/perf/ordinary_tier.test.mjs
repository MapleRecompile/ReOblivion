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

const fallback={primary:[a+2],sameZone:[a+3],samePage:[a+512],otherPage:[a+4096],
  shardBefore:[0x448146],shardStart:[0x44814a],neighbor:[a-1,a+1],shardHole:[0x448149]};
const holes=new Set([0x401001,...fallback.neighbor,...fallback.shardHole]);

function trial(fault,selected=selection) {
  let enabled;
  const buffer=new ArrayBuffer(65536*3+64),arena=new Uint8Array(buffer,64);
  const counters=new Uint32Array([0xffffffff,0xffffffff,0xffffffff]);
  const w={memory:{buffer},guest:()=>64,capacity:()=>arena.length,
    tier_select:on=>{enabled=on;},tier_count:i=>counters[i]};
  const cpu=new Uint8Array(16),scratch=new Uint32Array(16);
  arena[70000]=7;
  return compare(w,selected,(pc,k,budget)=>{
    const trap=k===3 || pc===fallback.shardBefore[0];
    const miss=holes.has(pc) || [a+3,a+512,a+4096,0x448146,0x44814a].includes(pc);
    if (enabled && ((miss && pc!==fault) || (fault==='hotMiss' && pc===a+2))) counters[2]++;
    if (budget && selection.added.includes(pc) && !trap && (enabled || fault==='off')) {
      counters[0]++;
      counters[1]+=budget;
    }
    cpu[0]=arena[70000]++;
    arena[140000]++;
    scratch[1]=k;
    if (enabled && fault==='memory') arena[140001]=1;
    if (enabled && fault==='scratch' && trap) scratch[1]=99;
    if (enabled && fault==='cpu' && pc===a+3) cpu[1]=1;
    if (enabled && fault==='coldWrite' && pc===0x44814a) arena[140002]=1;
    if (enabled && fault==='trap' && pc===0x448146) return {cpu,scratch,reason:0,last:pc,pc,stop:0};
    const unmapped=holes.has(pc)?fault!=='lostHole':fault==='lostBlock' && pc===a+3;
    const stop=unmapped?3:0;
    return {cpu,scratch,reason:trap?'trap':stop,last:pc,pc,stop};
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
  const repeat=[0x8958d8,0x42af87,0x7590b0,0x88c820,0x8bb322];
  const cases=plan({added:[a,0x71b6a6,0x7d344e],edges:[[a,repeat[1]]],repeat});
  for (const pc of [a,...repeat,0x71b6a6,0x7d344e]) {
    const rows=cases.filter(([p,,n])=>p===pc && n);
    assert.ok(rows.every(([,,n])=>n===1));
    const seeds=rows.map(([,seed])=>seed);
    assert.deepEqual(seeds.slice(0,8),[0,1,2,3,4,5,6,7]);
    assert.equal(seeds.includes(9),pc===0x8958d8 || pc===0x71b6a6 || pc===0x7d344e);
  }
});

test('cold shards, primary precedence and adjacent holes exercise single-step fallback only',()=>{
  const extended={...selection,fallback};
  const checks=plan(extended).filter(([,,,kind])=>Object.hasOwn(fallback,kind));
  assert.deepEqual(checks,Object.entries(fallback).flatMap(([kind,pcs])=>pcs.map(pc=>[pc,0,1,kind])));
  const stats=trial(null,extended);
  assert.equal(stats.misses,9);
  assert.equal(stats.fallbackTraps,1);
  assert.equal(stats.hits,63);
  assert.deepEqual(stats.fallback,{primary:1,sameZone:1,samePage:1,otherPage:1,
    shardBefore:1,shardStart:1,neighbor:2,shardHole:1,bypass:4,hole:1});
  for (const [kind,pcs] of Object.entries(fallback)) {
    const fault=kind==='primary'?'hotMiss':pcs[0];
    assert.throws(()=>trial(fault,extended),new RegExp(kind+' counters'));
  }
  assert.throws(()=>trial('lostHole',extended),/expected unmapped PC/);
  assert.throws(()=>trial('lostBlock',extended),/lost mapped block/);
  assert.throws(()=>trial('cpu',extended),/0x440013/);
  assert.throws(()=>trial('trap',extended),/0x448146/);
  assert.throws(()=>trial('coldWrite',extended),/guest mismatch/);
});
