import {createHash} from 'node:crypto';
import {open,readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {playStops} from './play_stops.mjs';

// Build promotion replaces directories by rename. Keep the verified handle
// through the HTTP transfer so a second promotion cannot switch its bytes.
export async function playBuild(root) {
  const read=async path=>JSON.parse(await readFile(join(root,path)));
  const readLayout=async()=> (await read('generated/post/initializers/initializers.json')).layout;
  const layout=await readLayout(),captures=new Map();
  let previous;
  async function acquire() {
    const file=await open(join(root,'build/post/oblivion.wasm'),'r');
    try {
      const info=await file.stat({bigint:true});
      const key=['dev','ino','size','mtimeNs','ctimeNs'].map(k=>info[k]).join(':');
      const build=await read('build/post/objects.json');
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
  return {layout,acquire,capture:event=>captures.get(event?.wasmSha256)?.(event)??400};
}
