// Optional local /stream/ routes. Reproduce the N2 wire format lazily from
// the handle verified by playBuild, retaining one compressed snapshot only.
import {createHash} from 'node:crypto';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {promisify} from 'node:util';
import * as zlib from 'node:zlib';

const blockBytes=1<<20;
const digest=data=>createHash('sha256').update(data).digest('hex');
const vendors=[
  ['zstd.mjs','3aa8e8b3dc2f359ba973d02e18f874b1cb647c78aad553a21143ade68bc86138'],
  ['zstd.wasm','f0d53cab811262b0bdfef3e3633e5674393a3338440ba75ae846c7e27af6e004']
];

export async function decoder(root) {
  const paths=process.env.REOBLIVION_ZSTD_DIR?[process.env.REOBLIVION_ZSTD_DIR]:[
    join(root,'../retro-gaming-site/remaple/client'),join(root,'../Battlefield2_Recompile/build/m1/site/client')];
  for (const dir of paths) {
    const files=new Map();
    for (const [name,hash] of vendors) {
      const bytes=await readFile(join(dir,name)).catch(()=>null);
      if (!bytes || digest(bytes)!==hash) break;
      files.set('/vendor/'+name,bytes);
    }
    if (files.size===vendors.length) return files;
  }
  throw Error('missing verified Zstd decoder, set REOBLIVION_ZSTD_DIR');
}

async function pack(current,previous) {
  const {file,sha,size}=current;
  if (!Number.isSafeInteger(size) || size<8 || size>400*blockBytes) throw RangeError('engine size');
  const lengths=[];
  if (previous) {
    const old=await previous();
    try {
      const {engineLengths}=await import('./engine_anchors.mjs');
      const measured=await engineLengths(current,old);
      if (old.lengths) {
        const {pairedBlockLengths}=await import('./perf/reference_build.mjs');
        lengths.push(...pairedBlockLengths(sha,old.sha,measured));
      } else lengths.push(...measured);
    } finally {await old.file.close();}
    if (lengths.length>400 || lengths.some(n=>!Number.isSafeInteger(n) || n<1 || n>blockBytes) ||
        lengths.reduce((sum,n)=>sum+n,0)!==size) throw Error('invalid engine anchor lengths');
  } else {
    for (let pos=0;pos<size;pos+=blockBytes) lengths.push(Math.min(blockBytes,size-pos));
  }
  // Keep the original wire format byte-for-byte for ordinary fixed blocks.
  const schema=lengths.some((n,i)=>i+1<lengths.length && n!==blockBytes)?2:1;
  const compress=promisify(zlib.zstdCompress),hash=createHash('sha256');
  const objects=[],packs=new Map();
  let parts=[],rows=[],length=0;
  function flush() {
    const data=Buffer.concat(parts),id=digest(data);
    packs.set('/stream/engine/'+id+'.pack',data);
    objects.push([id,length,rows]);
    parts=[];rows=[];length=0;
  }
  // The first request builds a snapshot. Bound compression to two libuv
  // jobs and keep the file reads, digest and catalog order deterministic.
  const options={params:{[zlib.constants.ZSTD_c_compressionLevel]:8}};
  for (let start=0,index=0;index<lengths.length;) {
    const batch=[];
    while (batch.length<2 && index<lengths.length) {
      const bytes=Buffer.allocUnsafe(lengths[index++]);
      for (let n=0;n<bytes.length;) {
        const {bytesRead}=await file.read(bytes,n,bytes.length-n,start+n);
        if (!bytesRead) throw Error('truncated engine');
        n+=bytesRead;
      }
      start+=bytes.length;
      hash.update(bytes);
      batch.push(bytes);
    }
    const results=await Promise.all(batch.map(bytes=>compress(bytes,options)));
    for (const [i,bytes] of batch.entries()) {
      const encoded=results[i];
      const codec=+(encoded.length<bytes.length),stored=codec?encoded:bytes;
      if (length+stored.length>16*blockBytes) flush();
      const row=[stored.length,codec,digest(stored),digest(bytes)];
      if (schema===2) row.push(bytes.length);
      rows.push(row);
      parts.push(stored);
      length+=stored.length;
    }
  }
  if (hash.digest('hex')!==sha) throw Error('engine changed while packing');
  flush();
  const data=Buffer.from(JSON.stringify({schema,blockBytes,bytes:size,sha256:sha,objects}));
  if (data.length>65536) throw RangeError('engine catalog size');
  const catalog=digest(data),catalogPath='/stream/catalog/'+catalog+'.json';
  // Fixed size so that even this first request needs a permit.
  const release=Buffer.from(JSON.stringify({blockBytes,wasmBytes:size,wasmSha256:sha,catalog,
    catalogBytes:data.length}).padEnd(512));
  return {sha,release,catalogPath,data,packs};
}

export function playEngine(acquire,root,previous) {
  let active,pending,modules;
  async function refresh() {
    const verified=await acquire();
    try {
      if (active?.sha!==verified.sha) active=await pack(verified,previous);
      return active.release;
    } finally {await verified.file.close();}
  }
  return async function read(path,range) {
    if (path==='/vendor/zstd.mjs' || path==='/vendor/zstd.wasm') {
      modules??=await decoder(root);
      return {bytes:modules.get(path),type:path.endsWith('.mjs')?'text/javascript':'application/wasm'};
    }
    if (path==='/stream/release.json') {
      pending??=refresh().finally(()=>{pending=undefined;});
      return {bytes:await pending,type:'application/json'};
    }
    if (path===active?.catalogPath) return {bytes:active.data,type:'application/json'};
    const data=active?.packs.get(path);
    if (!data) return {error:409};
    const match=/^bytes=(\d+)-(\d+)$/.exec(range??'');
    if (!match) return {error:416};
    const start=Number(match[1]),end=Number(match[2]);
    if (end>=data.length || end<start || end-start>=131072) return {error:416};
    return {bytes:data.subarray(start,end+1),type:'application/octet-stream',
      range:'bytes '+start+'-'+end+'/'+data.length};
  };
}
