// Run with: node tools/perf/engine_levels.mjs BUILD_DIRECTORY [--reverse]
// No server, pack files, cache, module compilation or game startup.
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {fileURLToPath,pathToFileURL} from 'node:url';
import {promisify} from 'node:util';
import {constants,zstdCompress} from 'node:zlib';
import {playEngine} from '../play_engine.mjs';
import {wasmDecoder} from '../../web/r2/zstd.mjs';

const root=fileURLToPath(new URL('../../',import.meta.url));
const compress=promisify(zstdCompress);
const blockBytes=1<<20,rangeBytes=128<<10;
const digest=bytes=>createHash('sha256').update(bytes).digest('hex');
const ms=value=>Number(value.toFixed(3));

export async function loadDecoder() {
  // The production handler verifies both vendor digests before serving them.
  const read=playEngine(undefined,root);
  const {bytes:glue}=await read('/vendor/zstd.mjs');
  const {bytes:wasmBinary}=await read('/vendor/zstd.wasm');
  const loader=(await import('data:text/javascript;base64,'+glue.toString('base64'))).default;
  return wasmDecoder(await loader({wasmBinary,locateFile:path=>path}),blockBytes);
}

export async function measure(input,sha,level,decode) {
  const objects=[];
  let pack=createHash('sha256'),length=0,rows=[];
  function flush() {
    objects.push([pack.digest('hex'),length,rows]);
    pack=createHash('sha256');
    length=0;
    rows=[];
  }
  const verified=createHash('sha256');
  let encode=0,decodeTime=0,encoded=0,ranges=0,rawBlocks=0;
  const params={[constants.ZSTD_c_compressionLevel]:level};
  for(let start=0;start<input.length;start+=blockBytes) {
    const raw=input.subarray(start,start+blockBytes);
    const before=performance.now();
    const compressed=await compress(raw,{params});
    encode+=performance.now()-before;
    const codec=Number(compressed.length<raw.length);
    const stored=codec?compressed:raw;
    if(!codec) rawBlocks++;
    if(length+stored.length>16*blockBytes) flush();
    rows.push([stored.length,codec,digest(stored),digest(raw)]);
    pack.update(stored);
    length+=stored.length;
    encoded+=stored.length;
    // compileEngine requests ranges independently for each block, so a
    // short last range cannot be reused by the next block in the same pack.
    ranges+=Math.ceil(stored.length/rangeBytes);
    let restored=stored;
    if(codec) {
      const at=performance.now();
      restored=decode(stored,{maxOutputLength:raw.length});
      decodeTime+=performance.now()-at;
    }
    assert.ok(raw.equals(restored),`level ${level}, bad block at ${start}`);
    verified.update(restored);
  }
  flush();
  assert.equal(verified.digest('hex'),sha);
  const catalog=Buffer.from(JSON.stringify({schema:1,blockBytes,bytes:input.length,sha256:sha,objects}));
  assert.ok(catalog.length<=65536,'catalog too large for engine loader');
  return {level,encoded,ranges,packs:objects.length,rawBlocks,catalogBytes:catalog.length,
    requested:512+catalog.length+encoded,catalog:digest(catalog),encodeMs:ms(encode),decodeMs:ms(decodeTime)};
}

async function benchmark(dir,reverse) {
  const record=JSON.parse(await readFile(join(dir,'objects.json'),'utf8'));
  const input=await readFile(join(dir,'oblivion.wasm'));
  const sha=digest(input);
  assert.equal(record.wasm.path,'oblivion.wasm');
  assert.equal(record.wasm.sha256,sha);
  assert.ok(input.length>=8 && input.length<=400*blockBytes);
  const decode=await loadDecoder(),levels=[1,3,5,8,12];
  // Warm both codecs on synthetic data before either order.
  const fixture=Buffer.alloc(blockBytes);
  await measure(fixture,digest(fixture),1,decode);
  const rows=[];
  for(const level of reverse?levels.reverse():levels)
    rows.push(await measure(input,sha,level,decode));
  return {sha,node:process.version,zstd:process.versions.zstd,bytes:input.length,blockBytes,rangeBytes,
    blocks:Math.ceil(input.length/blockBytes),decoder:'web/r2/zstd.mjs wasmDecoder',rows};
}

if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const [, ,dir,option]=process.argv;
  assert.ok(dir && (process.argv.length===3 || (process.argv.length===4 && option==='--reverse')),
    'usage: node tools/perf/engine_levels.mjs BUILD_DIRECTORY [--reverse]');
  console.log(JSON.stringify(await benchmark(dir,option==='--reverse'),null,2));
}
