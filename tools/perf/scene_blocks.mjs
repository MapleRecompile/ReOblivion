// Sample retired, translated blocks only. A geometrically distributed gap
// permits restarting after an import without bias toward long guest runs.
// Never return to the scheduler at an internal sampling boundary.
export function sceneBlocks(driver,period=128,paired=globalThis.process?.argv?.includes('--profile-targets'),onSample,follow) {
  if (!Number.isInteger(period) || period<2 || period>65536) throw RangeError('sample period');
  const hits=new Map();
  const edges=paired?[]:null;
  let samples=0,seed=0x74cda31c;
  const slope=Math.log1p(-1/period);
  function next() {
    seed^=seed<<13;
    seed^=seed>>>17;
    seed^=seed<<5;
    return 1+Math.floor(Math.log((seed>>>0)/4294967296)/slope);
  }
  function run(budget) {
    while (budget>0) {
      const n=next();
      if (n>budget) return driver.run(budget);
      const status=driver.run(n);
      if (status) return status;
      const va=driver.last()>>>0;
      if (edges) edges.push(va,driver.pc()>>>0);
      onSample?.(va);
      hits.set(va,(hits.get(va)??0)+1);
      samples++;
      budget-=n;
      // A path probe spends the caller's remaining budget in-place.
      const path=follow?.(va,budget);
      if (path) {
        if (!Number.isInteger(path.used) || path.used<0 || path.used>budget) throw RangeError('path budget');
        if (path.status) return path.status;
        budget-=path.used;
      }
    }
    return 0;
  }
  function snapshot() {
    const pages=new Map();
    for (const [pc,n] of hits) {
      const page=pc-pc%4096;
      pages.set(page,(pages.get(page)??0)+n);
    }
    function top(map) {
      return [...map].sort(([a,x],[b,y])=>y-x||a-b).slice(0,32)
        .map(([pc,count])=>({pc:'0x'+pc.toString(16),count}));
    }
    const result={period,samples,distinct:hits.size,blocks:top(hits),pages:top(pages)};
    // Learn likely targets in the first half only. Keep the later half
    // separate so even singleton sources cannot inflate held-out coverage.
    if (edges) {
      const rows=new Map();
      const split=Math.floor(samples/2);
      for (let i=0;i<samples;i++) {
        const src=edges[i*2],dst=edges[i*2+1];
        let targets=rows.get(src);
        if (!targets) rows.set(src,targets=new Map());
        let row=targets.get(dst);
        if (!row) targets.set(dst,row=[src,dst,0,0]);
        row[i<split?2:3]++;
      }
      result.targets=Array.from(rows.values()).flatMap(m=>[...m.values()]);
    }
    return result;
  }
  return {run,snapshot};
}
