import test from 'node:test';
import assert from 'node:assert/strict';
import {plan,seedState,differences} from '../../tools/perf/optimized_entries.mjs';

test('probe new cold entries and only continue when every direct successor is bounded',()=>{
  const hot=[1,2,3,4,5,512],cold=[6,7];
  const links=[[1,2],[2,3,6],[3,512],[4,7,0x72f872],[5],[6,1],[7,99],[99,7]];
  const cases=plan({hot,cold,links});
  const at=n=>cases.filter(c=>c.budget===n);
  assert.deepEqual(at(0).map(c=>c.pc),[2,3,6]);
  assert.deepEqual(at(1).map(c=>[c.pc,c.seed]),[[6,0],[6,1],[7,0],[7,1]]);
  assert.deepEqual(at(2).map(c=>c.pc),[2,2,3,3,6,6]);
  assert.deepEqual(at(2)[0].to,[3,6]);
  assert.throws(()=>plan({hot,cold:[...cold,0x72f872],links}),/REP/);
  assert.throws(()=>plan({hot,cold:[...cold,3],links}));
});

test('repeatable nonzero stack, independent flags and x87 state preserve entry and TLS',()=>{
  function sample(seed) {
    const cpu=Buffer.alloc(424),scratch=new Uint32Array(3072);
    cpu.writeUInt32LE(0x401027,32);
    cpu.writeUInt32LE(0x13579,220);
    const r=seedState(cpu,scratch,0x401027,seed);
    assert.equal(r[8],0x401027);
    assert.equal(cpu.readUInt32LE(220),0x13579);
    assert.ok(cpu.readDoubleLE(72)!==0);
    const stack=(r[4]-0x9000000+4096)/4;
    assert.ok(scratch.every(p=>p>=0x9000000 && p<0x9001000));
    assert.equal(new Set(scratch.slice(stack,stack+32)).size,32);
    return {cpu,scratch,r};
  }
  const a=sample(0),b=sample(1);
  assert.deepEqual(a,sample(0));
  assert.deepEqual(b,sample(1));
  for(let i=9;i<16;i++) assert.equal(a.r[i]^b.r[i],1);
  assert.notEqual(a.cpu.readUInt32LE(208),b.cpu.readUInt32LE(208));
  assert.notDeepEqual(a.cpu.subarray(224,352),b.cpu.subarray(224,352));
});

test('report the first changed byte separately in each live window',()=>{
  const a={cpu:Buffer.alloc(424),scratch:Buffer.alloc(32),prefix:Buffer.alloc(8)};
  const b={cpu:Buffer.from(a.cpu),scratch:Buffer.from(a.scratch),prefix:Buffer.from(a.prefix)};
  assert.deepEqual(differences(a,b),{});
  a.scratch[31]=255;
  b.cpu[32]=3;
  b.cpu[80]=4;
  assert.deepEqual(differences(a,b),{cpu:[32,0,3],scratch:[31,255,0]});
});
