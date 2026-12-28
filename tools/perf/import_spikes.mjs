// Disposable Chrome acceptance only. Keep call sites and public import
// names, never arguments or stack contents. Reduce outside the timed draw.
export function importSpikes(capacity=524288) {
  const sites=new Uint32Array(capacity),symbols=new Array(capacity);
  const kept=new Uint32Array(capacity),names=new Array(capacity);
  let active=false,count=0,peak,total=0;
  return {
    start(){active=true;},
    commit(site,symbol) {
      if (!active) return;
      if (count<capacity) {
        sites[count]=site;
        symbols[count]=symbol;
      }
      count++;
    },
    present(frame,ms,draws) {
      total+=count;
      if (!peak || count>peak.count) {
        const n=Math.min(count,capacity);
        kept.set(sites.subarray(0,n));
        for (let i=0;i<n;i++) names[i]=symbols[i];
        peak={frame,ms,draws,count,dropped:count-n};
      }
      count=0;
    },
    take() {
      if (!peak) throw Error('empty import window');
      const bySite=new Map();
      for (let i=0;i<peak.count-peak.dropped;i++) {
        const key=kept[i]+' '+names[i];
        let row=bySite.get(key);
        if (!row) {
          row={site:kept[i],symbol:names[i],hits:0};
          bySite.set(key,row);
        }
        row.hits++;
      }
      peak.top=[...bySite.values()].sort((a,b)=>b.hits-a.hits).slice(0,20);
      const result={peak,total};
      total=0;
      peak=undefined;
      return result;
    }
  };
}
export const spikes=importSpikes();
