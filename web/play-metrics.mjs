import {FRAME_BUDGET_MS} from './telemetry.mjs';

// Submission timing, not monitor refreshes. Don't let the startup load
// become the first frame interval or drop a stall across a reporting boundary.
export function playMetrics(start) {
  const intervals=new Float64Array(120);
  const waits=new Float64Array(intervals.length),yields=new Float64Array(intervals.length);
  const arrivals=new Float64Array(intervals.length);
  let previous,frames=0,last=start,seen=0,bytes=0;
  let waitMs=0,yieldMs=0,atPresent=0;
  function windowStats() {
    const length=Math.min(intervals.length,frames-1);
    if (length<1) return {intervals:0,overBudget:0,p95Ms:null,p99Ms:null,worst:null};
    const sorted=intervals.slice(0,length).sort();
    const peak=sorted[length-1],i=intervals.indexOf(peak);
    const round=ms=>Math.round(ms*100)/100;
    const worst={ms:round(peak),waitMs:round(waits[i]),yieldMs:round(yields[i]),received:arrivals[i]};
    let overBudget=0;
    for (const dt of sorted) if (dt>FRAME_BUDGET_MS+1e-7) overBudget++;
    return {intervals:length,overBudget,worst,p95Ms:Math.round(sorted[Math.ceil(length*0.95)-1]),
      p99Ms:round(sorted[Math.ceil(length*0.99)-1])};
  }
  return {
    wait(ms) {waitMs+=ms;},
    yield(ms) {yieldMs+=ms;},
    present(now,received=0) {
      if (previous!==undefined) {
        const i=(frames-1)%intervals.length;
        intervals[i]=now-previous;
        waits[i]=waitMs;
        yields[i]=yieldMs;
        arrivals[i]=received-atPresent;
      }
      waitMs=yieldMs=0;
      atPresent=received;
      previous=now;
      frames++;
    },
    sample(now,assets) {
      const dt=now-last;
      if (dt<1000 && !(frames===1 && !seen)) return;
      const {received,hits,pages,pace,ioWorker}=assets.stats();
      const row={frames,fps:Math.round((frames-seen)*1000/Math.max(1,dt)),...windowStats(),
        received,hits,pages,...(pace?{pace}:{}),...(ioWorker?{ioWorker}:{}),
        bytesPerSecond:Math.round((received-bytes)*1000/Math.max(1,dt))};
      last=now;
      seen=frames;
      bytes=received;
      return row;
    }
  };
}
