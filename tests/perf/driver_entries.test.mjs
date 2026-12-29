import test from 'node:test';
import {spawnSync} from 'node:child_process';
import {readFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
import {plan,compare,guestDiff} from '../../tools/perf/driver_entries.mjs';

test('every successor must be safe even on a branch not taken by a seed',()=>{
  const copy=0x72f872;
  const groups=plan([1,2,3,4,5,6,7,8,9,copy],
    [[1,2],[2,3],[3,4],[4,5],[5,6],[6,7],[7,8],[8,8],[9,1,copy],[copy,8]]);
  assert.ok(groups[1].includes(copy));
  for(const n of [2,4,8]) assert.deepEqual(groups[n],[1,2,3,4,5,6,7,8]);
  const limited=plan([1,2,3,4,5,6],[[1,2],[2,3],[3,4],[4,5,6],[5,1,77],[6]]);
  assert.deepEqual(limited[2],[1,2,3,4]);
  assert.deepEqual(limited[4],[1,2]);
  assert.deepEqual(limited[8],[]);
});

test('report mismatching register words and stack addresses without confusing last PC with entry',()=>{
  const run=(pc,k,n)=>{
    assert.equal(n,4);
    return {cpu:new Uint8Array(64),scratch:new Uint32Array(4),
      changes:[],last:pc+16,reason:k===3?'trap':k===7?2:0};
  };
  const result=compare([16],4,run,(pc,k,n)=>{
    const r=run(pc,k,n);
    if(k===3) r.cpu[24]=1;
    if(k===5) r.scratch[3]=2;
    return r;
  });
  assert.equal(result.complete,5);
  assert.equal(result.other,1);
  assert.equal(result.traps,0);
  assert.deepEqual(result.mismatches.map(r=>r.changes),[
    {cpu:[['esi','0x0','0x1']]},{scratch:[['0x8fff00c','0x0','0x2']]}]);
});

test('report the first mismatch in every differing guest page',()=>{
  const a=Buffer.alloc(65536*2+1),b=Buffer.from(a);
  a[50]=1;a[55]=2;b[65536*2]=3;
  assert.deepEqual(guestDiff(a,b),[['0x32',1,0],['0x20000',0,3]]);
});

test('reject changed stack provenance or REP boundaries before loading Wasm',()=>{
  const path=fileURLToPath(new URL('../../tools/perf/driver_entries.mjs',import.meta.url));
  const pins=JSON.parse(readFileSync(new URL('../../tools/perf/dispatch_builds.json',import.meta.url)));
  for(const [baseline,pattern] of [['unverified',/stack-single arena inventory/],
                                   [pins['stack-single'],/changed arena inventory/]]) {
    const input=JSON.stringify({baseline,added:[0x72f872],excluded:[],existing:[]});
    const result=spawnSync(process.execPath,[path,'missing-build'],{input,encoding:'utf8'});
    assert.equal(result.status,1);
    assert.match(result.stderr,pattern);
  }
});
