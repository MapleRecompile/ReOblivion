export function assets(files,requestPage=fetch,capacity=2048,version,reader) {
  if (version!==undefined && (typeof version!=='string' || !/^[a-f0-9]{64}$/.test(version)))
    throw TypeError('invalid asset version');
  const base=version?'/asset/'+version+'/':'/asset/';
  if (!Number.isSafeInteger(capacity) || capacity<1) throw RangeError('invalid page cache capacity');
  const ids=new Map(files.map((row,i)=>[row.path,i])),cache=new Map(),pending=new Map();
  const held=new Map();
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
  // Preserve resolved bytes or the original in-flight promise. Wrapping
  // either in another async function adds work for every page and join.
  function page(id,index,resident) {
    const key=id+'/'+index;
    const value=cache.get(key);
    if (value!==undefined) {
      hits++;
      cache.delete(key);
      cache.set(key,value);
      return value;
    }
    // A small LRU may evict a queued request before it is dispatched.
    // Rejoin that read instead of issuing (and charging) a second request.
    let request=pending.get(key)??resident??held.get(key)?.bytes;
    if (request) hits++;
    else {
      misses++;
      request=load(key,id,index);
      pending.set(key,request);
      request.then(bytes=>{
        pending.delete(key);
        const owner=held.get(key);
        if (owner) owner.bytes=bytes;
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
    if (id===undefined || !Number.isSafeInteger(offset) || offset<0 ||
        !Number.isSafeInteger(size) || size<0 || offset+size>files[id].bytes) throw RangeError('invalid asset range');
    return id;
  }
  // Only a complete, resolved range may skip the asynchronous retry. Don't
  // promote a partial hit: the caller will use the normal bounded read path.
  function readCachedAt(name,offset,size) {
    const id=checkedId(name,offset,size);
    if (!size) return new Uint8Array();
    if (size>131072) return;
    const first=Math.floor(offset/65536),last=Math.floor((offset+size-1)/65536);
    if (first===last) {
      const key=id+'/'+first,data=cache.get(key),start=offset%65536;
      if (!(data instanceof Uint8Array)) return;
      // Buffer.slice can alias the cache. Only use the native copy for
      // ordinary Uint8Arrays and preserve the existing subclass path.
      let out;
      if (data.constructor===Uint8Array && data.length>=start+size)
        out=Uint8Array.prototype.slice.call(data,start,start+size);
      else {
        out=new Uint8Array(size);
        out.set(data.subarray(start,start+size));
      }
      cache.delete(key);
      cache.set(key,data);
      hits++;
      cachedReads++;
      cachedBytes+=size;
      return out;
    }
    for (let i=first;i<=last;i++)
      if (!(cache.get(id+'/'+i) instanceof Uint8Array)) return;
    const out=new Uint8Array(size);
    for (let i=first,done=0;i<=last;i++) {
      const key=id+'/'+i,data=cache.get(key),start=(offset+done)%65536;
      const n=Math.min(size-done,data.length-start);
      out.set(start===0 && n===data.length?data:data.subarray(start,start+n),done);
      done+=n;
      cache.delete(key);
      cache.set(key,data);
      hits++;
    }
    if (width>1) batches++;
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
      // A 128 KiB guest read can straddle three pages. A miss at the
      // front can evict both later hits from a full LRU. Keep at most
      // two resolved references and still touch the LRU in read order.
      const count=Math.min(3,Math.ceil((pos%65536+size-done)/65536));
      const overlap=width>1 && count>1;
      let pages;
      if (count>1 && (!overlap || cache.size+count-1>capacity)) {
        pages=new Array(count);
        for (let i=1;i<count;i++) {
          const key=id+'/'+(index+i),entry=cache.get(key);
          if (entry instanceof Uint8Array) pages[i]=entry;
          else if (!overlap) {
            // A concurrent tail may finish after eviction while we await
            // the first page. Keep successful bytes local to this range.
            // A failed transfer leaves the normal retry path available.
            pending.get(key)?.then(bytes=>{pages[i]=bytes;},()=>{});
          }
        }
      }
      if (overlap) {
        // Count only windows that actually start multiple misses. A cache
        // hit or a join of an outstanding request contributes no overlap.
        const before=misses;
        pages??=new Array(count);
        for (let i=0;i<count;i++) pages[i]=page(id,index+i,pages[i]);
        batches++;
        if (misses-before>1) overlapped++;
        if (!pages.every(data=>data instanceof Uint8Array)) {
          // A slow sibling keeps the other replies alive in Promise.all.
          // Share those same bytes if another demand evicts them from the
          // LRU. Only a new demand may promote them back into the cache.
          for (let i=0;i<count;i++) {
            const key=id+'/'+(index+i),owner=held.get(key);
            if (owner) owner.users++;
            else held.set(key,{users:1,bytes:pages[i] instanceof Uint8Array?pages[i]:undefined});
          }
          try {pages=await Promise.all(pages);}
          finally {
            for (let i=0;i<count;i++) {
              const key=id+'/'+(index+i);
              if (!--held.get(key).users) held.delete(key);
            }
          }
        }
      }
      for (let i=0;i<count;i++) {
        let data=overlap?pages[i]:page(id,index+i,pages?.[i]);
        if (!overlap && !(data instanceof Uint8Array)) data=await data;
        const start=(offset+done)%65536,n=Math.min(size-done,data.length-start);
        if (n<=0) throw Error('invalid asset range');
        out.set(start===0 && n===data.length?data:data.subarray(start,start+n),done);
        done+=n;
      }
    }
    return out;
  }};
}
