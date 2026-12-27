// Replay logical 64 KiB file pages in observed read order. This deliberately
// excludes index pages, content deduplication, compression and prefetch.
export function pageReuse(capacities=[512,1024,1536]) {
  const pageBytes=65536;
  const files=new Map();
  if (!capacities.length || capacities.some(n=>!Number.isSafeInteger(n) || n<=0))
    throw RangeError('invalid page capacity');
  const caches=capacities.map(pages=>({pages,lru:new Map(),reloads:0}));
  let touches=0,unique=0,demand;
  // Keep the startup working set warm. Presentation intervals measure demand,
  // not elapsed time or bytes actually transferred by a range request.
  function startDemand() {
    demand={baseline:unique,intervals:[],pending:new Map(),peak:null};
  }
  function present() {
    if (!demand) return;
    const {pending,intervals,peak}=demand;
    const count=[...pending.values()].reduce((sum,n)=>sum+n,0);
    intervals.push(count);
    if (count>(peak?.pages??0))
      demand.peak={present:intervals.length,pages:count,files:Object.fromEntries(pending)};
    pending.clear();
  }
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
      if (first) {
        ids.set(i,unique++);
        if (demand) demand.pending.set(file,(demand.pending.get(file)??0)+1);
      }
      const key=ids.get(i);
      for (const cache of caches) {
        const hit=cache.lru.delete(key);
        if (!first && !hit) cache.reloads++;
        cache.lru.set(key,true);
        if (cache.lru.size>cache.pages) cache.lru.delete(cache.lru.keys().next().value);
      }
    }
  }
  // IDs are monotonic in first-use order. Resolve the winning interval
  // once, outside the read path, without logging every touch.
  function peakRanges({baseline,intervals,peak}) {
    const start=intervals.slice(0,peak.present-1).reduce((n,k)=>n+k,baseline);
    return Object.fromEntries(Object.keys(peak.files).sort().map(name=>{
      const pages=[];
      for (const [index,id] of files.get(name))
        if (id>=start && id<start+peak.pages) pages.push(index);
      const runs=[];
      for (const page of pages.sort((a,b)=>a-b)) {
        const last=runs.at(-1);
        if (last && last[0]+last[1]===page) last[1]++;
        else runs.push([page,1]);
      }
      return [name,runs];
    }));
  }
  function snapshot() {
    const firstUse=demand && {baseline:demand.baseline,intervals:[...demand.intervals],
      peak:demand.peak && {...demand.peak,ranges:peakRanges(demand)},pending:Object.fromEntries(demand.pending)};
    return {pageBytes,touches,unique,...(firstUse?{firstUse}:{}),files:Object.fromEntries(
      [...files].map(([name,ids])=>[name,ids.size])),
      lru:caches.map(({pages,reloads})=>({pages,reloads,hits:touches-unique-reloads}))};
  }
  // Inclusive, one-based Present numbers. Preserve order across archives.
  function firstRanges(first,last) {
    if (!demand || !Number.isInteger(first) || !Number.isInteger(last) ||
        first<1 || first>last || last>demand.intervals.length) throw RangeError('invalid page interval');
    const before=n=>demand.intervals.slice(0,n).reduce((a,b)=>a+b,demand.baseline);
    const start=before(first-1),end=before(last),ordered=new Array(end-start);
    for (const [name,ids] of files)
      for (const [page,id] of ids)
        if (id>=start && id<end) ordered[id-start]=[name,page];
    const ranges=[];
    for (const [name,page] of ordered) {
      const prev=ranges.at(-1);
      if (prev && prev[0]===name && prev[1]+prev[2]===page) prev[2]++;
      else ranges.push([name,page,1]);
    }
    return ranges;
  }
  return {read,snapshot,startDemand,present,firstRanges};
}
