import {sceneCosts} from './scene_costs.mjs';

// Call present after processing each successful Present, starting at keydown.
// Use the original presentation clock. Explicit waits include resumption time.
export function walkCosts(driver,target,now=()=>performance.now(),stride=1) {
  const probe=sceneCosts(driver,target,now,stride),rows=[];
  let start,io=0,yielded=0,readback=0;
  function present(frame,time) {
    if (!Number.isInteger(frame) || frame<0) return;
    if (frame!==rows.length+Number(start!==undefined)) throw Error('missed walk frame');
    if (start!==undefined) {
      const sample=probe.finish();
      const wallUs=Math.round((time-start)*1000);
      const ioUs=Math.round(io*1000),yieldUs=Math.round(yielded*1000),readbackUs=Math.round(readback*1000);
      const runUs=wallUs-ioUs-yieldUs-readbackUs;
      rows.push({frame,wallUs,ioUs,yieldUs,readbackUs,runUs,...sample,
        otherUs:sample?runUs-sample.guestUs-sample.drawUs:undefined});
    }
    start=time;
    io=yielded=readback=0;
    if (frame<44) probe.begin(frame+1);
  }
  return {present,stop:probe.stop,rows,
    wait(ms){io+=ms;},yielded(ms){yielded+=ms;},readback(ms){readback+=ms;}};
}
