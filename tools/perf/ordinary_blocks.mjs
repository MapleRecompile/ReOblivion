import {sceneBlocks} from './scene_blocks.mjs';

// Preserve one random stream across frames and both time windows.
// Split budgets internally without inventing scheduler returns.
export function ordinaryBlocks(driver,period=512,threshold=80000,trace) {
  const normal=driver.run,frameCounts=new Map(),counts=new Map();
  const windows=[5000,35000].map(start=>({start,end:start+15000,frames:0,skipped:0,entries:0,samples:0}));
  const base={...driver,run:normal};
  function record(id) {frameCounts.set(id,(frameCounts.get(id)??0)+1);}
  const sampler=sceneBlocks(base,period,false,trace?undefined:record,trace?.(base,record));
  let index=-1,entries=0,previous=0;
  driver.run=n=>{
    if(index<0) return normal(n);
    return ++entries>threshold?normal(n):sampler.run(n);
  };
  return {
    present(frame,elapsed) {
      if(elapsed<previous) throw Error('non-monotone time');
      if(index>=0) {
        const w=windows[index];
        if(entries>threshold || elapsed>w.end || !entries) w.skipped++;
        else {
          w.frames++;
          w.entries+=entries;
          for(const [pc,n] of frameCounts) {
            let row=counts.get(pc);
            if(!row) counts.set(pc,row=[pc,0,0]);
            row[index+1]+=n;
            w.samples+=n;
          }
          if(counts.size>32000) throw Error('ordinary PC inventory limit');
        }
        frameCounts.clear();
        entries=0;
      }
      previous=elapsed;
      index=windows.findIndex(w=>elapsed>=w.start && elapsed<w.end);
    },
    result() {
      if(previous<windows[1].end) return;
      return {period,threshold,windows,counts:[...counts.values()].sort((a,b)=>a[0]-b[0])};
    },
    restore(){driver.run=normal;}
  };
}
