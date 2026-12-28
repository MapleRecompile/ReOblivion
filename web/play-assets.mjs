export function assets(files,requestPage=fetch,capacity=2048,version,reader) {
  if (version!==undefined && (typeof version!=='string' || !/^[a-f0-9]{64}$/.test(version)))
    throw TypeError('invalid asset version');
  const base=version?'/asset/'+version+'/':'/asset/';
  if (!Number.isSafeInteger(capacity) || capacity<1) throw RangeError('invalid page cache capacity');
  const ids=new Map(files.map((row,i)=>[row.path,i])),cache=new Map(),pending=new Map();
  let received=0,hits=0;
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
      request=load(key,id,index);
      pending.set(key,request);
      request.then(()=>pending.delete(key),()=>{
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
    if (reader) data.pace=reader.stats();
    return data;
  }
  return {files,stats,async readAt(name,offset,size) {
    const id=ids.get(name);
    if (id===undefined || ![offset,size].every(n=>Number.isSafeInteger(n) && n>=0) ||
        offset+size>files[id].bytes) throw RangeError('invalid asset range');
    const out=new Uint8Array(size);
    for (let done=0;done<size;) {
      const pos=offset+done,data=await page(id,Math.floor(pos/65536));
      const start=pos%65536,n=Math.min(size-done,data.length-start);
      if (n<=0) throw Error('invalid asset range');
      out.set(data.subarray(start,start+n),done);
      done+=n;
    }
    return out;
  }};
}
