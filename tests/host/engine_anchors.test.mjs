import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {engineLengths} from '../../tools/engine_anchors.mjs';

const block=1<<20,radius=1<<18;
function source(bytes) {
  let next=0;
  return {size:bytes.length,sha:createHash('sha256').update(bytes).digest('hex'),file:{
    async read(dst,start,n,pos) {
      // Force short reads and catch rereads of the overlapping search area.
      assert.ok(pos>=next && n<=block+2*radius);
      const bytesRead=bytes.copy(dst,start,pos,pos+Math.min(n,61033));
      next=pos+bytesRead;
      return {bytesRead};
    }
  }};
}
function chunk(id) {
  const bytes=Buffer.alloc(block,id);
  bytes[0]=128+id;
  bytes[block-1]=64+id;
  return bytes;
}

test('finds ordered whole blocks across insertions, deletions and long gaps',async()=>{
  const a=chunk(1),b=chunk(2),c=chunk(3),d=chunk(4),tail=Buffer.alloc(97);
  const old=source(Buffer.concat([a,b,c,d,tail]));
  const current=source(Buffer.concat([Buffer.alloc(13),a,b,Buffer.alloc(block-38),d,tail]));
  assert.deepEqual(await engineLengths(current,old),[13,block,block,block-38,block,97]);
  const changed=Buffer.from(a);
  changed[block-1]^=1;
  assert.deepEqual(await engineLengths(source(Buffer.concat([tail,changed,b])),
    source(Buffer.concat([a,b]))),[block,97,block]);
});

test('accepts both exact radius boundaries but does not search beyond them',async()=>{
  const a=chunk(1),b=chunk(2);
  for (const n of [radius,radius+1]) {
    const forward=source(Buffer.concat([Buffer.alloc(n),a]));
    assert.deepEqual(await engineLengths(forward,source(a)),n===radius?[n,block]:[block,n]);
    const backward=source(Buffer.concat([Buffer.alloc(block-n),b]));
    assert.deepEqual(await engineLengths(backward,source(Buffer.concat([a,b]))),
      n===radius?[block-n,block]:[block,block-n]);
  }
});

test('no previous, unshifted repeats and too many rows preserve the fixed layout',async()=>{
  const bytes=Buffer.alloc(3*block+17);
  assert.deepEqual(await engineLengths(source(bytes)),[block,block,block,17]);
  assert.deepEqual(await engineLengths(source(bytes),source(bytes)),[block,block,block,17]);
  const a=chunk(3);
  // Only the first window can match this one-block reference.
  const current=source(Buffer.concat([Buffer.alloc(31),a,Buffer.alloc(radius)]));
  current.size=400*block;
  assert.deepEqual(await engineLengths(current,source(a)),Array(400).fill(block));
});

test('rejects short reads, appended data and a changed old tail even after a match',async()=>{
  const a=chunk(1),bytes=Buffer.concat([a,Buffer.alloc(17)]);
  const tail=source(bytes);
  bytes[bytes.length-1]++;
  await assert.rejects(engineLengths(source(a),tail),/previous engine changed/);
  await assert.rejects(engineLengths(source(a),{...source(bytes),size:block}),/previous engine changed/);
  await assert.rejects(engineLengths(source(a),{...source(a),size:block+1}),/truncated/);
  await assert.rejects(engineLengths({...source(a.subarray(0,-1)),size:block},source(a)),/truncated/);
});
