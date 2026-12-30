// Local interactive diagnostic. Expose only the locked assets, in small ranges.
import {createServer} from 'node:http';
import {createReadStream} from 'node:fs';
import {readFile,stat} from 'node:fs/promises';
import {existsSync} from 'node:fs';
import {join} from 'node:path';
import {interactiveBuild,playBuild} from './play_build.mjs';
import {playEngine} from './play_engine.mjs';
import {audioAsset,playPacks} from './play_packs.mjs';
import {fileURLToPath} from 'node:url';
import {imageProfile} from './profile_source.mjs';

// Old launchers passed a positional profile even for interactive play.
// Only the explicit transport benchmark may throttle the local server.
const [option,simulation]=process.argv.slice(3);
const profiles=['economy','balanced','balanced-audio','fast'];
if (option==='--simulate-budget' ? !profiles.includes(simulation) :
    option!==undefined && (!profiles.includes(option) || simulation!==undefined))
  throw Error('usage: node tools/play.mjs [port] [--simulate-budget economy|balanced|balanced-audio|fast]');
const budget=option==='--simulate-budget'?simulation:undefined;
const streamer=budget?(await import('./play_wasm_stream.mjs')).createPlayStream({
  profile:budget,onError:({kind,error})=>console.error('player stream',kind,error.message)
}):null;
const root=fileURLToPath(new URL('../',import.meta.url));
const profile=root+'profiles/tes4-1.0.228-cb6aa2fb/';
const {mount,assetVersion}=await imageProfile(process.env.REOBLIVION_IMAGE??root+'../retro-gaming-site/game/oblivion.img');
const files=Object.values(JSON.parse(await readFile(profile+'inputs.lock.json')).files).filter(x=>x.role==='playerAssets');
const dispatch=process.env.REOBLIVION_PLAY_DISPATCH;
const {layout,acquire,capture,sha,zones}=await interactiveBuild(root,dispatch);
const overlay=process.env.REOBLIVION_PLAY_SIDECAR;
const scripts=overlay===undefined?null:await (await import('./perf/compact_scripts.mjs'))
  .compactScripts(root,overlay,dispatch && sha,process.env.REOBLIVION_PLAY_BATCH,
    process.env.REOBLIVION_PLAY_LOCK_CACHE==='1');
if (scripts) console.error('Using verified compact scalar sidecar scripts');
const previous=process.env.REOBLIVION_PREVIOUS_DISPATCH;
const prior=previous===undefined?null:await playBuild(root,previous);
let reference=prior?.acquire;
if (process.env.REOBLIVION_ENGINE_PARENT) {
  const {expectedEngineParent}=await import('./perf/reference_build.mjs');
  const expected=expectedEngineParent(sha,prior?.sha);
  const parent=await playBuild(root,process.env.REOBLIVION_ENGINE_PARENT);
  if (parent.sha!==expected) throw Error('wrong engine parent');
  const {anchoredSource}=await import('./engine_anchors.mjs');
  reference=anchoredSource(parent.acquire,prior.acquire);
}
const engine=playEngine(acquire,root,reference);
async function mountPacks(directory) {
  const reports=root+'reports/tes4-1.0.228-cb6aa2fb/';
  for (const name of ['packs.json','packs-sound.json','packs-sound-compact.json','packs-sound-rice.json']) {
    const release=JSON.parse(await readFile(reports+name));
    if (existsSync(join(directory,'catalog',release.catalog+'.json')))
      return playPacks(directory,files,release);
  }
  throw Error('missing verified N0 catalog');
}
const packs=process.env.REOBLIVION_PACKS===undefined?null:await mountPacks(process.env.REOBLIVION_PACKS);
if (zones) console.error('Using verified '+zones+'-zone build',sha);
else if (dispatch) console.error('Pinned dispatch trial',sha);
const sharedMusic=process.env.REOBLIVION_PLAY_SHARED_MUSIC==='1';
const config=JSON.stringify({files,assetVersion,serverBudget:budget,modManager:true,packed:packs?.packed,
  reducedLighting:process.env.REOBLIVION_PLAY_REDUCED_LIGHTING==='1'||undefined,
  backgroundPathing:process.env.REOBLIVION_PLAY_BACKGROUND_PATHING==='1'||undefined,
  reducedGraphics:process.env.REOBLIVION_PLAY_REDUCED_GRAPHICS==='1'||undefined,
  shortDistance:(process.env.REOBLIVION_PLAY_REDUCED_GRAPHICS==='1' &&
                 process.env.REOBLIVION_PLAY_SHORT_DISTANCE==='1')||undefined,
  sharedMusic:sharedMusic||undefined,
  musicResume:sharedMusic||process.env.REOBLIVION_PLAY_MUSIC_RESUME==='1'||undefined,
  musicTimer:sharedMusic||(process.env.REOBLIVION_PLAY_MUSIC_RESUME==='1' &&
              process.env.REOBLIVION_PLAY_MUSIC_TIMER==='1')||undefined,
  asyncMusicStart:process.env.REOBLIVION_PLAY_ASYNC_MUSIC==='1'||undefined,
  mergePasses:process.env.REOBLIVION_PLAY_MERGE_PASSES==='1'||undefined,
  batchPoll:process.env.REOBLIVION_PLAY_BATCH==='1'||undefined,
  imports:JSON.parse(await readFile(profile+'imports.json')),layout});
const routes=new Map([
  ['/',[root+'web/play.html','text/html; charset=utf-8']],
  ['/web/mods/manager.css',[root+'web/mods/manager.css','text/css; charset=utf-8']],
  ...['sha2.js','utils.js','_md.js','_u64.js'].map(name=>[
    '/vendor/'+name,[root+'tools/pack/worker/node_modules/@noble/hashes/'+name,'text/javascript']]),
  ['/vendor/d9wg.js',[root+'../v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js','text/javascript']]
]);
const port=Number(process.argv[2]??8937),host='127.0.0.1:'+port;
const server=createServer(async(req,res)=>{
  const error=code=>{res.writeHead(code);res.end();};
  res.setHeader('Cache-Control','no-store');
  res.setHeader('Cross-Origin-Resource-Policy','same-origin');
  if (sharedMusic) {
    res.setHeader('Cross-Origin-Opener-Policy','same-origin');
    res.setHeader('Cross-Origin-Embedder-Policy','require-corp');
  }
  res.setHeader('X-Content-Type-Options','nosniff');
  try {
    if (req.headers.host!==host || (req.headers.origin && req.headers.origin!=='http://'+host)) return error(403);
    const path=req.url==='/?mods=1'?'/':req.url;
    if (req.method==='POST' && (path==='/status' || path==='/unmapped') && req.headers.origin==='http://'+host) {
      let msg='';
      for await (const chunk of req) {
        msg+=chunk;
        if (msg.length>(path==='/status'?2048:1200)) return error(413);
      }
      if (path==='/unmapped') {
        let event;
        try {event=JSON.parse(msg);} catch {return error(400);}
        res.writeHead(await capture(event));
        return res.end();
      }
      console.log(new Date().toISOString(),JSON.stringify(msg));
      return res.end();
    }
    if (req.method!=='GET') return error(405);
    const packed=packs && path.startsWith('/packs/');
    if (packed || path.startsWith('/stream/') || path==='/vendor/zstd.mjs' || path==='/vendor/zstd.wasm') {
      const part=await (packed?packs.read:engine)(path,req.headers.range);
      if (part.range) {
        if (packed) res.setHeader('Accept-Ranges','bytes');
        res.setHeader('Content-Range',part.range);
      }
      if (part.error) return error(part.error);
      if (res.destroyed) return;
      res.setHeader('Content-Type',part.type);
      res.setHeader('Content-Length',part.bytes.length);
      if (part.range) res.statusCode=206;
      if (streamer && packed) return await streamer.pack(res,part.bytes,{priority:part.priority});
      if (streamer) return await streamer.engine(res,part.bytes);
      return res.end(part.bytes);
    }
    if (path==='/game.wasm') {
      let verified;
      try {verified=await acquire();}
      catch(e) {console.error('player build',e.message);return error(409);}
      const {file,size,sha}=verified;
      try {
        if (res.destroyed) return await file.close();
        // Revalidate this stable URL against the just-verified build, even
        // when the browser still has the previous promotion in its cache.
        const tag='"'+sha+'"';
        res.setHeader('Cache-Control','private, no-cache');
        res.setHeader('ETag',tag);
        res.setHeader('X-ReOblivion-Wasm',sha);
        if (req.headers['if-none-match']===tag) {
          await file.close();
          res.writeHead(304);
          return res.end();
        }
        res.writeHead(200,{'Content-Type':'application/wasm','Content-Length':size});
        if (streamer) return streamer.wasm(res,{file,size});
        const stream=file.createReadStream({start:0});
        res.on('close',()=>stream.destroy());
        return stream.on('error',()=>res.destroy()).pipe(res);
      } catch (e) {await file.close();throw e;}
    }
    if (path==='/profile') {res.setHeader('Content-Type','application/json');return res.end(config);}
    const match=/^\/asset\/(?:([a-f0-9]{64})\/)?(\d+)\/(\d+)$/.exec(path);
    if (match) {
      if (match[1] && match[1]!==assetVersion) return error(409);
      const file=files[+match[2]],offset=Number(match[3])*65536;
      if (!file || !Number.isSafeInteger(offset) || offset>=file.bytes) return error(416);
      const h=mount.open(file.path);
      try {
        const bytes=await mount.readAt(h,offset,Math.min(65536,file.bytes-offset));
        if (match[1]) res.setHeader('Cache-Control','private, max-age=3600');
        res.setHeader('Content-Type','application/octet-stream');
        if (streamer) {
          res.setHeader('Content-Length',bytes.byteLength);
          return await streamer.asset(res,bytes,{priority:audioAsset.test(file.path)?'blocking':'needed'});
        }
        return res.end(bytes);
      } finally {mount.close(h);}
    }
    const script=scripts?.get(path);
    if (script) {
      res.writeHead(200,{'Content-Type':'text/javascript','Content-Length':script.length});
      return res.end(script);
    }
    const module=/^\/(web\/(?:[a-z0-9_-]+\/)*[a-z0-9_-]+|third_party\/RecompCore\/web\/(?:managed|com|wait)|tools\/bink_fixture|tests\/host\/test_plugin)\.mjs$/i.test(path);
    const route=module?[root+path.slice(1),'text/javascript']:routes.get(path);
    if (!route) return error(404);
    const [file,type]=route;
    const {size}=await stat(file);
    res.writeHead(200,{'Content-Type':type,'Content-Length':size});
    createReadStream(file).on('error',()=>res.destroy()).pipe(res);
  } catch(e) {
    console.error(pathSafe(req.url),e.message);
    if (!res.headersSent) error(500);else res.destroy();
  }
});
function pathSafe(url) {return JSON.stringify(url.slice(0,120));}
server.listen(port,'127.0.0.1',()=>console.log('http://'+host+'/'));
