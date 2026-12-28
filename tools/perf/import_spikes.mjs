// Disposable Chrome acceptance only. Keep call sites and public import
// names, never arguments or stack contents. Reduce outside the timed draw.
export function importSpikes(capacity=524288) {
  const sites=new Uint32Array(capacity),symbols=new Array(capacity);
  const kept=new Uint32Array(capacity),names=new Array(capacity);
  const callers=new Uint32Array(capacity),savedCallers=new Uint32Array(capacity);
  let active=false,count=0,peak,total=0;
  return {
    start(){active=true;},
    commit(site,symbol,next) {
      if (!active) return;
      if (count<capacity) {
        sites[count]=site;
        symbols[count]=symbol;
        // This wrapper jumps directly to EnterCriticalSection, so the
        // validated return PC still points into the calling routine.
        if (site===0x401010) callers[count]=next;
      }
      count++;
    },
    present(frame,ms,draws,endMs) {
      total+=count;
      if (!peak || count>peak.count) {
        const n=Math.min(count,capacity);
        kept.set(sites.subarray(0,n));
        savedCallers.set(callers.subarray(0,n));
        for (let i=0;i<n;i++) names[i]=symbols[i];
        peak={frame,ms,draws,endMs,count,dropped:count-n};
      }
      count=0;
    },
    take() {
      if (!peak) throw Error('empty import window');
      const bySite=new Map(),byCaller=new Map();
      for (let i=0;i<peak.count-peak.dropped;i++) {
        const key=kept[i]+' '+names[i];
        let row=bySite.get(key);
        if (!row) {
          row={site:kept[i],symbol:names[i],hits:0};
          bySite.set(key,row);
        }
        row.hits++;
        if (kept[i]===0x401010 && names[i]==='kernel32.dll!EnterCriticalSection') {
          const pc=savedCallers[i];
          byCaller.set(pc,(byCaller.get(pc)??0)+1);
        }
      }
      peak.top=[...bySite.values()].sort((a,b)=>b.hits-a.hits).slice(0,20);
      if (byCaller.size) peak.enterReturns=[...byCaller].sort((a,b)=>b[1]-a[1]).slice(0,20);
      const result={peak,total};
      total=0;
      peak=undefined;
      return result;
    }
  };
}
export const spikes=importSpikes();
