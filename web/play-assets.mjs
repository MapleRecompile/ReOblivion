export function assets(files,requestPage=fetch,capacity=2048,version) {
  if (version!==undefined && (typeof version!=='string' || !/^[a-f0-9]{64}$/.test(version)))
    throw TypeError('invalid asset version');
  const base=version?'/asset/'+version+'/':'/asset/';
  if (!Number.isSafeInteger(capacity) || capacity<1) throw RangeError('invalid page cache capacity');
  const ids=new Map(files.map((row,i)=>[row.path,i])),cache=new Map();
  let received=0,hits=0;
  async function page(id,index) {
    const key=id+'/'+index;
    if (cache.has(key)) {
      hits++;
      const value=cache.get(key);
      cache.delete(key);
      cache.set(key,value);
      return value;
    }
    const request=requestPage(base+key).then(async res=>{
      if (!res.ok) throw Error('asset '+key+' HTTP '+res.status);
      const bytes=new Uint8Array(await res.arrayBuffer());
      if (bytes.length!==Math.min(65536,files[id].bytes-index*65536)) throw Error('short page '+key);
      received+=bytes.length;
      return bytes;
    });
    request.catch(()=>{if (cache.get(key)===request) cache.delete(key);});
    if (cache.size>=capacity) cache.delete(cache.keys().next().value);
    cache.set(key,request);
    return request;
  }
  return {files,stats:()=>({received,hits,pages:cache.size}),async readAt(name,offset,size) {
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
