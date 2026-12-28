// Test-only. A boosted scheduler.yield can outrun fetch callbacks. Use an
// ordinary task boundary while a page is pending, even with ample reserve.
export function musicTask(service,now=()=>performance.now()) {
  let attempts=0,start=0,lead;
  const report=seconds=>{lead=Math.min(lead,seconds);};
  return function next() {
    lead=Infinity;
    if (!service?.(report)) {
      attempts=0;
      return 'yield';
    }
    const t=now();
    if (!attempts) start=t;
    // An early packet carries only ~2.7 s. Leave startup, recovery and
    // low/unknown reserve on the original policy. Once in fallback, keep
    // the background boundary until all pending reads have drained.
    if (++attempts<=2 && t-start<64 && Number.isFinite(lead) && lead>=3)
      return 'user-visible';
    attempts=3;
    return 'background';
  };
}
