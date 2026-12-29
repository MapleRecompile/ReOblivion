import test from 'node:test';
import {spawnSync} from 'node:child_process';
import {readFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
import {plan,compare,guestDiff,routeChecks,routeCases} from '../../tools/perf/driver_entries.mjs';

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
  const usage=/expected \[--route \| --object-chain \| --fixed \| --stores\] followed by \[baseline\] candidate/;
  for(const [baseline,pattern,args=[]] of [['unverified',/stack-single arena inventory/],
                                          [pins['stack-single'],/changed arena inventory/],
                                          [pins['stack-single'],/changed arena inventory/,['--route']],
                                          [pins['stack-single'],/changed arena inventory/,['--fixed']],
                                          [pins['stack-single'],/changed arena inventory/,['--stores']],
                                          [pins['stack-single'],usage,['--object-chain']],
                                          [pins['stack-single'],usage,['--object-chain','--route']],
                                          [pins['stack-single'],/changed arena inventory/,['--object-chain','missing-base']],
                                          [pins['stack-single'],usage,['--route','--route']],
                                          [pins['stack-single'],usage,['--fixed','--route']],
                                          [pins['stack-single'],usage,['--stores','--fixed']]]) {
    const input=JSON.stringify({baseline,added:[0x72f872],excluded:[],existing:[]});
    const result=spawnSync(process.execPath,[path,...args,'missing-build'],{input,encoding:'utf8'});
    assert.equal(result.status,1);
    assert.match(result.stderr,pattern);
  }
});

test('route boundaries exercise both budgets, preserve last and count only selected runs',()=>{
  const rows=routeCases();
  const cases=new Map(rows.map(([pc,status,next])=>[pc,{status,next}]));
  assert.equal(cases.size,rows.length);
  for(const [pc,status] of [[0x20000,1],[0xc00e20,2],[0xc00e30,4],[0xce0000,2],
      [0xcefff0,2],[0xcf0000,4],[0x974dff,3],[0x974e00,3],[0x974e1b,0]])
    assert.equal(cases.get(pc).status,status);
  function fixture(bug) {
    let enabled=false,count=0;
    const w={dynamic_base:()=>0xce0000,route_select:on=>enabled=!!on,route_count:()=>count};
    function a(pc,k,n,prior) {
      assert.ok(n===0 || n===1);
      assert.equal(k,0);
      const {status,next}=cases.get(pc);
      const reason=n*status;
      return {pc:n && !status?(next??0xc00000):pc,last:n && [0,3].includes(reason)?pc:prior,
        reason,stop:reason};
    }
    const b=(pc,k,n,prior)=>{
      if(enabled && !(bug==='skip' && !n)) count++;
      const result=a(pc,k,n,prior);
      if(enabled && pc===0x20000 && n && bug==='last') result.last=pc;
      if(enabled && pc===0xcefff0 && !n && bug==='stale') result.stop=2;
      return result;
    };
    assert.throws(()=>routeChecks(w,a,b,true));
    assert.equal(routeChecks({dynamic_base:w.dynamic_base},a,b,true),2*rows.length);
    const checks=routeChecks(w,a,b);
    assert.equal(enabled,true);
    assert.equal(checks,2*rows.length);
  }
  fixture();
  assert.throws(()=>fixture('skip'),/every enabled run/);
  assert.throws(()=>fixture('last'),/0x20000 budget 1/);
  assert.throws(()=>fixture('stale'),/0xcefff0 budget 0/);
});
