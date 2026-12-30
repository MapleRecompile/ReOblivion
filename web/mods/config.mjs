import {relative} from '../vfs/readonly.mjs';

// A recipe for reselecting directories. Never import mounts, executable
// options, activation records, save keys, or file capabilities from JSON.
export const configLimit=1024*1024;
const schema='reoblivion-mod-selection-v1';
const digest=value=>typeof value==='string' && /^[a-f0-9]{64}$/.test(value);
const id=value=>typeof value==='string' && /^[a-z0-9][a-z0-9_-]{0,47}$/.test(value);
const exact=(obj,keys)=>obj && typeof obj==='object' && !Array.isArray(obj) &&
  Object.keys(obj).length===keys.length && keys.every(key=>Object.hasOwn(obj,key));

function name(value) {
  if (typeof value!=='string' || /[\\/]/.test(value)) return false;
  try {return relative(value)===value;} catch {return false;}
}

export function readSelection(text) {
  if (typeof text!=='string' || text.length>configLimit || new TextEncoder().encode(text).length>configLimit)
    throw Error('Profile exceeds 1 MiB.');
  let data;
  try {data=JSON.parse(text);} catch {throw Error('The profile is not valid JSON.');}
  if (!exact(data,['schema','gameProfile','id','baseDigest','packages','pluginsEarlyToLate','fingerprint']) ||
      data.schema!==schema || data.gameProfile!=='tes4-1.0.228-cb6aa2fb' ||
      !id(data.id) || !digest(data.baseDigest) || !digest(data.fingerprint))
    throw Error('Unsupported profile format or game version.');
  const {packages,pluginsEarlyToLate:plugins}=data;
  if (!Array.isArray(packages) || packages.length>1024 || (data.id==='vanilla')!==!packages.length ||
      packages.some(p=>!exact(p,['id','title','digest']) || typeof p.id!=='string' ||
        !/^mod-[a-z0-9][a-z0-9_-]{0,59}$/.test(p.id) || !name(p.title) || !digest(p.digest)) ||
      new Set(packages.map(p=>p.id)).size!==packages.length)
    throw Error('Invalid or duplicate mod package.');
  if (!Array.isArray(plugins) || plugins.length>255 || plugins[0]!=='Oblivion.esm' ||
      (!packages.length && plugins.length!==1) ||
      plugins.some(p=>!name(p) || !/^[ -~]+\.es[mp]$/i.test(p) || /^[#; ]/.test(p)) ||
      new Set(plugins.map(p=>p.toLowerCase())).size!==plugins.length)
    throw Error('Invalid or duplicate plugin.');
  for (const p of packages) Object.freeze(p);
  Object.freeze(packages);
  Object.freeze(plugins);
  return Object.freeze(data);
}

export function writeSelection(lock) {
  const {gameProfile,id,pluginsEarlyToLate}=lock.config;
  const [base,...layers]=lock.packages;
  const packages=layers.map(({id,digest,files})=>({id,title:files[0].original.split('/')[0],digest}));
  const text=JSON.stringify({schema,gameProfile,id,baseDigest:base.digest,packages,
    pluginsEarlyToLate,fingerprint:lock.fingerprint},null,2)+'\n';
  readSelection(text);
  return text;
}

export function compareSelection(saved,lock) {
  const [base,...layers]=lock.packages;
  const actual=new Map(layers.map(p=>[p.id,p.digest]));
  const enabled=new Set(lock.config.pluginsEarlyToLate.map(p=>p.toLowerCase()));
  return {
    matches:saved.fingerprint===lock.fingerprint,
    previous:saved.fingerprint,
    baseChanged:saved.baseDigest!==base.digest,
    changed:saved.packages.filter(p=>actual.has(p.id) && actual.get(p.id)!==p.digest),
    missing:saved.packages.filter(p=>!actual.has(p.id)),
    inactive:saved.pluginsEarlyToLate.filter(p=>!enabled.has(p.toLowerCase()))
  };
}
