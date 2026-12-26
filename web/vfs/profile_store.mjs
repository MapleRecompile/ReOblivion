// One record per installation/profile. Never replace another tab's settings.
// The transaction completes before the guest receives a successful write.
export async function openProfile(key,storage=globalThis.indexedDB) {
  if (!storage || typeof key!=='string' || !/^[a-z0-9._:-]{1,128}$/i.test(key))
    throw Error('invalid profile store or key');
  const db=await new Promise((resolve,reject)=>{
    const request=storage.open('ReOblivion-profiles',1);
    request.onupgradeneeded=()=>request.result.createObjectStore('ini');
    request.onerror=()=>reject(request.error);
    request.onsuccess=()=>resolve(request.result);
  });
  db.onversionchange=()=>db.close();
  function transaction(bytes,expected) {
    return new Promise((resolve,reject)=>{
      const tx=bytes?db.transaction('ini','readwrite',{durability:'strict'}):db.transaction('ini');
      const records=tx.objectStore('ini');
      const read=records.get(key);
      let row,failure;
      tx.onabort=()=>reject(failure??tx.error??Error('profile transaction aborted'));
      tx.oncomplete=()=>resolve(row);
      read.onsuccess=()=>{
        row=read.result;
        if (row!==undefined && (!Number.isSafeInteger(row?.revision) || row.revision<1 ||
            !(row.bytes instanceof Uint8Array) || !row.bytes.length || row.bytes.length>1048576)) {
          failure=Error('invalid stored profile');
          tx.abort();
          return;
        }
        if (!bytes) return;
        if ((row?.revision??0)!==expected || expected===Number.MAX_SAFE_INTEGER) {
          failure=Error('stale profile revision');
          tx.abort();
          return;
        }
        row={revision:expected+1,bytes};
        records.put(row,key);
      };
    });
  }
  let state;
  try { state=await transaction(); }
  catch (error) { db.close(); throw error; }
  let revision=state?.revision??0;
  return {
    existingIni:state?.bytes,
    get revision(){return revision;},
    async saveIni(bytes) {
      if (!(bytes instanceof Uint8Array) || !bytes.length || bytes.length>1048576)
        throw RangeError('invalid INI length');
      const saved=await transaction(new Uint8Array(bytes),revision);
      revision=saved.revision;
    },
    close:()=>db.close()
  };
}
