import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {engineLengths,anchoredSource} from '../../tools/engine_anchors.mjs';

const block=1<<20,radius=1<<18;
function source(bytes,limit=block+2*radius) {
  let next=0;
  return {size:bytes.length,sha:createHash('sha256').update(bytes).digest('hex'),file:{
    async read(dst,start,n,pos) {
      // Force short reads and catch rereads of the overlapping search area.
      assert.ok(pos>=next && n<=limit);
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

test('widens only for a large change and caps the displacement at half a block',async()=>{
  const a=chunk(1),b=chunk(2),c=chunk(3);
  for (const n of [radius,radius+1,515952,2*radius,2*radius+1]) {
    const limit=block+(n>radius?3:2)*radius;
    const forward=source(Buffer.concat([Buffer.alloc(n),a,b,c]),limit);
    assert.deepEqual(await engineLengths(forward,source(Buffer.concat([a,b,c]))),
      n<=2*radius?[n,block,block,block]:[block,block,block,n]);
    const backward=source(Buffer.concat([Buffer.alloc(block-n),b,c]),limit);
    assert.deepEqual(await engineLengths(backward,source(Buffer.concat([a,b,c]))),
      n<=2*radius?[block-n,block,block]:[block,block,block-n]);
    // Equal lengths still use the original margin in both directions.
    const positive=source(Buffer.concat([Buffer.alloc(n),a,Buffer.alloc(block-n)]));
    assert.deepEqual(await engineLengths(positive,source(Buffer.concat([a,b]))),
      n===radius?[n,block,block-n]:[block,block]);
    const negative=source(Buffer.concat([Buffer.alloc(block-n),b,Buffer.alloc(n)]));
    assert.deepEqual(await engineLengths(negative,source(Buffer.concat([a,b]))),
      n===radius?[block-n,block,n]:[block,block]);
  }
});

test('no previous, unshifted repeats and too many rows preserve the fixed layout',async()=>{
  const bytes=Buffer.alloc(3*block+17);
  assert.deepEqual(await engineLengths(source(bytes)),[block,block,block,17]);
  assert.deepEqual(await engineLengths(source(bytes),source(bytes)),[block,block,block,17]);
  const a=chunk(3);
  // Only the first window can match this one-block reference.
  const current=source(Buffer.concat([Buffer.alloc(31),a,Buffer.alloc(2*radius)]));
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

test('third generation preserves both inherited and newly matched full blocks',async()=>{
  // A short insertion split the middle of the previous engine. Preserve
  // both its exact prefix and the shifted suffix after another deletion.
  const a=chunk(1),b=chunk(2),c=chunk(3),d=chunk(4);
  const old=Buffer.concat([a,b,c,d]);
  const middle=Buffer.concat([a,b,Buffer.alloc(43),c,d]);
  const latest=Buffer.concat([a,b,Buffer.alloc(13),c,d]);
  const closed=[];
  function acquire(bytes,label) {
    return async()=>{
      const handle=source(bytes,2*block);
      // The parent is scanned against old and then read again by offset.
      handle.file.read=async(dst,start,n,pos)=>({bytesRead:bytes.copy(dst,start,pos,pos+n)});
      handle.file.close=async()=>{closed.push(label);};
      return handle;
    };
  }
  const parent=await anchoredSource(acquire(middle,'middle'),acquire(old,'old'))();
  assert.deepEqual(closed,['old']);
  assert.deepEqual(parent.lengths,[block,block,43,block,block]);
  assert.deepEqual(await engineLengths(source(latest),parent),[block,block,13,block,block]);
  await parent.file.close();
  assert.deepEqual(closed,['old','middle']);
});

test('parent layout rejects incorrect lengths and closes both handles on stale anchor',async()=>{
  const a=chunk(1);
  for (const lengths of [[block-1],[block+1],[block,0],['bad'],[block-1.5,1.5],{}])
    await assert.rejects(engineLengths(source(a),{...source(a),lengths}),/invalid previous engine lengths/);
  const closed=[];
  const acquire=name=>async()=>{
    const handle=source(a);
    if (name==='old') handle.sha='stale';
    handle.file.close=async()=>{closed.push(name);};
    return handle;
  };
  await assert.rejects(anchoredSource(acquire('middle'),acquire('old'))(),/previous engine changed/);
  assert.deepEqual(closed,['old','middle']);
  closed.length=0;
  await assert.rejects(anchoredSource(acquire('middle'),async()=>{throw Error('offline');})(),/offline/);
  assert.deepEqual(closed,['middle']);
});
