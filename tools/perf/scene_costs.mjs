// Diagnostic only. Measure synchronous CPU occupancy of the actual Wasm
// entry and draw calls. Never await a pending result or change its identity.
export function sceneCosts(driver,target,now=()=>performance.now(),stride=1) {
  if (!Number.isInteger(stride) || stride<1 || stride>1024 || (stride&(stride-1)))
    throw RangeError('expected a power-of-two sampling stride');
  const {run}=driver,{drawProgrammable,drawIndexed}=target;
  let active=false,inside=false,guest=0,draw=0,calls=0,drawCalls=0,fixed=0,fixedCalls=0;
  function guestRun(budget) {
    const start=now();
    const status=run.call(this,budget);
    guest+=now()-start;
    calls++;
    return status;
  }
  // Time one uniformly chosen call per group, including the last partial
  // group with the same inclusion probability. Avoid phase-locking to the
  // game's repeating import sequences. This is an estimate at stride > 1.
  let seed=0x74cda31c,due=0,sampled=0;
  function choose() {
    seed^=seed<<13;
    seed^=seed>>>17;
    seed^=seed<<5;
    due=sampled*stride+(seed&(stride-1));
  }
  function sampledRun(budget) {
    if (calls++!==due) return run.call(this,budget);
    const start=now();
    const status=run.call(this,budget);
    guest+=(now()-start)*stride;
    sampled++;
    choose();
    return status;
  }
  function wrap(fn,isFixed) {
    return function(packet,query) {
      if (inside) return fn.call(this,packet,query);
      inside=true;
      const start=now();
      try { return fn.call(this,packet,query); }
      finally {
        const elapsed=now()-start;
        if (isFixed) {
          fixed+=elapsed;
          fixedCalls++;
        }
        draw+=elapsed;
        drawCalls++;
        inside=false;
      }
    };
  }
  const programmable=wrap(drawProgrammable,false),indexed=wrap(drawIndexed,true);
  function stop() {
    if (!active) return;
    driver.run=run;
    target.drawProgrammable=drawProgrammable;
    target.drawIndexed=drawIndexed;
    active=false;
  }
  return {
    // Skip startup and the first two frames. Odd frames get probes, even
    // frames keep the original functions as adjacent controls.
    begin(frame) {
      if (active) throw Error('unfinished scene cost interval');
      if (frame<3 || frame%2===0) return;
      guest=draw=calls=drawCalls=fixed=fixedCalls=0;
      if (stride>1) {
        sampled=0;
        choose();
      }
      driver.run=stride===1?guestRun:sampledRun;
      target.drawProgrammable=programmable;
      target.drawIndexed=indexed;
      active=true;
    },
    finish() {
      if (!active) return;
      stop();
      return {...(stride>1?{stride,sampled}:{}),guestUs:Math.round(guest*1000),drawUs:Math.round(draw*1000),fixedUs:Math.round(fixed*1000),calls,drawCalls,fixedCalls};
    },
    stop
  };
}
