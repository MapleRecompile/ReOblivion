// Replay logical 64 KiB file pages in observed read order. This deliberately
// excludes index pages, content deduplication, compression and prefetch.
export function pageReuse(capacities=[512,1024,1536]) {
  const pageBytes=65536;
  const files=new Map();
  if (!capacities.length || capacities.some(n=>!Number.isSafeInteger(n) || n<=0))
    throw RangeError('invalid page capacity');
  const caches=capacities.map(pages=>({pages,lru:new Map(),reloads:0}));
  let touches=0,unique=0;
  function read({name,offset,size}) {
    if (!name || !Number.isSafeInteger(offset) || offset<0 || !Number.isSafeInteger(size) ||
        size<0 || !Number.isSafeInteger(offset+size)) throw RangeError('invalid page read');
    if (!size) return;
    const file=name.toLowerCase();
    if (!files.has(file)) files.set(file,new Map());
    const ids=files.get(file);
    for (let i=Math.floor(offset/pageBytes);i<Math.ceil((offset+size)/pageBytes);i++) {
      touches++;
      const first=!ids.has(i);
      if (first) ids.set(i,unique++);
      const key=ids.get(i);
      for (const cache of caches) {
        const hit=cache.lru.delete(key);
        if (!first && !hit) cache.reloads++;
        cache.lru.set(key,true);
        if (cache.lru.size>cache.pages) cache.lru.delete(cache.lru.keys().next().value);
      }
    }
  }
  function snapshot() {
    return {pageBytes,touches,unique,files:Object.fromEntries(
      [...files].map(([name,ids])=>[name,ids.size])),
      lru:caches.map(({pages,reloads})=>({pages,reloads,hits:touches-unique-reloads}))};
  }
  return {read,snapshot};
}
