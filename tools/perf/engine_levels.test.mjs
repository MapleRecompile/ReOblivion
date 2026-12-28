import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {loadDecoder,measure} from './engine_levels.mjs';

test('explicit levels round-trip, reuse raw blocks and count ranges per block',async()=>{
  const block=1<<20;
  const bytes=Buffer.alloc(2*block+7);
  // Incompressible block followed by a short compressed span and raw tail.
  let x=123456;
  for(let i=0;i<block;i++){
    x^=x<<13; x^=x>>>17; x^=x<<5;
    bytes[i]=x;
  }
  const sha=createHash('sha256').update(bytes).digest('hex');
  const decode=await loadDecoder();
  for(const level of [1,3,5,8,12]) {
    const result=await measure(bytes,sha,level,decode);
    assert.equal(result.level,level);
    assert.equal(result.ranges,10);
    assert.equal(result.rawBlocks,2);
    assert.equal(result.packs,1);
    assert.ok(result.encoded>block && result.encoded<block+1024);
    assert.equal(result.requested,result.encoded+512+result.catalogBytes);
  }
  await assert.rejects(measure(bytes,sha,1,()=>Buffer.alloc(1)),/bad block/);
});
