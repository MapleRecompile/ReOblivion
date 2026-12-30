// Run from the repository root. Use a temporary local port and destroy only
// the test process. Capture sizes and times without writing game bytes.
import {spawn} from 'node:child_process';
import {once} from 'node:events';
import {createHash} from 'node:crypto';
import {interactiveBuild} from './play_build.mjs';
import assert from 'node:assert/strict';

const port=process.argv[2]??'18963',base='http://127.0.0.1:'+port+'/';
const {sha}=await interactiveBuild(process.cwd(),process.env.REOBLIVION_PLAY_DISPATCH);
const proc=spawn(process.execPath,['tools/play.mjs',port,'--simulate-budget','balanced'],{stdio:['ignore','pipe','inherit']});
const exited=once(proc,'exit');
try {
  const start=await Promise.race([once(proc.stdout,'data'),exited]);
  assert.equal(String(start[0]).trim(),base);
  const {files,assetVersion,serverBudget}=await fetch(base+'profile').then(r=>r.json());
  assert.equal(serverBudget,'balanced');
  const id=files.findIndex(f=>f.bytes>=65536*32);
  assert.ok(id>=0);
  const url=base+'game.wasm';
  const stopped=await fetch(url);
  await stopped.body.cancel();
  const begin=performance.now(),payload=[];
  const count=n=>payload.push([performance.now()-begin,n]);
  const response=await fetch(url);
  assert.equal(response.status,200);
  const etag=response.headers.get('etag');
  assert.equal(etag,'"'+sha+'"');
  const bytes=Number(response.headers.get('content-length'));
  async function pages() {
    for (let i=0;i<32;i++) {
      const res=await fetch(base+'asset/'+assetVersion+'/'+id+'/'+i);
      assert.equal(res.status,200);
      const data=await res.arrayBuffer();
      count(data.byteLength);
      assert.equal(data.byteLength,65536);
    }
    return performance.now()-begin;
  }
  const hash=createHash('sha256');
  async function moduleBody() {
    for await (const chunk of response.body) {count(chunk.length);hash.update(chunk);}
    return performance.now()-begin;
  }
  const [pageMs,wasmMs]=await Promise.all([pages(),moduleBody()]);
  const digest=hash.digest('hex');
  assert.equal(digest,sha);
  assert.ok(pageMs<wasmMs);
  const total=payload.reduce((sum,[,n])=>sum+n,0);
  assert.equal(total,bytes+32*65536);
  assert.ok(wasmMs>=(total-65536)*1000/2097152);
  const warm=await fetch(url,{headers:{'if-none-match':etag}});
  assert.equal(warm.status,304);
  assert.equal(warm.body,null);
  function peak(ms) {
    let start=0,sum=0,max=0;
    for(const [at,n] of payload) {
      sum+=n;
      while(payload[start][0]<=at-ms) sum-=payload[start++][1];
      max=Math.max(max,sum);
    }
    return max;
  }
  console.log(JSON.stringify({mode:'local HTTP, balanced, Wasm plus 32 pages, one cancelled client',
    wasmSha256:digest,bytes,total,pageMs,wasmMs,peak100ms:peak(100),peak1s:peak(1000),
    revalidated:warm.status},null,2));
} finally {proc.kill();await exited;}
