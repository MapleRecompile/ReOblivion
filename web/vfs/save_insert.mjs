import {saveDir,saveLeaf} from './profile.mjs';
import {listSaveExports,saveDatabaseName} from './save_export.mjs';
import {saveChecksum,verifySaveRecord} from './save_store.mjs';

const stale=()=>Error('The save list has changed. Verify the backup again.');
export const saveCapacity=64*1024*1024;

// No writes in preflight. Keep only hashes of the generations checked for
// capacity. An existing slot is never an implicit overwrite target.
export async function planInsert(preview,record,storage=globalThis.indexedDB) {
  const name=saveDatabaseName(preview);
  const {leaf,modifiedMs,size,sha256}=record;
  if (typeof leaf!=='string' || !/\.ess$/i.test(leaf) || saveLeaf(saveDir+'\\'+leaf)!==leaf ||
      !Number.isSafeInteger(modifiedMs) || !Number.isSafeInteger(size) || size<1 || size>saveCapacity ||
      typeof sha256!=='string' || !/^[a-f0-9]{64}$/.test(sha256)) throw Error('Invalid destination save name or size.');
  const key=leaf.toLowerCase();
  const entries=await listSaveExports(preview,storage);
  if (entries.some(e=>e.invalid)) throw Error('This profile contains damaged records. Use a new profile.');
  if (entries.some(e=>e.key===key)) throw Error('This save already exists. Choose an empty slot or a new profile.');
  const expected=new Map();
  for (const e of entries) {
    if (!expected.has(e.key)) expected.set(e.key,{});
    expected.get(e.key)[e.part]=e;
  }
  let used=size;
  for (const {latest,previous} of expected.values()) {
    if (latest.backupLeaf && !previous) throw Error('An existing save backup is incomplete.');
    used+=latest.size+(latest.backupLeaf?previous.size:0);
  }
  if (used>saveCapacity) throw Error('This restore would exceed the 64 MiB save limit for this profile.');
  const context=preview.saveContext;
  return async bytes=>{
    const latest={leaf,modifiedMs,size,sha256,bytes,revision:1,context};
    latest.checksum=await saveChecksum(latest);
    if (!await verifySaveRecord(latest,key,context,1)) throw Error('The save has changed. Select the file again.');
    await insert(storage,name,{key,latest,revision:1},expected);
    return latest;
  };
}

// Only add() can publish a record. A concurrent writer invalidates the
// snapshot in the same readwrite transaction, including writes to other
// slots which might have consumed the remaining quota.
async function insert(storage,name,row,expected) {
  let created=false,failure;
  const db=await new Promise((resolve,reject)=>{
    const request=storage.open(name,1);
    request.onupgradeneeded=event=>{
      if (event.oldVersion!==0 || expected.size) {
        failure=stale();
        request.transaction.abort();
        return;
      }
      // Atomic creation: aborting this add also cancels database creation.
      created=true;
      request.result.createObjectStore('slots',{keyPath:'key'}).add(row);
    };
    request.onerror=()=>reject(failure??request.error);
    request.onsuccess=()=>resolve(request.result);
  });
  try {
    if (created) return;
    await new Promise((resolve,reject)=>{
      const tx=db.transaction('slots','readwrite',{durability:'strict'});
      tx.onabort=()=>reject(failure??tx.error??stale());
      tx.oncomplete=()=>resolve();
      const slots=tx.objectStore('slots');
      function abort() {failure=stale();tx.abort();}
      if (slots.keyPath!=='key') return abort();
      let seen=0;
      const scan=slots.openCursor();
      scan.onsuccess=()=>{
        const cursor=scan.result;
        if (!cursor) {
          if (seen!==expected.size) return abort();
          slots.add(row);
          return;
        }
        const entry=expected.get(cursor.key),value=cursor.value;
        if (!entry || value.revision!==entry.latest.revision ||
            value.latest?.checksum!==entry.latest.checksum ||
            value.previous?.checksum!==entry.previous?.checksum) return abort();
        seen++;
        cursor.continue();
      };
    });
  } finally {db.close();}
}
