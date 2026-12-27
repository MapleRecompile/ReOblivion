// Local interactive diagnostic. Expose only the locked assets, in small ranges.
import {createServer} from 'node:http';
import {createReadStream} from 'node:fs';
import {open,readFile,stat} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {playStops} from './play_stops.mjs';
import {fileURLToPath} from 'node:url';
import {imageProfile} from './profile_source.mjs';

const root=fileURLToPath(new URL('../',import.meta.url));
const profile=root+'profiles/tes4-1.0.228-cb6aa2fb/';
const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE??root+'../retro-gaming-site/game/oblivion.img');
const files=Object.values(JSON.parse(await readFile(profile+'inputs.lock.json')).files).filter(x=>x.role==='playerAssets');
const config=JSON.stringify({files,imports:JSON.parse(await readFile(profile+'imports.json')),
  layout:JSON.parse(await readFile(root+'generated/post/initializers/initializers.json')).layout});
const build=JSON.parse(await readFile(root+'build/post/objects.json'));
const capture=playStops(root+'build/play-stops',build);
const wasmPath=root+'build/post/oblivion.wasm';
const identity=await stat(wasmPath,{bigint:true});
const digest=createHash('sha256');
for await (const bytes of createReadStream(wasmPath)) digest.update(bytes);
if (digest.digest('hex')!==build.wasm.sha256) throw Error('stale player Wasm');
const routes=new Map([
  ['/',[root+'web/play.html','text/html; charset=utf-8']],
  ['/vendor/d9wg.js',[root+'../v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js','text/javascript']]
]);
const port=Number(process.argv[2]??8937),host='127.0.0.1:'+port;
const server=createServer(async(req,res)=>{
  const error=code=>{res.writeHead(code);res.end();};
  res.setHeader('Cache-Control','no-store');
  res.setHeader('Cross-Origin-Resource-Policy','same-origin');
  res.setHeader('X-Content-Type-Options','nosniff');
  try {
    if (req.headers.host!==host || (req.headers.origin && req.headers.origin!=='http://'+host)) return error(403);
    const path=req.url;
    if (req.method==='POST' && (path==='/status' || path==='/unmapped') && req.headers.origin==='http://'+host) {
      let msg='';
      for await (const chunk of req) {
        msg+=chunk;
        if (msg.length>1200) return error(413);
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
    if (path==='/game.wasm') {
      // Keep old tabs on the original build even if post is replaced.
      const file=await open(wasmPath,'r');
      try {
        const current=await file.stat({bigint:true});
        if (['dev','ino','size','mtimeNs'].some(k=>current[k]!==identity[k])) {
          await file.close();
          return error(409);
        }
        res.writeHead(200,{'Content-Type':'application/wasm','Content-Length':Number(current.size),
          'X-ReOblivion-Wasm':build.wasm.sha256});
        const stream=file.createReadStream();
        res.on('close',()=>stream.destroy());
        return stream.on('error',()=>res.destroy()).pipe(res);
      } catch (e) {await file.close();throw e;}
    }
    if (path==='/profile') {res.setHeader('Content-Type','application/json');return res.end(config);}
    const match=/^\/asset\/(\d+)\/(\d+)$/.exec(path);
    if (match) {
      const file=files[+match[1]],offset=Number(match[2])*65536;
      if (!file || !Number.isSafeInteger(offset) || offset>=file.bytes) return error(416);
      const h=mount.open(file.path);
      try {
        const bytes=await mount.readAt(h,offset,Math.min(65536,file.bytes-offset));
        res.setHeader('Content-Type','application/octet-stream');
        return res.end(bytes);
      } finally {mount.close(h);}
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
