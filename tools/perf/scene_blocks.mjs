// Sample retired, translated blocks only. A geometrically distributed gap
// permits restarting after an import without bias toward long guest runs.
// Never return to the scheduler at an internal sampling boundary.
export function sceneBlocks(driver,period=128) {
  if (!Number.isInteger(period) || period<2 || period>65536) throw RangeError('sample period');
  const hits=new Map();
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
      hits.set(va,(hits.get(va)??0)+1);
      samples++;
      budget-=n;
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
    return {period,samples,distinct:hits.size,blocks:top(hits),pages:top(pages)};
  }
  return {run,snapshot};
}
