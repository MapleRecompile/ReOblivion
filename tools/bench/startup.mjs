// Each sample runs in a fresh process. Exclude compile, disk I/O and image
// traversal, include guest initialization, dispatch, verification and yields.
import {readFile} from 'node:fs/promises';
import {execFileSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {join} from 'node:path';
import {imageProfile} from '../profile_source.mjs';
import {verifyWinMain} from '../../tests/host/winmain.mjs';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';

const build=process.argv[2]??'build/refined';
if (process.argv[3]==='--sample') {
  const dir=new URL('../../profiles/tes4-1.0.228-cb6aa2fb/',import.meta.url);
  const file=async name=>JSON.parse(await readFile(new URL(name+'.json',dir)));
  const layout=await file('layout'), imports=await file('imports');
  const profile=await imageProfile(process.env.REOBLIVION_IMAGE);
  const h=profile.mount.open('Oblivion_default.ini');
  const item=profile.mount.info(h);
  const data=await profile.mount.readAt(h,0,item.bytes);
  profile.mount.close(h);
  const source={files:[item],readAt:async(name,p,n)=>data.subarray(p,p+n)};
  const mount=mountReadOnly([{id:'base',source}],1);
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(build,'oblivion.wasm')),{});
  const start=performance.now();
  const result=await verifyWinMain(w,layout,imports,{mount},item.sha256);
  console.log(JSON.stringify({result,ms:Math.round(performance.now()-start)}));
} else {
  const samples=Array.from({length:5},()=>JSON.parse(execFileSync(process.execPath,
    [fileURLToPath(import.meta.url),build,'--sample'],{encoding:'utf8'})));
  const result=samples[0].result;
  if (samples.some(row=>JSON.stringify(row.result)!==JSON.stringify(result)))
    throw Error('non-reproducible startup');
  const ms=samples.map(row=>row.ms);
  console.log(JSON.stringify({node:process.version,result,ms,medianMs:ms.toSorted((a,b)=>a-b)[2]}));
}
