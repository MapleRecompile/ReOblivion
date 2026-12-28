import {mountReadOnly,relative} from './readonly.mjs';
import {previewPlugins} from './plugins.mjs';
import {verifiedMod} from './mod_directory.mjs';

const gameProfile='tes4-1.0.228-cb6aa2fb';
const freeze=Object.freeze;
const compare=(a,b)=>a.key<b.key?-1:a.key>b.key?1:0;
const validId=id=>typeof id==='string' && /^[a-z0-9][a-z0-9_-]{0,47}$/.test(id);
const isPlugin=path=>/^data\/[^/]+\.es[mp]$/i.test(path);
const fields=new Set(['schema','gameProfile','id','saveNamespace','packagesLowToHigh',
  'pluginsEarlyToLate','archivePolicy','allowNativePlugins']);

async function digest(value) {
  const data=new TextEncoder().encode(JSON.stringify(value));
  const bytes=new Uint8Array(await crypto.subtle.digest('SHA-256',data));
  return Array.from(bytes,b=>b.toString(16).padStart(2,'0')).join('');
}

// Rebuild a source profile identity from verified layers when only its save
// namespace differs. Never substitute package digests from backup JSON.
export function profileFingerprint(config,packages,ordered) {
  return digest([config,packages.map(p=>[p.id,p.digest]),ordered]);
}

// File content hashes come from the trusted installation manifest or the
// verified File layer. Bound serialization to groups of 128 metadata rows.
async function fileDigest(files) {
  const groups=[];
  for (let i=0;i<files.length;i+=128)
    groups.push(await digest(files.slice(i,i+128).map(f=>
      [f.key,f.path,f.original,f.bytes,f.modifiedMs,f.fatTime,f.sha256])));
  return digest(groups);
}

// This preview stays available even if enabled plugins have missing masters.
// Installed but disabled packages may satisfy a dependency after re-resolution.
export function previewModLayers({base,installed=[],packagesLowToHigh,generation}) {
  if (!Array.isArray(packagesLowToHigh) || new Set(packagesLowToHigh).size!==packagesLowToHigh.length)
    throw Error('invalid or duplicate package order');
  const installedById=new Map(),plugins=[];
  for (const layer of installed) {
    if (!verifiedMod(layer) || installedById.has(layer.id)) throw Error('unverified or duplicate installed package');
    installedById.set(layer.id,layer);
  }
  const enabled=packagesLowToHigh.map(id=>{
    if (!installedById.has(id)) throw Error('missing package '+id);
    return installedById.get(id);
  });
  const files=base.files.map(f=>{
    const path=relative(f.path);
    if (typeof f.sha256!=='string' || !/^[0-9a-f]{64}$/.test(f.sha256)) throw Error('missing base digest '+path);
    if (f.fatTime!=null && (!Number.isInteger(f.fatTime) || f.fatTime<0 || f.fatTime>0xffffffff))
      throw Error('invalid base time '+path);
    return freeze({path,key:path.toLowerCase(),bytes:f.bytes,sha256:f.sha256,fatTime:f.fatTime});
  }).sort(compare);
  const original=freeze({id:'base',source:freeze({files:freeze(files),readAt:base.readAt.bind(base)})});
  const layers=freeze([original,...enabled]);
  const mount=mountReadOnly(layers,generation);
  const keys=new Set();
  for (const layer of layers) for (const f of layer.source.files) keys.add(f.key);
  const conflicts=[];
  for (const key of [...keys].sort()) {
    const row=mount.stat(key);
    if (row.providers.length>1) conflicts.push(freeze({key,path:row.path,providers:row.providers,winner:row.provider}));
  }
  for (const {id,source} of [original,...installedById.values()]) {
    for (const f of source.files) if (isPlugin(f.path)) {
      plugins.push(freeze({name:f.path.slice(5),provider:id,enabledPackage:layers.some(l=>l.id===id),
        visible:keys.has(f.key) && mount.stat(f.key).provider===id}));
    }
  }
  return freeze({mount,layers,conflicts:freeze(conflicts),plugins:freeze(plugins)});
}

// A generation identifies a running mount. Identical selections in a later
// generation resolve to the same persistent save namespace and content lock.
export async function resolveModProfile({base,installed,profile,generation}) {
  const {schema=1,gameProfile:target=gameProfile,id,saveNamespace=id,packagesLowToHigh,
    pluginsEarlyToLate,archivePolicy='unmodified',allowNativePlugins=false}=profile;
  if (schema!==1 || target!==gameProfile || archivePolicy!=='unmodified' || allowNativePlugins!==false ||
      !validId(id) || !validId(saveNamespace) || Object.keys(profile).some(k=>!fields.has(k)) ||
      !Array.isArray(pluginsEarlyToLate) || pluginsEarlyToLate.some(name=>typeof name!=='string'))
    throw Error('unsupported mod profile');
  const request=freeze([...pluginsEarlyToLate]);
  const {mount,layers,conflicts,plugins}=previewModLayers({base,installed,packagesLowToHigh,generation});
  if (id==='vanilla' && (layers.length!==1 || request.length!==1 || request[0].toLowerCase()!=='oblivion.esm'))
    throw Error('vanilla profile is read only');
  const pluginPlan=await previewPlugins(mount,request);
  const ordered=freeze(pluginPlan.ordered.map((p,index)=>{
    if (/^[#; ]/.test(p.name) || !/^[ -~]+$/.test(p.name)) throw Error('invalid activation name '+p.name);
    return freeze({...p,index,sha256:mount.stat('Data/'+p.key).sha256});
  }));
  const packages=[];
  for (const layer of layers) {
    const {files}=layer.source;
    packages.push(freeze({id:layer.id,digest:await fileDigest(files),files}));
  }
  const config=freeze({schema,gameProfile,id,saveNamespace,archivePolicy,allowNativePlugins,
    packagesLowToHigh:freeze(packages.slice(1).map(p=>p.id)),pluginsEarlyToLate:request});
  const fingerprint=await profileFingerprint(config,packages,ordered);
  const lock=freeze({config,packages:freeze(packages),ordered,conflicts,fingerprint});
  const saveKey='m0:'+saveNamespace+':'+fingerprint;
  const saveContext=JSON.stringify([gameProfile,id,saveNamespace,fingerprint]);
  return freeze({mount,pluginPlan,lock,plugins,saveKey,saveContext});
}
