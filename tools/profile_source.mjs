import {execFile} from 'node:child_process';
import {promisify} from 'node:util';
import {fileURLToPath} from 'node:url';
import {resolve} from 'node:path';
import {readFile} from 'node:fs/promises';
import {mountReadOnly} from '../web/vfs/readonly.mjs';

export async function imageProfile(path) {
  const root=fileURLToPath(new URL('../',import.meta.url));
  const lock=JSON.parse(await readFile(resolve(root,'profiles/tes4-1.0.228-cb6aa2fb/inputs.lock.json')));
  const file=lock.files['oblivion_default.ini'];
  const image=resolve(path);
  const source={
    // Expose only locked player metadata. Reading data for other files
    // requires a separately verified range provider.
    files:Object.values(lock.files).filter(row=>row.role==='playerAssets'),
    async readAt(name,offset,size) {
      if (name!==file.path || offset!==0 || size!==file.bytes) throw Error('unexpected template request');
      const {stdout}=await promisify(execFile)(resolve(root,'.venv/bin/python'),
        ['-m','tools.image.default_ini',image],{cwd:root,encoding:'buffer',maxBuffer:1048576});
      return new Uint8Array(stdout);
    }
  };
  return {mount:mountReadOnly([{id:'base',source}],1)};
}
