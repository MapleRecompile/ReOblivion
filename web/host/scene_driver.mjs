// The opening cell uses synthetic unmapped PCs for short, synchronous
// guest methods. Keep runs of these methods on the current guest stack.
// Real imports (including Present), faults, and unknown PCs always go
// back to the runtime. Cap both the chain and each continuation.
export function sceneDriver(w,scene) {
  const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
  const stop={reason:'unmapped',pc:0};
  const unmapped=3;
  function run(budget) {
    let status=w.run(budget);
    if (status!==unmapped || budget!==65536) return status;
    const handler=scene();
    if (!handler?.active()) return status;
    for (let i=0;i<32 && status===unmapped;i++) {
      stop.pc=cpu[8];
      if (!handler.resume(stop)) break;
      status=w.run(1024);
      // Avoid forcing a thread switch for an ordinary stretch of
      // translated code following the last synthetic stop.
      if (!status) return w.run(budget);
    }
    return status;
  }
  return {...w,run};
}
