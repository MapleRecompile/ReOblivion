// The output is a bounded histogram of translated PCs, never memory or arguments.
import {sceneBlocks} from './scene_blocks.mjs';

export function lateBlocks(driver,threshold=80000,period=128) {
  const normal=driver.run;
  const base={...driver,run:normal};
  let active=false,entries=0,first,second,sampler,best;
  driver.run=n=>{
    if (!active || ++entries<=threshold) return normal(n);
    if (!sampler) {
      first=new Map();
      second=new Map();
      let odd=false;
      sampler=sceneBlocks(base,period,false,pc=>{
        const counts=(odd=!odd)?first:second;
        counts.set(pc,(counts.get(pc)??0)+1);
      });
    }
    return sampler.run(n);
  };
  return {
    present(frame,elapsed,ms,draws) {
      if (sampler && (!best || entries>best.entries)) {
        const {samples,distinct}=sampler.snapshot();
        const counts=[...new Set([...first.keys(),...second.keys()])].sort((a,b)=>a-b)
          .map(pc=>[pc,first.get(pc)??0,second.get(pc)??0]);
        if (counts.length!==distinct || distinct>32000) throw Error('spike block inventory');
        best={frame,elapsed,ms,draws,entries,threshold,period,samples,counts};
      }
      active=elapsed>=91000 && elapsed<117000;
      entries=0;
      sampler=first=second=undefined;
    },
    result(){return best;},
    restore(){driver.run=normal;}
  };
}
