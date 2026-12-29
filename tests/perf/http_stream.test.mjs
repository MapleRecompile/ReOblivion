import assert from 'node:assert/strict';
import test from 'node:test';
import {createHash} from 'node:crypto';
import {playEngine} from '../../tools/play_engine.mjs';
import {checkStream} from '../../tools/perf/http_stream.mjs';

const file=Buffer.from('0061736d01000000010401600000030201000707010372756e00000a040102000b','hex');
const sha=createHash('sha256').update(file).digest('hex');
const profile={assetVersion:'1'.repeat(64),serverBudget:'balanced-audio',
  files:[{path:'Data/Oblivion - Sounds.bsa',bytes:65536*4}]};

test('one paced engine and three sound pages survive a fresh Worker message session',async()=>{
  const route=playEngine(async()=>({sha,size:file.length,file:{
    async read(out,start,length,pos){return {bytesRead:file.copy(out,start,pos,pos+length)};},
    async close(){}
  }}));
  const seen=[];
  const result=await checkStream(profile,sha,async(url,init)=>{
    const response=(buffer,range)=>new Response(buffer,{status:range?206:200,
      headers:{'Content-Length':String(buffer.length),...(range?{'Content-Range':range}:{})}});
    if (url.startsWith('/asset/')) {
      seen.push(url);
      return response(Buffer.alloc(65536,Number(url.at(-1))+1));
    }
    const part=await route(url,init.headers.Range);
    return response(part.bytes,part.range);
  });
  assert.deepEqual(seen.sort(),[0,1,2].map(i=>'/asset/'+profile.assetVersion+'/0/'+i));
  assert.equal(result.warm.pages,0);
  assert.equal(result.cold.pages,3);
  assert.equal(result.cold.requested-result.warm.requested,196608+result.cold.engine.encoded);
});

test('stream check rejects mismatched budget or missing version before requesting bytes',async()=>{
  for(const bad of [{serverBudget:'balanced'},{assetVersion:'bad'},{files:[]}])
    await assert.rejects(checkStream({...profile,...bad},sha,()=>assert.fail('unexpected request')),
      error=>error.code==='ERR_ASSERTION' && !error.message.includes('unexpected request'));
});
