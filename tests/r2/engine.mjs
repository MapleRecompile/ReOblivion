import { test } from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { createSession } from '../../web/r2/transport.mjs';
import { compileEngine } from '../../web/r2/engine.mjs';

const digest=b=>createHash('sha256').update(b).digest('hex');
function setup({corrupt=false,badWhole=false,gap=false}={}) {
  const payload=Uint8Array.of(0,97,115,109,1,0,0,0);
  const hash=digest(payload);
  const whole=badWhole ? '0'.repeat(64) : hash;
  const data=JSON.stringify({schema:1,bytes:8,sha256:whole,blockBytes:262144,
    objects:[[hash,gap?9:8,[[8,0,hash,hash]]]]});
  const release={catalog:digest(data),catalogBytes:data.length,wasmBytes:8,wasmSha256:whole};
  const session=createSession({fetchImpl:async(url,{headers})=>{
    if(url.endsWith('.json')) return new Response(data);
    assert.equal(headers.Range,'bytes=0-7');
    if (corrupt) payload[0]=1;
    return new Response(payload,{status:206,headers:{'Content-Range':'bytes 0-7/8'}});
  }});
  return compileEngine({session,base:'https://example.invalid',release,createHash:()=>createHash('sha256')});
}

test('stream a valid Wasm module only after all checks',async()=>{
  assert.ok(await setup() instanceof WebAssembly.Module);
  await assert.rejects(setup({corrupt:true}),/digest/);
  await assert.rejects(setup({badWhole:true}),/whole module/);
  await assert.rejects(setup({gap:true}),/gap/);
});

// Five chunks of one valid custom section. A one-byte token per chunk
// lets the test control arrival order independently of decompression.
function pipeline(readRange,decoded,signal,readAhead) {
  const block=262144, bytes=new Uint8Array(5*block);
  const length=bytes.length-12;
  bytes.set([0,97,115,109,1,0,0,0,0,128|(length&127),128|((length>>7)&127),length>>14]);
  const tokens=Uint8Array.of(0,1,2,3,4);
  const chunks=Array.from(tokens,i=>bytes.subarray(i*block,(i+1)*block));
  const rows=chunks.map((part,i)=>[1,1,digest(Uint8Array.of(i)),digest(part)]);
  const whole=digest(bytes);
  const catalog=new TextEncoder().encode(JSON.stringify({schema:1,bytes:bytes.length,sha256:whole,
    blockBytes:block,objects:[[digest(tokens),tokens.length,rows]]}));
  const release={catalog:digest(catalog),catalogBytes:catalog.length,wasmBytes:bytes.length,wasmSha256:whole};
  const session={manifests:new Map(),transport:{readManifest:async()=>catalog,readRange}};
  return compileEngine({session,base:'/',release,signal,readAhead,createHash:()=>createHash('sha256'),
    decodeZstd:([i])=>{decoded.push(i);return chunks[i];}});
}

test('engine overlaps at most two future blocks and decodes in stream order',{timeout:3000},async()=>{
  const reads=[],decoded=[];
  let releaseHead;
  const next=pipeline(async(url,start,end,total,{priority})=>{
    reads.push(start);
    assert.equal(priority,'blocking');
    assert.equal(end,start+1);
    assert.equal(total,5);
    if (!start) await new Promise(resolve=>{releaseHead=resolve;});
    if (start===2) setImmediate(()=>{
      assert.deepEqual(reads,[0,1,2]);
      assert.deepEqual(decoded,[]);
      releaseHead();
    });
    return Uint8Array.of(start);
  },decoded);
  assert.ok(await next instanceof WebAssembly.Module);
  assert.deepEqual(reads,[0,1,2,3,4]);
  assert.deepEqual(decoded,reads);
});

test('corrupt future block aborts a stalled head without decoding or fetching more',{timeout:3000},async()=>{
  const reads=[],decoded=[],cancelled=[];
  const next=pipeline(async(url,start,end,total,{signal})=>{
    reads.push(start);
    if (start===2) return Uint8Array.of(42);
    return new Promise((resolve,reject)=>signal.addEventListener('abort',()=>{
      cancelled.push(start);
      reject(signal.reason);
    },{once:true}));
  },decoded);
  await assert.rejects(next,/engine digest mismatch/);
  assert.deepEqual(reads,[0,1,2]);
  assert.deepEqual(cancelled,[0,1]);
  assert.deepEqual(decoded,[]);
});

test('serial control waits for each decode and larger windows are rejected',async()=>{
  const decoded=[];
  const read=async(url,start)=>{
    assert.equal(start,decoded.length);
    return Uint8Array.of(start);
  };
  await pipeline(read,decoded,undefined,0);
  assert.equal(decoded.length,5);
  for (const n of [-1,1.5,3]) await assert.rejects(pipeline(read,[],undefined,n),/readAhead/);
});

test('caller cancellation stops all outstanding engine requests',{timeout:3000},async()=>{
  const controller=new AbortController(),reads=[],decoded=[];
  const next=pipeline(async(url,start,end,total,{signal})=>{
    reads.push(start);
    if (start===2) queueMicrotask(()=>controller.abort());
    return new Promise((resolve,reject)=>signal.addEventListener('abort',()=>reject(signal.reason),{once:true}));
  },decoded,controller.signal);
  await assert.rejects(next,{name:'AbortError'});
  assert.deepEqual(reads,[0,1,2]);
  assert.deepEqual(decoded,[]);
});
