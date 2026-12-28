// Optional stress run. A virtual request clock and in-memory backing store
// exercise a working set larger than the 2,048-page game LRU without sockets.
import assert from 'node:assert/strict';
import {assets} from '../../web/play-assets.mjs';
import {pacedReader} from '../../web/play-pacing.mjs';
import {playerPageCache} from '../../web/play-page-cache.mjs';

const page=65536,pages=235*16,version='1'.repeat(64),rows=new Map();
const files=[{path:'Data/Synthetic.bsa',bytes:page*pages}];
async function run(warm) {
  const pageCache=playerPageCache(version,{
    open:()=>({get:key=>structuredClone(rows.get(key)),put:record=>{rows.set(record.key,record);}}),
    estimate:()=>({quota:2**30,usage:rows.size*page})
  });
  let clock=0;
  const request=async url=>{
    if (warm) throw Error('unexpected network read '+url);
    const bytes=new Uint8Array(page),id=Number(url.split('/').at(-1));
    new DataView(bytes.buffer).setUint32(0,id,true);
    return new Response(bytes);
  };
  const reader=pacedReader(request,version,{pageCache,clock:()=>clock+=125});
  reader.windowPages=3;
  const mount=assets(files,request,2048,version,reader);
  for (let i=0;i<pages;i+=2) {
    const pair=await mount.readAt(files[0].path,i*page,2*page);
    const view=new DataView(pair.buffer);
    assert.equal(view.getUint32(0,true),i);
    assert.equal(view.getUint32(page,true),i+1);
    // Simulate idle intervals without benchmarking actual storage or I/O.
    if ((i+2)%48===0) await reader.flushPages();
  }
  await reader.flushPages();
  const {received,pages:resident,pace}=mount.stats();
  assert.equal(received,pages*page);
  assert.equal(resident,2048);
  assert.equal(pace.requested,warm?0:received);
  assert.equal(pace.disk.bytes,warm?received:0);
  assert.equal(pace.disk.hits,warm?pages:0);
  assert.equal(pace.disk.written,warm?0:pages);
  assert.equal(pace.disk.invalid+pace.disk.dropped+pace.disk.queued,0);
  return {received,resident,requested:pace.requested,...pace.disk};
}
console.log(JSON.stringify({cold:await run(false),warm:await run(true)}));
