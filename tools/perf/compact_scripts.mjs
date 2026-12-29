// Only an explicit, verified compact session may replace these fixed URLs.
// Read the complete set before listening. No request can select a file.
import {createHash} from 'node:crypto';
import {readFile,realpath,stat} from 'node:fs/promises';
import {resolve} from 'node:path';
import {scanEngine,leanEngine,planeEngine} from './reference_build.mjs';

const compact='9064ff8f64550b849b0ccad666967a143da20fa37c622b22341dfb9c507728c0';

const virtual='a7ac99989bec994f1d688950d1a3bceeb54474018b73bf942d6ec3dd3ff7e3fc';

const lookup='e498f94dc7f19fadcf580524590ca15c69c878b5b924a77c8ea2a52406c13c11';

const setters='3bf9e7ce585665e3156d59610e007e82ce55ac9bfbc80da93fe90417a2ae89fd';

export async function compactScripts(root,key,sha,batch,lockCache=false) {
  const scan=sha===scanEngine || sha===leanEngine;
  if (typeof lockCache!=='boolean' || (lockCache && !scan))
    throw Error('lock cache requires scan engine');
  if ((!scan && ![compact,virtual,lookup,setters,planeEngine].includes(sha)) || batch!=='1')
    throw Error('sidecar requires compact dispatch and batch polling');
  const session=/^(\.compact-play-[a-z0-9_]{8}):([a-f0-9]{64})$/.exec(key);
  if (!session) throw Error('invalid sidecar session');
  const path=resolve(root,'build',session[1],'scalar-scripts.json');
  const info=await stat(path);
  if (!info.isFile() || info.size>131072 || await realpath(path)!==path)
    throw Error('invalid sidecar bundle');
  const bytes=await readFile(path);
  if (createHash('sha256').update(bytes).digest('hex')!==session[2])
    throw Error('changed sidecar bundle');
  const bundle=JSON.parse(bytes);
  if (Object.hasOwn(bundle,'critical')!==lockCache) throw Error('lock cache bundle mismatch');
  const routes=new Map();
  const names=['runtime','startup','locals'];
  if (lockCache) names.push('critical');
  for (const name of names) {
    if (typeof bundle[name]!=='string' || !bundle[name]) throw Error('incomplete sidecar bundle');
    routes.set('/web/host/'+name+'.mjs',Buffer.from(bundle[name]));
  }
  return routes;
}
