import { storageFixture } from './fixtures/storage.mjs';
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { zstdCompressSync, zstdDecompressSync } from 'node:zlib';
import { createSession } from '../../web/r2/transport.mjs';
import { openEngineCache } from '../../web/r2/engine_cache.mjs';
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
function pipeline(readRange,decoded,signal,readAhead,openCache) {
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
  return compileEngine({session,base:'/',release,signal,readAhead,openCache,createHash:()=>createHash('sha256'),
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

test('persistent engine blocks survive a fresh session and repair only damaged ranges',async()=>{
  const {storage,files}=storageFixture();
  const run=async()=>{
    const ranges=[], decoded=[];
    const module=await pipeline(async(url,start)=>{
      ranges.push(start);
      return Uint8Array.of(start);
    },decoded,undefined,2,jobs=>openEngineCache(jobs,storage));
    assert.ok(module instanceof WebAssembly.Module);
    assert.deepEqual(decoded,[0,1,2,3,4]);
    return ranges.sort();
  };
  assert.deepEqual(await run(),[0,1,2,3,4]);
  assert.equal(files.size,5);
  assert.deepEqual(await run(),[]);
  const key=n=>digest(Uint8Array.of(n))+'.1';
  files.get(key(1))[0]^=1;
  files.set(key(2),new Uint8Array(2));
  files.delete(key(4));
  assert.deepEqual(await run(),[1,2,4]);
  assert.deepEqual(await run(),[]);
});

test('unavailable storage, low quota and write failure leave verified streaming usable',async()=>{
  const {storage,files,fail}=storageFixture();
  const run=()=>pipeline(async(url,start)=>Uint8Array.of(start),[],undefined,2,
    jobs=>openEngineCache(jobs,storage));
  assert.equal(await openEngineCache([],{}),null);
  const original=storage.estimate;
  storage.estimate=async()=>({quota:32*1024*1024,usage:1});
  assert.ok(await run() instanceof WebAssembly.Module);
  assert.equal(files.size,0);
  storage.estimate=original;
  fail(1);
  assert.ok(await run() instanceof WebAssembly.Module);
  assert.equal(files.size,0);
  assert.ok(await run() instanceof WebAssembly.Module);
  assert.equal(files.size,5);
});

test('engine cache trims only stale block names when new blocks need space',async()=>{
  const {storage,files}=storageFixture();
  const size=1024*1024;
  for (let i=0;i<64;i++) files.set(digest(String(i))+'.'+size,null);
  files.set('unknown',null);
  const keep={encoded:digest('0'),size};
  const extra={encoded:digest('new'),size};
  await openEngineCache([keep,extra],storage);
  assert.equal(files.size,64);
  assert.ok(files.has(keep.encoded+'.'+size));
  assert.ok(files.has('unknown'));
  storage.getDirectory=async()=>{throw Error('unavailable');};
  assert.equal(await openEngineCache([keep],storage),null);
});

// A custom section containing 1024 bytes. Split the Wasm header and its
// section across raw and compressed chunks with distinct decoded lengths.
function variable({version=0,edit=()=>{},openCache,read=()=>{},decode=zstdDecompressSync}={}) {
  const bytes=new Uint8Array(1036);
  bytes.set([0,97,115,109,1,0,0,0,0,129,8,0]);
  bytes[100]=version;
  bytes[1024]=17;
  const cuts=[0,7,13,313,bytes.length];
  const parts=[],rows=[];
  for(let i=1;i<cuts.length;i++) {
    const raw=bytes.subarray(cuts[i-1],cuts[i]);
    const packed=zstdCompressSync(raw);
    const compressed=packed.length<raw.length;
    const stored=compressed?packed:raw;
    parts.push(stored);
    rows.push([stored.length,+compressed,digest(stored),digest(raw),raw.length]);
  }
  const pack=Buffer.concat(parts);
  const meta={schema:2,bytes:bytes.length,sha256:digest(bytes),blockBytes:1048576,
    objects:[[digest(pack),pack.length,rows]]};
  edit(meta,rows);
  const catalog=new TextEncoder().encode(JSON.stringify(meta));
  const release={catalog:digest(catalog),catalogBytes:catalog.length,wasmBytes:meta.bytes,wasmSha256:meta.sha256};
  const session={manifests:new Map(),transport:{
    readManifest:async()=>catalog,
    readRange:async(url,start,end,total)=>{
      assert.equal(total,pack.length);
      read(start);
      return pack.subarray(start,end);
    }
  }};
  return compileEngine({session,base:'/stream',release,openCache,decodeZstd:decode,
    createHash:()=>createHash('sha256')});
}

test('schema 2 compiles uneven chunks and reuses verified cache across releases',async()=>{
  const {storage,files}=storageFixture();
  async function load(version) {
    const ranges=[],limits=[];
    const module=await variable({version,read:start=>ranges.push(start),
      openCache:jobs=>openEngineCache(jobs,storage),
      decode:(data,opts)=>{
        limits.push(opts.maxOutputLength);
        return zstdDecompressSync(data,opts);
      }});
    const [section]=WebAssembly.Module.customSections(module,'');
    assert.equal(section.byteLength,1024);
    assert.equal(new Uint8Array(section)[88],version);
    assert.deepEqual(limits,[300,723]);
    return ranges.sort((a,b)=>a-b);
  }
  const cold=await load(0);
  assert.equal(cold.length,4);
  assert.equal(files.size,4);
  assert.deepEqual(await load(0),[]);
  assert.deepEqual(await load(1),[13]);
  assert.deepEqual(await load(1),[]);
  const key=[...files.keys()].find(name=>name.endsWith('.7'));
  files.get(key)[0]^=1;
  assert.deepEqual(await load(1),[0]);
});

test('mixed schemas and invalid decoded lengths fail before cache or range access',async()=>{
  const unexpected=()=>assert.fail('invalid jobs escaped metadata checks');
  for(const edit of [
    meta=>{meta.schema=3;},
    meta=>{meta.schema=1;},
    (_,rows)=>rows.at(-1).pop(),
    (_,rows)=>rows.at(-1).push(123),
    (_,rows)=>{rows[1]=null;},
    (_,rows)=>{rows[0][4]=8;},
    (_,rows)=>{rows[2][4]=299;},
    (_,rows)=>{rows[2][4]=301;},
    (meta,rows)=>{meta.bytes=2<<20;rows[2][4]=meta.blockBytes+1;},
    ...[0,-1,1.5,'300',null,Number.MAX_SAFE_INTEGER+1].map(value=>(_,rows)=>{rows[2][4]=value;})
  ]) await assert.rejects(variable({edit,openCache:unexpected,read:unexpected}),/engine (metadata|chunk)|incomplete engine/);
});

test('schema 2 retains encoded, decoded, length and whole module checks',async()=>{
  for(const index of [2,3])
    await assert.rejects(variable({edit:(_,rows)=>{rows[2][index]='0'.repeat(64);}}),/engine digest mismatch/);
  await assert.rejects(variable({decode:(data,opts)=>zstdDecompressSync(data,opts).subarray(1)}),/engine length/);
  await assert.rejects(variable({edit:meta=>{meta.sha256='0'.repeat(64);}}),/whole module digest mismatch/);
});
