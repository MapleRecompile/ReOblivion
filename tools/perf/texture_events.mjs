// Dedicated Node trace only. Keep the simulated display; mirror the synchronous
// CPU part of the real gpuTexture upload against an inert queue, without
// retaining texture bytes or timing any GPU work.
import {registerHooks} from 'node:module';
import {readFileSync,writeFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {gpuTexture} from '../../web/gpu/texture.mjs';

export function textureEvents(now=()=>performance.now()) {
  const mirrors=new WeakMap(),events=[],checks=[];
  let frame=-1,source,converted;
  const device={createTexture:()=>({}),queue:{writeTexture(_,data) {
    converted=data!==source;
  }}};
  function record(kind,format,bytes,start) {
    events.push([frame,kind,format,bytes,Math.round((now()-start)*1e6)]);
  }
  function measure(kind,format,bytes,work) {
    if (frame===44 || bytes===0) return work();
    const start=now(),result=work();
    record(kind,format,bytes,start);
    return result;
  }
  function upload(layout,gpu,mip,rect,data,face) {
    // Do not time the mock display's own copy. The guest still owns data.
    gpu.upload(mip,rect,data,face);
    if (frame===44) return;
    if (!mirrors.has(layout)) mirrors.set(layout,gpuTexture(device,layout));
    const mirror=mirrors.get(layout);
    source=data;
    converted=undefined;
    const start=now();
    try {
      mirror.upload(mip,rect,data,face);
      if (converted===undefined) throw Error('missing writeTexture');
      record(converted?'convertUpload':'directUpload',layout.format,rect.rowBytes*rect.rows,start);
    } finally {
      source=undefined;
    }
  }
  function mark(offset) {
    if (!Number.isFinite(offset) || offset<0 || frame===44) return;
    if (offset!==frame+1) throw Error('non-consecutive walk');
    frame=offset;
    if (offset===0 || offset===44) {
      const {textures,calls}=this.stats();
      const {uploads,uploadedBytes}=textures;
      checks.push({uploads,uploadedBytes,surfaceCalls:calls['d3dx9_27.dll!D3DXLoadSurfaceFromSurface']??0});
    }
    if (offset===44) return {wasm:this.wasm,checks,events};
  }
  return {measure,mark,upload};
}

export function instrument(code,file) {
  const edits={
    walk:[['function present(offset,count,calls) {',
      'function present(offset,count,calls) { globalThis.textureProbe.mark(offset);']],
    trace:[['const runtime=createRuntime(driver,',
      'globalThis.textureProbe.stats=()=>runtime.stats(); globalThis.textureProbe.wasm=build.wasmSha256; const runtime=createRuntime(driver,']],
    texture:[
      ['gpu.upload(i%levels.length,','globalThis.textureProbe.upload(layout,gpu,i%levels.length,'],
      ['if (a.format===b.format) target.set(source);',
       "if (a.format===b.format) globalThis.textureProbe.measure('copySurface',a.format,source.length,()=>target.set(source));"]
    ],
    d3dx:[
      ['encodeBC3(data,from,target,to);',
       "globalThis.textureProbe.measure('encodeBC3',format,data.length,()=>encodeBC3(data,from,target,to));"],
      ['expandBC(data,{format,levels:[{...from,offset:0}]},target,{levels:[{...to,offset:0}]});',
       "globalThis.textureProbe.measure('decodeSurface',format,data.length,()=>expandBC(data,{format,levels:[{...from,offset:0}]},target,{levels:[{...to,offset:0}]}));"],
      ['if (compressed) expandBC(data,info,pixels,layout);',
       "if (compressed) globalThis.textureProbe.measure('expandBC',format,levels.reduce((n,l)=>n+l.size,0),()=>expandBC(data,info,pixels,layout));"],
      ['pixels.set(data.subarray(128,128+layout.bytes));',
       "globalThis.textureProbe.measure('copyBC',format,layout.bytes,()=>pixels.set(data.subarray(128,128+layout.bytes)));"],
      ['else expandPacked(data,info,pixels,layout);',
       "else globalThis.textureProbe.measure(format===bgra8?'copyBGRA':'expandPacked',format,levels.reduce((n,l)=>n+l.size,0),()=>expandPacked(data,info,pixels,layout));"],
      ['completeMips(pixels,layout.levels,levels.length);',
       "globalThis.textureProbe.measure('completeMips',bgra8,layout.levels.slice(levels.length).reduce((n,l)=>n+l.size,0),()=>completeMips(pixels,layout.levels,levels.length));"]
    ]
  };
  for (const [from,to] of edits[file]) {
    if (code.split(from).length!==2) throw Error('unexpected '+file+' at '+from);
    code=code.replace(from,to);
  }
  return code;
}

const trace=new URL('../trace.mjs',import.meta.url);
const output=process.env.REOBLIVION_TEXTURE_EVENTS;
if (output && process.argv[1]===fileURLToPath(trace)) {
  const files=new Map([[trace.href,'trace'],[new URL('./walk_blocks.mjs',import.meta.url).href,'walk'],
    [new URL('../../web/host/d3d_texture.mjs',import.meta.url).href,'texture'],
    [new URL('../../web/host/d3dx.mjs',import.meta.url).href,'d3dx']]);
  globalThis.GPUTextureUsage??={COPY_DST:2,COPY_SRC:1,TEXTURE_BINDING:4};
  const probe=textureEvents(),seen=new Set();
  let result;
  globalThis.textureProbe={...probe,mark(offset) {
    result??=probe.mark.call(this,offset);
  }};
  registerHooks({load(url,context,next) {
    const data=next(url,context);
    if (!files.has(url)) return data;
    seen.add(url);
    return {...data,source:instrument(Buffer.from(data.source).toString(),files.get(url))};
  }});
  process.once('exit',code=>{
    if (!code && result && seen.size===files.size) writeFileSync(output,JSON.stringify(result),{flag:'wx'});
  });
}

const conversions=['encodeBC3','decodeSurface','expandBC','expandPacked','completeMips','convertUpload'];
const copies=['copySurface','copyBC','copyBGRA'];
const operations=[...conversions,...copies,'directUpload'];
const formats=new Map([[21,'A8R8G8B8'],[22,'X8R8G8B8'],[23,'R5G6B5'],[26,'A4R4G4B4'],[28,'A8'],
  [32,'A8B8G8R8'],[33,'X8B8G8R8'],[50,'L8'],[81,'L16'],[114,'R32F'],[116,'A32B32G32R32F'],
  [0x31545844,'BC1'],[0x33545844,'BC2'],[0x35545844,'BC3']]);
const sum=(rows,fn)=>rows.reduce((n,row)=>n+fn(row),0);
const ms=ns=>Math.round(ns/1000)/1000;
function totals(rows) {
  const uploads=rows.filter(([,op])=>op.endsWith('Upload'));
  const detail={};
  for (const op of operations) {
    const matches=rows.filter(([,kind])=>kind===op);
    if (!matches.length) continue;
    const byFormat={};
    for (const [,,id,size] of matches) {
      const group=byFormat[formats.get(id)??String(id)]??={calls:0,bytes:0};
      group.calls++;
      group.bytes+=size;
    }
    const times=matches.map(row=>row[4]).sort((a,b)=>a-b);
    detail[op]={calls:matches.length,ms:ms(sum(times,n=>n)),maxMs:ms(times.at(-1)),
      p95Ms:ms(times[Math.ceil(times.length*.95)-1]),byFormat};
  }
  return {uploads:uploads.length,uploadedBytes:sum(uploads,row=>row[3]),
    surfaceCalls:sum(rows,([,op])=>Number(['encodeBC3','decodeSurface','copySurface'].includes(op))),
    conversionCalls:sum(rows,([,op])=>Number(conversions.includes(op))),
    conversionMs:ms(sum(rows,([,op,,,ns])=>conversions.includes(op)?ns:0)),detail};
}

export function summarize({wasm,checks,events},walk) {
  const {frames}=walk.sample;
  if (!wasm || wasm!==walk.wasm || checks.length!==2 || frames.length!==44 ||
      !frames.every(row=>Number.isSafeInteger(row.elapsedUs) && row.elapsedUs>0))
    throw Error('incomplete or mismatched walk');
  for (const [n,op,id,size,ns] of events) {
    if (!Number.isInteger(n) || n< -1 || n>=44 || !operations.includes(op) ||
        ![id,size,ns].every(x=>Number.isSafeInteger(x) && x>=0) || !size) throw Error('invalid texture event');
  }
  const before=totals(events.filter(([n])=>n<0)),all=totals(events);
  for (const [i,total] of [before,all].entries()) {
    for (const key of ['uploads','uploadedBytes','surfaceCalls'])
      if (total[key]!==checks[i][key]) throw Error('incomplete capture at '+i+' for '+key);
  }
  function section(first,end) {
    const rows=events.filter(([n])=>n>=first && n<end);
    const elapsedMs=sum(frames.slice(first,end),row=>row.elapsedUs)/1000;
    const group=totals(rows);
    return {intervals:end-first,elapsedMs,...group};
  }
  return {mode:'Node simulated display, BC enabled, CPU upload mirrored with inert GPU queue',wasm,
    movement:walk.movement,throughWalkStart:before,walk:section(0,44),afterFirst:section(1,44),
    activeIntervals:frames.flatMap((_,i)=>events.some(([n])=>n===i)?[{index:i+1,...section(i,i+1)}]:[])};
}

if (process.argv[1]===fileURLToPath(import.meta.url)) {
  const [events,walk]=process.argv.slice(2).map(path=>JSON.parse(readFileSync(path,'utf8')));
  console.log(JSON.stringify(summarize(events,walk),null,2));
}
