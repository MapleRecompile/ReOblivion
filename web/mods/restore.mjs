import {saveDir,saveLeaf} from '../vfs/profile.mjs';
import {profileFingerprint} from '../vfs/mod_profile.mjs';
import {saveHash,saveChecksum} from '../vfs/save_store.mjs';
import {planInsert,saveCapacity} from '../vfs/save_insert.mjs';
import {compareSavePlugins,readSavePlugins} from './save.mjs';

const same=(a,b)=>JSON.stringify(a)===JSON.stringify(b);

async function checkSource(meta,lock) {
  const id=meta.profile?.id;
  const config={...lock.config,id,saveNamespace:id};
  if (typeof id!=='string' || !/^[a-z0-9][a-z0-9_-]{0,47}$/.test(id) ||
      (id==='vanilla')!==(lock.config.id==='vanilla') || !same(config,meta.profile))
    throw Error('The game version, packages or requested plugin order differ. Restore the original profile.');
  const plugins=lock.ordered.map(({name,sha256,masters})=>({name,sha256,masters}));
  if (!same(plugins,meta.plugins)) throw Error('Plugin contents, dependencies or load order differ.');
  if (!same(lock.packages.map(({id,digest})=>({id,digest})),meta.packages))
    throw Error('Package checksum mismatch.');
  if (await profileFingerprint(config,lock.packages,lock.ordered)!==meta.fingerprint ||
      await profileFingerprint(lock.config,lock.packages,lock.ordered)!==lock.fingerprint)
    throw Error('Source or current profile fingerprint mismatch.');
  return id;
}

async function checkNames(meta,id,ess,json) {
  const {leaf,revision,modifiedMs,size,sha256,backupLeaf}=meta;
  if (typeof leaf!=='string' || !/\.ess$/i.test(leaf) || saveLeaf(saveDir+'\\'+leaf)!==leaf ||
      !Number.isSafeInteger(revision) || revision<1 || !['latest','previous'].includes(meta.part) ||
      !Number.isSafeInteger(modifiedMs) || size!==ess.size ||
      typeof sha256!=='string' || !/^[0-9a-f]{64}$/.test(sha256))
    throw Error('Invalid backup filename, revision or size.');
  const bak=leaf.slice(0,-4)+'.bak';
  if (backupLeaf!==undefined && (typeof backupLeaf!=='string' || backupLeaf.toLowerCase()!==bak.toLowerCase()))
    throw Error('The backup filename does not match the save revision.');
  const context=JSON.stringify([meta.profile.gameProfile,id,id,meta.fingerprint]);
  // The first v1 exports didn't carry backupLeaf. Match the original stem
  // against the standard rotation spellings in addition to unrotated saves.
  const aliases=backupLeaf===undefined?[undefined,bak,bak.toLowerCase(),bak.toUpperCase()]:[backupLeaf];
  for (const alias of aliases) {
    const checksum=await saveChecksum({context,leaf,revision,modifiedMs,size,sha256,backupLeaf:alias});
    const stem='ReOblivion-'+id+'-r'+revision+'-'+checksum.slice(0,16);
    if (meta.file===stem+'.ess' && ess.name===meta.file && json.name===stem+'.json') return;
  }
  throw Error('Choose the ESS and JSON files from the same export with their original filenames.');
}

// A matching pair establishes consistency, not authorship. No path, database
// key or context from the sidecar is used to select the destination.
export async function inspectBackup(preview,files,alternate='',storage) {
  const pair=Array.from(files);
  const ess=pair.find(f=>/\.ess$/i.test(f.name)),json=pair.find(f=>/\.json$/i.test(f.name));
  if (pair.length!==2 || !ess || !json || !(ess instanceof File) || !(json instanceof File))
    throw Error('Select both files together, one ESS and one verification JSON.');
  if (json.size>1024*1024 || ess.size>saveCapacity) throw Error('The backup exceeds the size limit.');
  let meta;
  try {meta=JSON.parse(await json.text());} catch {throw Error('Could not read the verification JSON.');}
  if (meta?.schema!=='reoblivion-ess-export-v1') throw Error('Choose the verification JSON exported by this Mod Manager.');
  const source=await checkSource(meta,preview.lock);
  await checkNames(meta,source,ess,json);
  const names=await readSavePlugins(ess);
  if (!same(names,meta.savePlugins) || !compareSavePlugins(names,preview.lock.ordered.map(p=>p.name)).matches)
    throw Error('The plugins or load order in the ESS file differ from the profile.');
  if (await saveHash(new Uint8Array(await ess.arrayBuffer()))!==meta.sha256)
    throw Error('ESS checksum mismatch.');
  const leaf=alternate===''?meta.leaf:alternate+'.ess';
  if (alternate!=='' && (typeof alternate!=='string' || !/^[a-z0-9][a-z0-9 _-]{0,47}$/i.test(alternate) ||
      / $/.test(alternate))) throw Error('Use 1–48 characters starting with an English letter or digit. Spaces, hyphens and underscores are allowed. Do not end with a space.');
  const insert=await planInsert(preview,{leaf,modifiedMs:meta.modifiedMs,size:meta.size,sha256:meta.sha256},storage);
  let consumed=false;
  return Object.freeze({source,destination:preview.lock.config.id,original:meta.leaf,leaf,
    part:meta.part,revision:meta.revision,sha256:meta.sha256,size:meta.size,
    async commit({confirmed=false}={}) {
      if (confirmed!==true || consumed) throw Error('Review and confirm this restore first.');
      consumed=true;
      // The user may have replaced the file after inspecting it. The insert
      // path verifies this fresh copy again before opening a write transaction.
      await insert(new Uint8Array(await ess.arrayBuffer()));
    }});
}
