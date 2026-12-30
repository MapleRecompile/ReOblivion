import {saveDir,saveLeaf} from './profile.mjs';
import {saveVolume} from './saves.mjs';

const hex=bytes=>Array.from(bytes,b=>b.toString(16).padStart(2,'0')).join('');
const hash=async bytes=>hex(new Uint8Array(await crypto.subtle.digest('SHA-256',bytes)));
const encode=text=>new TextEncoder().encode(text);
const signature=encode('TES4SAVEGAME');
const checksum=meta=>hash(encode(JSON.stringify([meta.context,meta.leaf,meta.revision,
  meta.modifiedMs,meta.size,meta.sha256,...(meta.backupLeaf===undefined?[]:[meta.backupLeaf])])));

async function verify(record,key,context,revision) {
  if (!record || typeof record.leaf!=='string' || record.leaf.toLowerCase()!==key ||
      saveLeaf(saveDir+'\\'+record.leaf)!==record.leaf ||
      record.context!==context || !Number.isSafeInteger(record.modifiedMs) ||
      record.revision!==revision || revision<1 || !(record.bytes instanceof Uint8Array) ||
      record.size!==record.bytes.length || !signature.every((value,i)=>record.bytes[i]===value))
    return false;
  return record.checksum===await checksum(record) && record.sha256===await hash(record.bytes);
}

// Storage owns an atomic compare-and-swap per leaf. Never silently replace
// damaged records or open a snapshot with a different install or plugin plan.
export async function restoreSaves(storage,context) {
  if (typeof context!=='string' || !context || context.length>4096) throw Error('invalid save context');
  const current=new Map(),initial=[],recovered=new Set();
  for (const row of await storage.load()) {
    const {key,revision,latest,previous}=row;
    if (!Number.isSafeInteger(revision) || revision<1 || current.has(key))
      throw Error('invalid save generation');
    let record=latest;
    if (!await verify(record,key,context,revision)) {
      if (latest?.context!==context || !await verify(previous,key,context,revision-1))
        throw Error('invalid save or incompatible context');
      recovered.add(key);
      record=previous;
    }
    initial.push({path:saveDir+'\\'+record.leaf,bytes:record.bytes,modifiedMs:record.modifiedMs});
    if (record===latest && latest.backupLeaf!==undefined) {
      const leaf=latest.backupLeaf;
      if (typeof leaf!=='string' || !key.endsWith('.ess') || leaf.toLowerCase()!==key.slice(0,-4)+'.bak' ||
          !await verify(previous,key,context,revision-1)) throw Error('invalid save backup');
      initial.push({path:saveDir+'\\'+leaf,bytes:previous.bytes,modifiedMs:previous.modifiedMs});
    }
    current.set(key,record);
  }
  async function commit({leaf,bytes,modifiedMs,backupLeaf}) {
    const key=leaf.toLowerCase(),old=current.get(key);
    if (recovered.has(key)) throw Error('recovery requires explicit repair');
    const revision=(old?.revision??0)+1;
    if (!Number.isSafeInteger(revision) || !Number.isSafeInteger(modifiedMs) ||
        !signature.every((value,i)=>bytes[i]===value)) throw Error('invalid save candidate');
    const latest={leaf,revision,context,modifiedMs,size:bytes.length,bytes,sha256:await hash(bytes)};
    if (backupLeaf!==undefined) {
      if (!old || backupLeaf.toLowerCase()!==key.slice(0,-4)+'.bak') throw Error('invalid backup rotation');
      latest.backupLeaf=backupLeaf;
    }
    latest.checksum=await checksum(latest);
    await storage.replace({key,revision,latest,previous:old});
    current.set(key,latest);
  }
  const saves=saveVolume({initial,commit});
  return {saves,recovered:[...recovered],revisions:()=>[...current.values()].map(r=>r.revision)};
}

// Pass the returned saves object through createRuntime's profile. Keep
// generations outside of the disposable asset and engine caches.
export async function openSaveStore(key,context,storage=globalThis.indexedDB,onSaved) {
  if (!storage || typeof key!=='string' || !/^[a-z0-9._:-]{1,128}$/i.test(key))
    throw Error('invalid save store or key');
  const db=await new Promise((resolve,reject)=>{
    const request=storage.open('ReOblivion-saves-'+key,1);
    request.onupgradeneeded=()=>request.result.createObjectStore('slots',{keyPath:'key'});
    request.onerror=()=>reject(request.error);
    request.onsuccess=()=>resolve(request.result);
  });
  db.onversionchange=()=>db.close();
  function transaction(row) {
    return new Promise((resolve,reject)=>{
      const tx=row?db.transaction('slots','readwrite',{durability:'strict'}):db.transaction('slots');
      const slots=tx.objectStore('slots');
      const request=row?slots.get(row.key):slots.getAll();
      let failure;
      tx.onabort=()=>reject(failure??tx.error??Error('save transaction aborted'));
      tx.oncomplete=()=>{
        resolve(row?undefined:request.result);
        if (row) onSaved?.(row.latest.modifiedMs);
      };
      if (row) request.onsuccess=()=>{
        const old=request.result;
        if ((old===undefined?0:old.revision)!==row.revision-1 ||
            old?.latest?.checksum!==row.previous?.checksum) {
          failure=Object.assign(Error('stale save generation'),{name:'SaveConflict'});
          tx.abort();
          return;
        }
        slots.put(row);
      };
    });
  }
  try {
    const state=await restoreSaves({load:()=>transaction(),replace:transaction},context);
    return {...state,close:()=>db.close()};
  } catch (error) {db.close();throw error;}
}

// Backup and recovery use the same checksums and record checks as the game.
export {verify as verifySaveRecord,checksum as saveChecksum,hash as saveHash};
