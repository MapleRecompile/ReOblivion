import test from 'node:test';
import assert from 'node:assert/strict';
import {route} from '../../tools/perf/list_scan.mjs';

const scan=0x6d7620,next=0x6d7624,miss=0x6d762b,hit=0x6d7642,ret=0x20000;

test('a nibble borrow survives TEST and a following equality clears it',()=>{
  const states=route({key:17,count:3,match:1});
  assert.deepEqual(states,[
    [scan,0x6e2710,0,0],[next,scan,1,0],[scan,next,1,0],
    [hit,scan,0,0],[ret,hit,0,0],[ret,hit,0,1]
  ]);
  // 0xffffffff - 0 has no low-nibble borrow, despite an initial AF.
  assert.deepEqual(route({key:0,count:1,offset:1})[2],[miss,next,0,0]);
});

test('the real prologue short-circuits an empty list before either loop block',()=>{
  const states=route({entry:0x6d7610,count:0,key:17,offset:1});
  assert.deepEqual(states.slice(1),[
    [miss,0x6d7610,1,0],[0x6d763d,miss,1,0],[ret,0x6d763d,1,0],[ret,0x6d763d,1,1]
  ]);
});

test('cyclic scans preserve previous and AF through the 32-node merge limit',()=>{
  const states=route({key:17,count:33,cycle:true});
  assert.deepEqual(states.slice(63,68),[
    [next,scan,0,0],[scan,next,0,0],[next,scan,1,0],[scan,next,1,0],[next,scan,1,0]
  ]);
  assert.ok(states.every(([pc])=>pc===scan || pc===next));
});
