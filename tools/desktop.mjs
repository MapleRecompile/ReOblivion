// The public player reads only the locked installation files. No image or Python runtime.
import {createHash} from 'node:crypto';
import {open,readFile,readdir,realpath} from 'node:fs/promises';
import {join,resolve} from 'node:path';
import {fileURLToPath} from 'node:url';
import {mountReadOnly,relative} from '../web/vfs/readonly.mjs';
import {playEngine} from './play_engine.mjs';
import {servePlayer} from './play_server.mjs';
import {playStops} from './play_stops.mjs';

const root=fileURLToPath(new URL('../',import.meta.url));
const hash=()=>createHash('sha256');
async function identity(file) {
  const s=await file.stat({bigint:true});
  if (!s.isFile()) throw Error('Expected a regular file');
  return [s.dev,s.ino,s.size,s.mtimeNs,s.ctimeNs].join('/');
}

async function verify(file,expected,name) {
  const before=await identity(file);
  const digest=hash();
  for await (const part of file.createReadStream({start:0,autoClose:false,highWaterMark:1<<20}))
    digest.update(part);
  if (digest.digest('hex')!==expected || await identity(file)!==before)
    throw Error('SHA-256 mismatch: '+name);
  return before;
}

// Resolve FAT-style names case-insensitively once. Keep verified handles across reads.
async function installation(directory,files) {
  const base=await realpath(directory),entries=new Map(),handles=new Map();
  for (const row of files) {
    let path=base;
    for (const part of relative(row.path).split('/')) {
      if (!entries.has(path)) entries.set(path,await readdir(path,{withFileTypes:true}));
      const matches=entries.get(path).filter(e=>e.name.toLowerCase()===part.toLowerCase());
      if (matches.length!==1 || matches[0].isSymbolicLink())
        throw Error('Missing, ambiguous or linked game file: '+row.path);
      path=join(path,matches[0].name);
    }
    if (await realpath(path)!==path) throw Error('Unexpected path: '+row.path);
    const file=await open(path,'r');
    handles.set(row.path,{file});
    const stat=await file.stat();
    if (!stat.isFile() || stat.size!==row.bytes) throw Error('Wrong file size: '+row.path);
  }
  console.log('Verifying '+files.length+' game files…');
  for (const row of files) {
    const h=handles.get(row.path);
    h.id=await verify(h.file,row.sha256,row.path);
  }
  const source={files,async readAt(name,offset,n) {
    const {file,id}=handles.get(name);
    if (await identity(file)!==id) throw Error('File changed, restart the player: '+name);
    const bytes=Buffer.alloc(n);
    let done=0;
    while (done<n) {
      const {bytesRead}=await file.read(bytes,done,n-done,offset+done);
      if (!bytesRead) throw Error('Short read: '+name);
      done+=bytesRead;
    }
    return bytes;
  }};
  return mountReadOnly([{id:'base',source}],1);
}

async function main() {
  if (Number(process.versions.node.split('.')[0])<24) throw Error('Install Node.js 24 or newer.');
  const port=Number(process.env.REOBLIVION_PORT??8937);
  if (!Number.isInteger(port) || port<1 || port>65535) throw Error('Invalid REOBLIVION_PORT');
  const build=join(root,'build/web');
  const {files,layout,imports,profile,wasm}=JSON.parse(await readFile(join(build,'player.json')));
  const directory=resolve(process.env.REOBLIVION_GAME_DIR || join(root,'oblivion'));
  let mount;
  try {mount=await installation(directory,files);}
  catch(error) {
    throw Error(error.message+'\nUse English Oblivion 1.0.228. Put Data/ and Oblivion_default.ini in '+
      directory+' or set REOBLIVION_GAME_DIR to your installation folder.');
  }
  const assetVersion=hash().update(JSON.stringify([profile,files,65536])).digest('hex');
  let verified;
  async function acquire() {
    const file=await open(join(build,'oblivion.wasm'),'r');
    try {
      if (!verified) verified=await verify(file,wasm.sha256,'oblivion.wasm');
      if (await identity(file)!==verified) throw Error('Engine changed. Restart the player.');
      return {file,sha:wasm.sha256,size:(await file.stat()).size};
    } catch (error) {await file.close();throw error;}
  }
  await (await acquire()).file.close();
  process.env.REOBLIVION_ZSTD_DIR=join(root,'vendor');
  const routes=new Map([
    ['/',[root+'web/play.html','text/html; charset=utf-8']],
    ['/web/mods/manager.css',[root+'web/mods/manager.css','text/css; charset=utf-8']],
    ...['sha2.js','utils.js','_md.js','_u64.js','d9wg.js'].map(name=>
      ['/vendor/'+name,[root+'vendor/'+name,'text/javascript']])
  ]);
  const config=JSON.stringify({files,layout,imports,assetVersion,modManager:true});
  console.log('Open this URL in Chrome with WebGPU. Press Ctrl+C here to stop.');
  servePlayer({port,root,config,routes,acquire,files,mount,assetVersion,engine:playEngine(acquire,root),
    capture:playStops(join(root,'build/play-stops'),{profile,wasm})}).on('error',fail);
}

function fail(error) {
  console.error(error.code==='EADDRINUSE'?'Port in use. Close the other player and retry.':error.message);
  process.exit(1);
}
main().catch(fail);
