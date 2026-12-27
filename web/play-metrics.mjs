// Submission timing, not monitor refreshes. Don't let the startup load
// become the first frame interval or drop a stall across a reporting boundary.
export function playMetrics(start) {
  const intervals=new Float64Array(120);
  let previous,frames=0,last=start,seen=0,bytes=0;
  return {
    present(now) {
      if (previous!==undefined) intervals[(frames-1)%intervals.length]=now-previous;
      previous=now;
      frames++;
    },
    sample(now,assets) {
      const dt=now-last;
      if (dt<1000 && !(frames===1 && !seen)) return;
      const {received,hits,pages}=assets.stats();
      const sorted=intervals.slice(0,Math.max(0,frames-1)).sort();
      const row={frames,fps:Math.round((frames-seen)*1000/Math.max(1,dt)),
        p95Ms:sorted.length?Math.round(sorted[Math.ceil(sorted.length*0.95)-1]):null,
        received,hits,pages,bytesPerSecond:Math.round((received-bytes)*1000/Math.max(1,dt))};
      last=now;
      seen=frames;
      bytes=received;
      return row;
    }
  };
}
