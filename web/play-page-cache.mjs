// Local diagnostic pages have stable versioned URLs, but no published page
// digests. This checksum detects damaged cache entries, not a dishonest origin.
const page=65536,MiB=1<<20,slots=5120;
const request=q=>new Promise((resolve,reject)=>{
  q.onsuccess=()=>resolve(q.result);
  q.onerror=()=>reject(q.error);
  if ('onblocked' in q) q.onblocked=()=>{
    q.onsuccess=()=>q.result.close();
    reject(Error('page cache blocked'));
  };
});

async function database() {
  const open=indexedDB.open('ReOblivion-player-pages-v1',1);
  open.onupgradeneeded=()=>{
    open.result.createObjectStore('pages',{keyPath:'key'}).createIndex('age','at');
    open.result.createObjectStore('usage');
  };
  const db=await request(open);
  db.onversionchange=()=>db.close();
  return {
    get(key) {return request(db.transaction('pages').objectStore('pages').get(key));},
    async put(record,version) {
      // Serialize admission with other tabs. An abort rolls back eviction,
      // the new page and the slot count together. No scan at launch.
      const tx=db.transaction(['pages','usage'],'readwrite');
      const done=new Promise((resolve,reject)=>{
        tx.oncomplete=resolve;
        tx.onabort=()=>reject(tx.error??Error('page transaction aborted'));
      });
      try {
        const pages=tx.objectStore('pages'),usage=tx.objectStore('usage');
        let evicted=false;
        if (await request(pages.getKey(record.key))===undefined) {
          const count=await request(usage.get('slots'))??await request(pages.count());
          if (!Number.isInteger(count) || count<0 || count>slots) throw Error('invalid page count');
          if (count===slots) {
            // The primary key starts with the 64 hex version and a slash.
            // Prefer any other version, then the oldest committed entry.
            const old=await request(pages.getKey(IDBKeyRange.upperBound(version,true)))??
              await request(pages.getKey(IDBKeyRange.lowerBound(version+'~')))??
              (await request(pages.index('age').openKeyCursor()))?.primaryKey;
            if (!old) throw Error('missing eviction candidate');
            pages.delete(old);
            evicted=true;
          } else usage.put(count+1,'slots');
        }
        pages.put(record);
        await done;
        return evicted;
      } catch (error) {
        try {tx.abort();} catch {}
        await done.catch(()=>{});
        throw error;
      }
    }
  };
}

async function checksum(key,bytes) {
  const prefix=new TextEncoder().encode(key+'/'+bytes.length+'/');
  const data=new Uint8Array(prefix.length+bytes.length);
  data.set(prefix);
  data.set(bytes,prefix.length);
  return new Uint8Array(await crypto.subtle.digest('SHA-256',data));
}

export function playerPageCache(version,{open=database,
    estimate=()=>navigator.storage.estimate()}={}) {
  if (!/^[a-f0-9]{64}$/.test(version)) return;
  const stats={hits:0,bytes:0,written:0,queued:0,invalid:0,dropped:0,evicted:0,available:false};
  const pending=new Map();
  let room=Infinity,readOnly=false,disabled=false;
  const ready=Promise.resolve().then(open).catch(()=>null).then(db=>{
    stats.available=!!db;
    disabled=!db;
    return db;
  });
  // Do not wait for storage estimates to serve reads, including in a
  // low-quota browser. Reserve space for saves and other origin stores.
  let tail=Promise.resolve().then(estimate).then(({quota,usage})=>{
    room=Math.max(0,(quota-usage-64*MiB)/2);
  }).catch(()=>{room=0;});

  function keyOf(url) {
    const key=url.slice(7);
    if (url.startsWith('/asset/'+version+'/') && /^\d{1,10}\/\d{1,10}$/.test(key.slice(65))) return key;
  }
  async function fetchRow(key) {
    const db=await ready;
    if (db && !disabled) return db.get(key);
  }
  // Overlap just the local IDB request with the HTTP cache probe. Don't
  // hash, count, transfer or reject a page unless the HTTP cache misses.
  // Keep a ceiling even if the store stalls and HTTP keeps serving hits.
  let probing=0;
  function probeAudio(url,length) {
    const key=keyOf(url);
    if (!key || disabled || pending.has(key) || probing>=3) return;
    probing++;
    const row=fetchRow(key).then(value=>{probing--;return {value};},
      error=>{probing--;return {error};});
    return ()=>read(url,length,true,row);
  }
  async function lookup(key,length,probe) {
    let row;
    if (probe) {
      const result=await probe;
      if ('error' in result) throw result.error;
      row=result.value;
    } else row=await fetchRow(key);
    if (!row) return;
    const {bytes,hash}=row;
    if (row.key===key && bytes instanceof Uint8Array && bytes.length===length &&
        bytes.buffer.byteLength===length && hash instanceof Uint8Array && hash.length===32) {
      const check=await checksum(key,bytes);
      if (check.every((n,i)=>n===hash[i])) return bytes;
    }
    stats.invalid++;
  }
  async function read(url,length,urgent,probe) {
    const key=keyOf(url);
    if (!key || disabled) return;
    let timer;
    try {
      // Never hand a pending writer's buffer to postMessage for detachment.
      const waiting=pending.get(key);
      const local=waiting?.length===length?waiting.slice():await Promise.race([
        lookup(key,length,probe),new Promise(resolve=>{timer=setTimeout(()=>{
          // Bypass a slow audio lookup. A stalled store must not impose
          // a fresh half-second timeout on every subsequent data page.
          if (!urgent) {disabled=true;stats.available=false;}
          resolve();
        },urgent?20:500);})
      ]);
      if (local) {
        stats.hits++;
        stats.bytes+=local.length;
        return local;
      }
    } catch {
      disabled=true;
      stats.available=false;
    } finally {clearTimeout(timer);}
  }
  function write(url,data) {
    const key=keyOf(url);
    if (!key || disabled || !data.length || data.length>page || pending.has(key)) return;
    if (readOnly || !(room>=page) || stats.queued+data.length>4*MiB || pending.size>=128) {
      stats.dropped++;
      return;
    }
    // The game worker receives the original buffer immediately. Digest
    // and write a private copy in a bounded, serial background queue.
    const bytes=data.slice();
    pending.set(key,bytes);
    stats.queued+=bytes.length;
    tail=tail.then(async()=>{
      try {
        const db=await ready;
        if (!db || disabled || readOnly || !(room>=page)) {stats.dropped++;return;}
        const hash=await checksum(key,bytes);
        if (await db.put({key,bytes,hash,at:Date.now()},version)) stats.evicted++;
        else room-=page;
        stats.written++;
      } catch {
        readOnly=true;
        stats.dropped++;
      } finally {
        pending.delete(key);
        stats.queued-=bytes.length;
      }
    });
  }
  return {read,write,probeAudio,stats:()=>({...stats}),flush:()=>tail};
}
