import {createHash} from 'node:crypto';
import {open,readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {dispatchObjects} from './perf/reference_build.mjs';
import {playStops} from './play_stops.mjs';
import measured from './perf/dispatch_builds.json' with {type:'json'};

// Restrict a dispatch trial to the same initializer, pages and host ABI as
// the local build. Its directory comes only from the server operator.
function checkDispatch(base,trial) {
  const hashes=manifest=>{
    const result=new Map();
    for (const {source,sha256} of manifest.objects) {
      if (!source || result.has(source) || !/^[0-9a-f]{64}$/.test(sha256))
        throw Error('invalid dispatch objects');
      result.set(source,sha256);
    }
    return result;
  };
  const a=hashes(base),b=hashes({objects:dispatchObjects(trial)});
  const expected=new Set(['driver.cpp','regions.cpp']);
  if (base.profile!==trial.profile || base.schema!==1 || trial.schema!==1 ||
      a.size!==b.size || !a.has('initializers/initializers.cpp') ||
      [...expected].some(name=>!a.has(name)) ||
      [...a].some(([name,hash])=>!b.has(name) || (b.get(name)!==hash)!==expected.has(name)))
    throw Error('incompatible dispatch build');
}

// Build promotion replaces directories by rename. Keep the verified handle
// through the HTTP transfer so a second promotion cannot switch its bytes.
export async function playBuild(root,dispatchDirectory) {
  const path=dispatchDirectory || join(root,'build/post');
  const read=async path=>JSON.parse(await readFile(join(root,path)));
  const readLayout=async()=> (await read('generated/post/initializers/initializers.json')).layout;
  const layout=await readLayout(),captures=new Map();
  let previous;
  async function acquire() {
    const file=await open(join(path,'oblivion.wasm'),'r');
    try {
      const info=await file.stat({bigint:true});
      const key=['dev','ino','size','mtimeNs','ctimeNs'].map(k=>info[k]).join(':');
      const build=JSON.parse(await readFile(join(path,'objects.json')));
      if (dispatchDirectory) {
        checkDispatch(await read('build/post/objects.json'),build);
        if (previous && previous.sha!==build.wasm.sha256) throw Error('dispatch trial changed');
      }
      const sha=build.wasm.sha256;
      if (build.profile!=='tes4-1.0.228-cb6aa2fb' || build.wasm.path!=='oblivion.wasm' ||
          JSON.stringify(await readLayout())!==JSON.stringify(layout))
        throw Error('incompatible player profile or layout');
      if (key!==previous?.key || sha!==previous.sha) {
        const hash=createHash('sha256');
        for await (const bytes of file.createReadStream({autoClose:false,start:0})) hash.update(bytes);
        if (hash.digest('hex')!==sha) throw Error('stale player Wasm');
        if (!captures.has(sha)) captures.set(sha,playStops(join(root,'build/play-stops'),build));
        if (captures.size>4) captures.delete(captures.keys().next().value);
        previous={key,sha};
      }
      return {file,sha,size:Number(info.size)};
    } catch (e) {
      await file.close();
      throw e;
    }
  }
  const first=await acquire();
  await first.file.close();
  return {layout,acquire,sha:first.sha,capture:event=>captures.get(event?.wasmSha256)?.(event)??400};
}

// Only the local interactive launcher opts into measured builds. Export,
// diagnostic and checkpoint tools keep using their explicitly chosen Wasm.
export async function interactiveBuild(root,override,verified=measured) {
  if (override!==undefined) return playBuild(root,override);
  const base=JSON.parse(await readFile(join(root,'build/post/objects.json')));
  if (base.wasm.sha256!==verified.baseline) return playBuild(root);
  const builds=[['opening',1439],['stack-single',1439],['pair-store-single',1439],
    ['dot-single',1439],['visits',1439],['wide',723]];
  for (const [variant,zones] of builds) {
    const path=variant==='opening'?join(root,'build/release'):join(root,'build','fps-'+variant,'candidate');
    try {
      const trial=JSON.parse(await readFile(join(path,'objects.json')));
      if (!verified[variant] || trial.wasm.sha256!==verified[variant]) continue;
      const selected=await playBuild(root,path);
      if (selected.sha===verified[variant]) return {...selected,zones};
    } catch (error) {
      if (error.code!=='ENOENT') console.warn('Skipping unverified '+variant+' build:',error.message);
    }
  }
  return playBuild(root);
}
