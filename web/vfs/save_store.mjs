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
  async function commit({leaf,bytes,modifiedMs,backupLeaf,replaceKey}) {
    const key=leaf.toLowerCase(),source=replaceKey??key,old=current.get(source);
    if (replaceKey && (!old || (source!==key && current.has(key)))) throw Error('invalid overwrite');
    if (recovered.has(source)) throw Error('recovery requires explicit repair');
    const revision=(old?.revision??0)+1;
    if (!Number.isSafeInteger(revision) || !Number.isSafeInteger(modifiedMs) ||
        !signature.every((value,i)=>bytes[i]===value)) throw Error('invalid save candidate');
    const latest={leaf,revision,context,modifiedMs,size:bytes.length,bytes,sha256:await hash(bytes)};
    if (backupLeaf!==undefined) {
      if (!old || backupLeaf.toLowerCase()!==key.slice(0,-4)+'.bak') throw Error('invalid backup rotation');
      latest.backupLeaf=backupLeaf;
    }
    latest.checksum=await checksum(latest);
    let previous=old;
    if (source!==key) {
      // Recovery and export verify both generations against the slot key.
      previous={...old,leaf,backupLeaf:undefined};
      previous.checksum=await checksum(previous);
    }
    await storage.replace({key,revision,latest,previous},undefined,source!==key?old:undefined);
    if (source!==key) current.delete(source);
    current.set(key,latest);
  }
  const saves=saveVolume({initial,commit});
  async function importSave(plan) {
    const key=plan.leaf.toLowerCase();
    if (current.has(key)) throw Error('Save changed. Reopen Saves and try again.');
    const publish=saves.planSlotChange(key,plan.size,true);
    const latest=await plan.commit();
    publish(latest);
    current.set(key,latest);
    return latest.leaf;
  }
  async function deleteSave({key,part,checksum:expected}) {
    const stale=()=>Error('Save changed. Reopen Saves and try again.');
    if (!current.has(key) || recovered.has(key) || !['latest','previous'].includes(part)) throw stale();
    const row=await storage.get(key);
    if (!row || row.key!==key || row.latest?.checksum!==current.get(key).checksum ||
        !expected || row[part]?.checksum!==expected ||
        !await verify(row.latest,key,context,row.revision) ||
        ((row.previous || row.revision>1) && !await verify(row.previous,key,context,row.revision-1)))
      throw stale();
    const survivor=part==='latest'?row.previous:row.latest;
    // A single surviving ESS starts its own rotation without a phantom BAK.
    const latest=survivor && {...survivor,revision:1,backupLeaf:undefined};
    if (latest) latest.checksum=await checksum(latest);
    const publish=saves.planSlotChange(key,latest?.size??0);
    await storage.replace({key,revision:1,latest},row);
    publish(latest);
    if (latest) current.set(key,latest);
    else current.delete(key);
  }
  return {saves,importSave,deleteSave,recovered:[...recovered],revisions:()=>[...current.values()].map(r=>r.revision)};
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
  function transaction(row,expected,from,readKey) {
    return new Promise((resolve,reject)=>{
      const tx=row?db.transaction('slots','readwrite',{durability:'strict'}):db.transaction('slots');
      const slots=tx.objectStore('slots');
      const source=from?.leaf.toLowerCase()??row?.key;
      const request=row?slots.get(source):readKey?slots.get(readKey):slots.getAll();
      let failure;
      tx.onabort=()=>reject(failure??tx.error??Error('save transaction aborted'));
      tx.oncomplete=()=>{
        resolve(row?undefined:request.result);
        if (row && !expected) onSaved?.(row.latest.modifiedMs);
      };
      if (row) request.onsuccess=()=>{
        const old=request.result;
        const stale=expected?
          old?.revision!==expected.revision || old.latest?.checksum!==expected.latest.checksum ||
            old.previous?.checksum!==expected.previous?.checksum :
          (old===undefined?0:old.revision)!==row.revision-1 || old?.latest?.checksum!==(from??row.previous)?.checksum;
        if (stale) {
          failure=Object.assign(Error('stale save generation'),{name:'SaveConflict'});
          tx.abort();
          return;
        }
        if (from) {
          // add (not put) aborts the whole transaction on a collision,
          // including a destination created by another tab.
          const added=slots.add(row);
          added.onerror=()=>{
            if (added.error?.name==='ConstraintError')
              failure=Object.assign(Error('occupied save slot'),{name:'SaveConflict'});
          };
          slots.delete(source);
        } else if (row.latest) slots.put(row);
        else slots.delete(row.key);
      };
    });
  }
  try {
    const state=await restoreSaves({load:()=>transaction(),get:key=>transaction(null,null,null,key),replace:transaction},context);
    return {...state,close:()=>db.close()};
  } catch (error) {db.close();throw error;}
}

// Backup and recovery use the same checksums and record checks as the game.
export {verify as verifySaveRecord,checksum as saveChecksum,hash as saveHash};
