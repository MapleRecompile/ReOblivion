import {saveDir,saveLeaf} from './profile.mjs';
import {verifySaveRecord} from './save_store.mjs';

// The regular player has one fixed installation. Only this exact object or
// a verified Mod Manager profile can select storage, never an imported file.
export const playerSaves=Object.freeze({
  saveKey:'ReOblivion-local',
  saveContext:JSON.stringify(['tes4-1.0.228-cb6aa2fb',[['oblivion.esm','base'],['check.esp','check']]])
});

export function saveDatabaseName(preview) {
  const {saveKey,saveContext,lock}=preview;
  if (preview===playerSaves) return 'ReOblivion-saves-'+saveKey;
  if (!lock?.config) throw Error('Missing verified save profile.');
  const {config:{saveNamespace,id,gameProfile},fingerprint}=lock;
  if (!/^[a-z0-9][a-z0-9_-]{0,47}$/.test(saveNamespace) || id!==saveNamespace ||
      gameProfile!=='tes4-1.0.228-cb6aa2fb' || !/^[a-f0-9]{64}$/.test(fingerprint) ||
      saveKey!=='m0:'+saveNamespace+':'+fingerprint ||
      saveContext!==JSON.stringify([gameProfile,id,saveNamespace,fingerprint]))
    throw Error('Save storage does not match the verified profile.');
  return 'ReOblivion-saves-'+saveKey;
}

async function existing(storage,name,read) {
  if (!storage?.databases) throw Error('This browser cannot inspect existing saves in read-only mode.');
  const info=(await storage.databases()).find(db=>db.name===name);
  if (!info) return;
  if (info.version!==1) throw Error('Unsupported save database version.');
  const db=await new Promise((resolve,reject)=>{
    const request=storage.open(name);
    // A concurrent deletion between databases() and open() would create an
    // empty database. Abort the creation transaction before it can commit.
    request.onupgradeneeded=()=>request.transaction.abort();
    request.onerror=()=>reject(request.error);
    request.onsuccess=()=>resolve(request.result);
  });
  db.onversionchange=()=>db.close();
  try {
    if (db.version!==1) throw Error('The save database version has changed.');
    return await read(key=>new Promise((resolve,reject)=>{
      const tx=db.transaction('slots','readonly');
      const slots=tx.objectStore('slots');
      if (slots.keyPath!=='key') throw Error('Invalid save database structure.');
      const request=key===undefined?slots.getAllKeys():slots.get(key);
      tx.oncomplete=()=>resolve(request.result);
      tx.onabort=()=>reject(tx.error??Error('Reading the save was interrupted.'));
    }));
  } finally {db.close();}
}

function validKey(key) {
  return typeof key==='string' && key===key.toLowerCase() && key.endsWith('.ess') &&
    saveLeaf(saveDir+'\\'+key)===key;
}

async function verify(row,key,context,part) {
  if (!validKey(key) || row?.key!==key || !Number.isSafeInteger(row.revision) || row.revision<1 ||
      !['latest','previous'].includes(part)) return;
  const record=row[part];
  if (typeof record?.checksum!=='string' || !/^[a-f0-9]{64}$/.test(record.checksum) ||
      typeof record.sha256!=='string' || !/^[a-f0-9]{64}$/.test(record.sha256)) return;
  const backup=record.backupLeaf;
  if (backup!==undefined && (typeof backup!=='string' || backup.toLowerCase()!==key.slice(0,-4)+'.bak'))
    return;
  if (!await verifySaveRecord(record,key,context,row.revision-Number(part==='previous'))) return;
  const {leaf,revision,modifiedMs,size,sha256,checksum}=record;
  return Object.freeze({key,part,leaf,revision,modifiedMs,size,sha256,checksum,backupLeaf:backup});
}

// Fetch one slot at a time. The list retains only metadata, never save bytes.
export async function listSaveExports(preview,storage=globalThis.indexedDB) {
  const name=saveDatabaseName(preview);
  return await existing(storage,name,async get=>{
    const entries=[];
    for (const key of await get()) {
      const row=validKey(key)?await get(key):undefined;
      for (const part of ['latest','previous']) {
        if (part==='previous' && !row?.previous && !(row?.revision>1)) continue;
        const metadata=await verify(row,key,preview.saveContext,part);
        entries.push(metadata??{key:validKey(key)?key:'Unknown save',part,invalid:true});
      }
    }
    return entries;
  })??[];
}

// Re-read the same generation and verify the payload in the export operation.
// Never silently substitute the latest version or promote an earlier one.
export async function readSaveExport(preview,entry,storage=globalThis.indexedDB) {
  const name=saveDatabaseName(preview);
  const {key,part}=entry;
  if (!validKey(key) || entry.invalid) throw Error('Invalid save selection.');
  const row=await existing(storage,name,get=>get(key));
  const metadata=await verify(row,key,preview.saveContext,part);
  if (!metadata || metadata.checksum!==entry.checksum)
    throw Error('The save has changed or failed verification. Refresh the save list.');
  return {metadata,bytes:row[part].bytes};
}
