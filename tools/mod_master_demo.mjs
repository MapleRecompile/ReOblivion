// Construct a private, reproducible Vessel/Data folder from the player's
// pinned master. Do not fetch assets, update user files, or write by default.
import {mkdir,writeFile,utimes} from 'node:fs/promises';
import {join} from 'node:path';
import {hash,probeBase} from './mod_probe_inputs.mjs';
import {masterPack,masterSession} from './mod_master_fixture.mjs';

export async function vesselDemo({image,output}={}) {
  const {game,base}=await probeBase(image);
  const pack=await masterPack(base);
  const {lock}=await masterSession(base,pack,'shifted');
  const files=Array.from(pack,([name,data])=>({name,bytes:data.length,sha256:hash(data)}));
  if (output!==undefined) {
    // mkdir is deliberately non-recursive. Refuse an existing directory
    // (including a symlink) instead of merging with its contents.
    await mkdir(output,{mode:0o700});
    const dir=join(output,'Data');
    await mkdir(dir,{mode:0o700});
    const time=new Date(Date.UTC(2020,0,1));
    for (const [name,data] of pack) {
      const path=join(dir,name);
      await writeFile(path,data,{mode:0o600,flag:'wx'});
      await utimes(path,time,time);
    }
  }
  return {game,written:output!==undefined,files,order:lock.ordered.map(p=>p.name)};
}

if (import.meta.main) {
  const args=process.argv.slice(2);
  if (args.length && (args.length!==2 || args[0]!=='--output' || !args[1]))
    throw Error('usage: node tools/mod_master_demo.mjs [--output NEW_DIRECTORY]');
  console.log(JSON.stringify(await vesselDemo({output:args[1]}),null,2));
}
