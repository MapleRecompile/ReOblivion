// Diagnostic only. Measure synchronous CPU occupancy of the actual Wasm
// entry and draw calls. Never await a pending result or change its identity.
export function sceneCosts(driver,target,now=()=>performance.now()) {
  const {run}=driver,{drawProgrammable,drawIndexed}=target;
  let active=false,inside=false,guest=0,draw=0,calls=0,drawCalls=0,fixed=0,fixedCalls=0;
  function guestRun(budget) {
    const start=now();
    const status=run.call(this,budget);
    guest+=now()-start;
    calls++;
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
      driver.run=guestRun;
      target.drawProgrammable=programmable;
      target.drawIndexed=indexed;
      active=true;
    },
    finish() {
      if (!active) return;
      stop();
      return {guestUs:Math.round(guest*1000),drawUs:Math.round(draw*1000),fixedUs:Math.round(fixed*1000),calls,drawCalls,fixedCalls};
    },
    stop
  };
}
