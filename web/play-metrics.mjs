import {FRAME_BUDGET_MS} from './telemetry.mjs';

// Exact minimum over rolling (t - 10s, t] windows ending between the
// first Present and the latest observation. In a gap the count can only fall, so check the
// left limit before adding each frame. Expiry coincident with a frame is
// counted together with its arrival. Drop this metric on ring overflow.
function rollingCadence() {
  const times=new Float64Array(8192),epsilon=1e-7;
  let first,head=0,count=0,worst=Infinity,overflow=false;
  function expire(cutoff) {
    while (count && times[head]<=cutoff) {
      head=(head+1)%times.length;
      count--;
    }
  }
  return {
    present(now) {
      if (overflow) return;
      first??=now;
      const cutoff=now-10000;
      expire(cutoff-epsilon);
      if (cutoff>first+epsilon) worst=Math.min(worst,count);
      expire(cutoff+epsilon);
      if (count===times.length) {overflow=true;return;}
      times[(head+count++)%times.length]=now;
      if (cutoff>=first) worst=Math.min(worst,count);
    },
    sample(now) {
      if (overflow || first===undefined || now-first<10000) return {};
      expire(now-10000+epsilon);
      worst=Math.min(worst,count);
      return {last10sFps:count/10,worst10sFps:worst/10};
    }
  };
}

// Submission timing, not monitor refreshes. Don't let the startup load
// become the first frame interval or drop a stall across a reporting boundary.
export function playMetrics(start) {
  const rolling=rollingCadence();
  const intervals=new Float64Array(120);
  const waits=new Float64Array(intervals.length),yields=new Float64Array(intervals.length);
  const arrivals=new Float64Array(intervals.length),wakes=new Array(intervals.length);
  let longest;
  let previous,frames=0,last=start,seen=0,bytes=0,network=0;
  let waitMs=0,yieldMs=0,atPresent=0;
  function windowStats() {
    const length=Math.min(intervals.length,frames-1);
    if (length<1) return {intervals:0,overBudget:0,p95Ms:null,p99Ms:null,worst:null};
    const sorted=intervals.slice(0,length).sort();
    const peak=sorted[length-1],i=intervals.indexOf(peak);
    const round=ms=>Math.round(ms*100)/100;
    const worst={ms:round(peak),waitMs:round(waits[i]),yieldMs:round(yields[i]),received:arrivals[i]};
    if (wakes[i]) worst.wake={...wakes[i],ms:round(wakes[i].ms)};
    let overBudget=0;
    for (const dt of sorted) if (dt>FRAME_BUDGET_MS+1e-7) overBudget++;
    const slow=Math.ceil(length/100);
    const low1Fps=length>=100 && peak>0?
      round(1000*slow/sorted.subarray(length-slow).reduce((a,b)=>a+b,0)):null;
    return {intervals:length,overBudget,worst,low1Fps,p95Ms:Math.round(sorted[Math.ceil(length*0.95)-1]),
      p99Ms:round(sorted[Math.ceil(length*0.99)-1])};
  }
  return {
    wait(ms,cause) {
      waitMs+=ms;
      if (cause?.symbol && (!longest || ms>longest.ms)) {
        const {thread,symbol,site,reason}=cause;
        longest={thread,symbol,site,reason,ms};
      }
    },
    yield(ms) {yieldMs+=ms;},
    present(now,received=0) {
      rolling.present(now);
      if (previous!==undefined) {
        const i=(frames-1)%intervals.length;
        intervals[i]=now-previous;
        waits[i]=waitMs;
        wakes[i]=longest;
        yields[i]=yieldMs;
        arrivals[i]=received-atPresent;
      }
      longest=undefined;
      waitMs=yieldMs=0;
      atPresent=received;
      previous=now;
      frames++;
    },
    sample(now,assets) {
      const dt=now-last;
      if (dt<1000 && !(frames===1 && !seen)) return;
      const {received,hits,pages,pace,ioWorker,readWindow,resident}=assets.stats();
      const row={frames,fps:Math.round((frames-seen)*1000/Math.max(1,dt)),...windowStats(),...rolling.sample(now),
        received,hits,pages,...(resident?{resident}:{}),...(pace?{pace}:{}),...(ioWorker?{ioWorker}:{}),...(readWindow?{readWindow}:{}),
        bytesPerSecond:Math.round((received-bytes)*1000/Math.max(1,dt))};
      // Engine loads before play starts. Cache hits count toward received,
      // but neither those nor engine bytes are network traffic for pages.
      if (Number.isFinite(pace?.arrived)) {
        row.pageNetworkBytes=pace.arrived-(pace.engine?.requested??0);
        row.networkBytesPerSecond=Math.round((row.pageNetworkBytes-network)*1000/Math.max(1,dt));
        network=row.pageNetworkBytes;
      }
      last=now;
      seen=frames;
      bytes=received;
      return row;
    }
  };
}
