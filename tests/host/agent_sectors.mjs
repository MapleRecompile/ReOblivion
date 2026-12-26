// Use two sectors so the walkers must advance across a sector boundary.
// Tag 0 skips an entry and tag 1 terminates before the trailing poison.
import assert from 'node:assert/strict';
import {w,r,bytes,get,put,dest} from './stream_fixture.mjs';

const track=dest,list=dest+64,first=dest+128,second=first+256;
const agent=second+256,info=agent+128,dispatcher=info+128;
put(track,list);
put(list,first);
put(list+4,second);
put(info,dispatcher);
put(agent,0xa4df90);
put(dispatcher+52+0x16b0,0x81d200);
put(dispatcher+52+0x16b4,0x81d220);
const records=[first+16,first+64,first+112,second+16,second+64,second+112,second+160];
const tags=[0,2,4,3,5,6,1];
for (const timed of [false,true]) {
  const oldTime=0x3f800000,newTime=0x40000000;
  bytes.fill(0xcd,first,agent);
  put(first,144);
  put(second,192);
  for (const [i,p] of records.entries()) {
    put(p,tags[i]|0x30000100);
    put(p+4,agent);
    put(p+12,tags[i]===5?0:oldTime);
  }
  w.enter(timed?0x826d90:0x826cc0);
  const sp=r[4];
  const args=timed?[track,oldTime,newTime,info]:[track,info];
  args.forEach((v,i)=>put(sp+4+4*i,v));
  let status=0;
  const seen=[];
  for (let i=0;!status && i<512;i++) {
    if (w.pc()===(timed?0x81d220:0x81d200)) {
      const p=get(r[4]+4);
      seen.push(bytes[p]);
      assert.equal(get(r[4]+8),p+([4,5].includes(bytes[p])?32:16));
      assert.equal(get(r[4]+(timed?20:12)),info);
    }
    status=w.run(1);
  }
  assert.deepEqual([status,r[4]],[1,sp+4],w.pc().toString(16));
  assert.deepEqual(seen,[2,4,3,5,6]);
  for (const [i,p] of records.entries()) {
    const extended=tags[i]===4 || tags[i]===5;
    assert.equal(get(p+12),extended?(timed && tags[i]===4?newTime:0xbf800000):oldTime);
    for (let j=16;j<48;j+=4) assert.equal(get(p+j),extended && !timed && j<32?0:0xcdcdcdcd);
  }
}
console.log('seven sector tags, cross-sector callbacks, cached time updates and resets passed');
