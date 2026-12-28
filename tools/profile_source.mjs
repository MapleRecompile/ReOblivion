import {execFile} from 'node:child_process';
import {promisify} from 'node:util';
import {fileURLToPath} from 'node:url';
import {resolve} from 'node:path';
import {open,readFile} from 'node:fs/promises';
import {constants} from 'node:fs';
import {createHash} from 'node:crypto';
import {mountReadOnly} from '../web/vfs/readonly.mjs';

// A local change token, not a full-image digest. Include ctime so an
// in-place edit followed by restoring mtime invalidates old page URLs.
export async function checkImageIdentity(file,identity) {
  const stat=await file.stat({bigint:true});
  if ([stat.dev,stat.ino,stat.size,stat.mtimeNs,stat.ctimeNs].some((n,i)=>String(n)!==identity[i]))
    throw Error('image changed since mount');
}

// Local diagnostics only. No physical offset is published or supplied by guest code.
export async function imageProfile(path,{onRead,layers=[]}={}) {
  const root=fileURLToPath(new URL('../',import.meta.url));
  const lock=JSON.parse(await readFile(resolve(root,'profiles/tes4-1.0.228-cb6aa2fb/inputs.lock.json')));
  const template=lock.files['oblivion_default.ini'];
  const image=resolve(path);
  const {stdout}=await promisify(execFile)(resolve(root,'.venv/bin/python'),
    ['-m','tools.image.profile_index',image],{cwd:root,maxBuffer:1048576});
  const {identity,runs}=JSON.parse(stdout);
  const source={
    files:Object.values(lock.files).filter(row=>row.role==='playerAssets'),
    async readAt(name,offset,size) {
      if (!Object.hasOwn(runs,name) || size>131072 ||
          (name===template.path && (offset!==0 || size!==template.bytes)))
        throw Error('unsupported local image range');
      const file=await open(image,constants.O_RDONLY | constants.O_NOFOLLOW);
      try {
        await checkImageIdentity(file,identity);
        const bytes=new Uint8Array(size);
        let done=0;
        for (const [start,physical,length] of runs[name]) {
          const skip=offset+done-start;
          if (skip<0) throw Error('invalid image run');
          if (skip>=length) continue;
          const n=Math.min(size-done,length-skip);
          const {bytesRead}=await file.read(bytes,done,n,physical+skip);
          if (bytesRead!==n) throw Error('short image read');
          done+=n;
          if (done===size) break;
        }
        if (done!==size) throw Error('incomplete image range');
        await checkImageIdentity(file,identity);
        if (name===template.path && createHash('sha256').update(bytes).digest('hex')!==template.sha256)
          throw Error('default INI mismatch');
        onRead?.({name,offset,size});
        return bytes;
      } finally { await file.close(); }
    }
  };
  // Identify the ordered base page namespace without disclosing file
  // identity or physical offsets to the browser. Overlays are not cached here.
  const assetVersion=createHash('sha256').update(JSON.stringify([identity,source.files,65536])).digest('hex');
  return {mount:mountReadOnly([{id:'base',source},...layers],1),assetVersion};
}
