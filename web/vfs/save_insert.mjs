import {saveDir,saveLeaf} from './profile.mjs';
import {listSaveExports,saveDatabaseName} from './save_export.mjs';
import {saveChecksum,verifySaveRecord} from './save_store.mjs';

const stale=()=>Error('存档空间已变化，请重新检查备份');
export const saveCapacity=64*1024*1024;

// No writes in preflight. Keep only hashes of the generations checked for
// capacity. An existing slot is never an implicit overwrite target.
export async function planInsert(preview,record,storage=globalThis.indexedDB) {
  const name=saveDatabaseName(preview);
  const {leaf,modifiedMs,size,sha256}=record;
  if (typeof leaf!=='string' || !/\.ess$/i.test(leaf) || saveLeaf(saveDir+'\\'+leaf)!==leaf ||
      !Number.isSafeInteger(modifiedMs) || !Number.isSafeInteger(size) || size<1 || size>saveCapacity ||
      typeof sha256!=='string' || !/^[a-f0-9]{64}$/.test(sha256)) throw Error('目标存档名称或大小无效');
  const key=leaf.toLowerCase();
  const entries=await listSaveExports(preview,storage);
  if (entries.some(e=>e.invalid)) throw Error('此配置有损坏的记录，请使用新配置');
  if (entries.some(e=>e.key===key)) throw Error('目标存档已存在，请选择空槽或新配置');
  const expected=new Map();
  for (const e of entries) {
    if (!expected.has(e.key)) expected.set(e.key,{});
    expected.get(e.key)[e.part]=e;
  }
  let used=size;
  for (const {latest,previous} of expected.values()) {
    if (latest.backupLeaf && !previous) throw Error('已有存档备份不完整');
    used+=latest.size+(latest.backupLeaf?previous.size:0);
  }
  if (used>saveCapacity) throw Error('当前配置的存档总量将超过 64 MiB');
  const context=preview.saveContext;
  return async bytes=>{
    const latest={leaf,modifiedMs,size,sha256,bytes,revision:1,context};
    latest.checksum=await saveChecksum(latest);
    if (!await verifySaveRecord(latest,key,context,1)) throw Error('存档已变化，请重新选择文件');
    await insert(storage,name,{key,latest,revision:1},expected);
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
