export function assets(files,requestPage=fetch,capacity=2048,version,reader) {
  if (version!==undefined && (typeof version!=='string' || !/^[a-f0-9]{64}$/.test(version)))
    throw TypeError('invalid asset version');
  const base=version?'/asset/'+version+'/':'/asset/';
  if (!Number.isSafeInteger(capacity) || capacity<1) throw RangeError('invalid page cache capacity');
  const ids=new Map(files.map((row,i)=>[row.path,i])),cache=new Map(),pending=new Map();
  const width=reader?.windowPages??1;
  if (![1,3].includes(width)) throw RangeError('invalid asset read window');
  let received=0,hits=0,batches=0,overlapped=0,misses=0;
  let cachedReads=0,cachedBytes=0,pageObserver;
  async function load(key,id,index) {
    const bytes=Math.min(65536,files[id].bytes-index*65536);
    let data;
    if (reader) data=await reader.readPage(base+key,bytes,files[id].path);
    else {
      const res=await requestPage(base+key);
      if (!res.ok) throw Error('asset '+key+' HTTP '+res.status);
      data=new Uint8Array(await res.arrayBuffer());
    }
    if (data.length!==bytes) throw Error('short page '+key);
    received+=bytes;
    pageObserver?.(files[id].path,bytes);
    return data;
  }
  async function page(id,index) {
    const key=id+'/'+index;
    if (cache.has(key)) {
      hits++;
      const value=cache.get(key);
      cache.delete(key);
      cache.set(key,value);
      return value;
    }
    // A small LRU may evict a queued request before it is dispatched.
    // Rejoin that read instead of issuing (and charging) a second request.
    let request=pending.get(key);
    if (request) hits++;
    else {
      misses++;
      request=load(key,id,index);
      pending.set(key,request);
      request.then(bytes=>{
        pending.delete(key);
        // Never resurrect a page evicted while the transfer was in flight.
        if (cache.get(key)===request) cache.set(key,bytes);
      },()=>{
        pending.delete(key);
        if (cache.get(key)===request) cache.delete(key);
      });
    }
    if (cache.size>=capacity) cache.delete(cache.keys().next().value);
    cache.set(key,request);
    return request;
  }
  function stats() {
    const data={received,hits,pages:cache.size};
    if (cachedReads) data.resident={reads:cachedReads,bytes:cachedBytes};
    if (reader) data.pace=reader.stats();
    if (width>1) data.readWindow={width,batches,overlapped};
    return data;
  }
  function checkedId(name,offset,size) {
    const id=ids.get(name);
    if (id===undefined || ![offset,size].every(n=>Number.isSafeInteger(n) && n>=0) ||
        offset+size>files[id].bytes) throw RangeError('invalid asset range');
    return id;
  }
  // Only a complete, resolved range may skip the asynchronous retry. Don't
  // promote a partial hit: the caller will use the normal bounded read path.
  function readCachedAt(name,offset,size) {
    const id=checkedId(name,offset,size);
    if (!size) return new Uint8Array();
    if (size>131072) return;
    const first=Math.floor(offset/65536),last=Math.floor((offset+size-1)/65536);
    for (let i=first;i<=last;i++)
      if (!(cache.get(id+'/'+i) instanceof Uint8Array)) return;
    const out=new Uint8Array(size);
    for (let i=first,done=0;i<=last;i++) {
      const key=id+'/'+i,data=cache.get(key),start=(offset+done)%65536;
      const n=Math.min(size-done,data.length-start);
      out.set(data.subarray(start,start+n),done);
      done+=n;
      cache.delete(key);
      cache.set(key,data);
      hits++;
    }
    if (width>1 && last!==first) batches++;
    cachedReads++;
    cachedBytes+=size;
    return out;
  }
  function observePages(observer) {
    if (pageObserver || typeof observer!=='function') throw Error('invalid page observer');
    pageObserver=observer;
    return ()=>{if (pageObserver===observer) pageObserver=undefined;};
  }
  return {files,stats,readCachedAt,observePages,receivedBytes:()=>received,async readAt(name,offset,size) {
    const id=checkedId(name,offset,size);
    const out=new Uint8Array(size);
    for (let done=0;done<size;) {
      const pos=offset+done,index=Math.floor(pos/65536);
      // A 128 KiB guest read can straddle three pages. Only overlap pages
      // already requested by this read, leaving pacing and priority to the reader.
      let pages;
      if (width>1 && size-done>65536-pos%65536) {
        const count=Math.min(width,Math.ceil((pos%65536+size-done)/65536));
        // Count only windows that actually start multiple misses. A cache
        // hit or a join of an outstanding request contributes no overlap.
        const before=misses;
        const requests=Array.from({length:count},(_,i)=>page(id,index+i));
        batches++;
        if (misses-before>1) overlapped++;
        pages=await Promise.all(requests);
      }
      const count=pages?.length??1;
      for (let i=0;i<count;i++) {
        const data=pages?pages[i]:await page(id,index);
        const start=(offset+done)%65536,n=Math.min(size-done,data.length-start);
        if (n<=0) throw Error('invalid asset range');
        out.set(data.subarray(start,start+n),done);
        done+=n;
      }
    }
    return out;
  }};
}
