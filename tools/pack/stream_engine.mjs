// Local integration only. Serve one verified catalog and the associated
// engine objects. Never serve the workspace or any original game files.
import { createServer } from 'node:http';
import { createReadStream } from 'node:fs';
import { readFile, mkdtemp, rm } from 'node:fs/promises';
import { join, resolve } from 'node:path';
import { tmpdir } from 'node:os';
import { execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { zstdDecompressSync } from 'node:zlib';
import { once } from 'node:events';
import { parseArgs } from 'node:util';
import { setTimeout as delay } from 'node:timers/promises';
import assert from 'node:assert/strict';
import { createSession } from '../../web/r2/transport.mjs';
import { compileEngine } from '../../web/r2/engine.mjs';
import { ioMetrics } from '../perf/metrics.mjs';

async function measure(root,wasm,kib) {
  const release=JSON.parse(execFileSync(process.env.PYTHON ?? 'python3',
    ['-m','tools.pack.engine','--wasm',wasm,'--output',root,...(kib?['--kib',String(kib)]:[])],{encoding:'utf8'}));
  const indexPath='/catalog/'+release.catalog+'.json';
  const data=await readFile(join(root,indexPath));
  const objects=new Map(JSON.parse(data).objects.map(([id,n])=>['/engine/'+id+'.pack',n]));
  let ranges=0, maxRange=0;
  const server=createServer((req,res)=>{
    if (req.method==='GET' && req.url===indexPath) {
      res.writeHead(200,{'Content-Length':data.length});
      res.end(data);
      return;
    }
    const n=objects.get(req.url);
    const match=/^bytes=(\d+)-(\d+)$/.exec(req.headers.range??'');
    if (!n || req.method!=='GET' || !match || +match[1]>+match[2] || +match[2]>=n) {
      res.writeHead(416); res.end(); return;
    }
    const start=+match[1], end=+match[2];
    ranges++;
    maxRange=Math.max(maxRange,end-start+1);
    res.writeHead(206,{'Content-Range':'bytes '+start+'-'+end+'/'+n,'Content-Length':end-start+1});
    createReadStream(join(root,req.url),{start,end}).pipe(res);
  });
  server.listen(0,'127.0.0.1');
  await once(server,'listening');
  try {
    const base='http://127.0.0.1:'+server.address().port;
    const events=[];
    const session=createSession({pacing:{profile:'balanced'},
      async fetchImpl(url,options) {
        if (delayMs) await delay(delayMs,null,{signal:options.signal});
        return fetch(url,options);
      },
      onTransfer(kind,bytes){events.push({at:performance.now(),kind,bytes});}});
    const start=performance.now();
    const module=await compileEngine({base,release,session,readAhead,
      decodeZstd:zstdDecompressSync,createHash:()=>createHash('sha256')});
    const end=performance.now();
    const {exports:w}=await WebAssembly.instantiate(module,{});
    w.initialize_sections(); w.bind_imports(); w.enter(0x9641bc);
    assert.equal(w.run(32),2);
    assert.equal(w.pc(),0xc00670);
    const io=ioMetrics({io:{events,dropped:0},start,end});
    assert.equal(io.arrived.bytes,release.encodedBytes+release.catalogBytes);
    assert.equal(io.inFlightBytes,0);
    assert.ok(maxRange<=131072);
    return {release,profile:'balanced',node:process.version,ranges,maxRange,readAhead,delayMs,
      elapsedMs:Math.round(end-start),stop:'GetVersionExA',io};
  } finally {
    server.close();
    server.closeAllConnections();
  }
}

const {positionals,values}=parseArgs({allowPositionals:true,options:{
  'delay-ms':{type:'string',default:'0'},'ahead':{type:'string',default:'2'}
}});
if (positionals.length>1) throw Error('expected a single Wasm path');
const delayMs=Number(values['delay-ms']), readAhead=Number(values.ahead);
if (!Number.isInteger(delayMs) || delayMs<0 || delayMs>10000) throw RangeError('delay-ms');
if (![0,1,2].includes(readAhead)) throw RangeError('ahead');
const wasm=resolve(positionals[0] ?? 'build/web/oblivion.wasm');
const temp=await mkdtemp(join(tmpdir(),'reob-engine-'));
try {
  const results=[await measure(join(temp,'auto'),wasm)];
  if (results[0].release.blockBytes<1048576) results.push(await measure(join(temp,'1024'),wasm,1024));
  console.log(JSON.stringify(results,null,2));
} finally {
  await rm(temp,{recursive:true,force:true});
}
