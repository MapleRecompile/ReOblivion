// The opening cell uses synthetic unmapped PCs for short, synchronous
// guest methods. Keep runs of these methods on the current guest stack.
// Only consume verified pairs of allocator locks or temporary references.
// Present, unmatched imports, faults and unknown PCs return to the runtime.
export function sceneDriver(w,scene) {
  const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
  const stop={reason:'unmapped',pc:0};
  const unmapped=3;
  function run(budget) {
    if (budget!==65536) return w.run(budget);
    const handler=scene();
    // Older engines expose only run. Use one dispatcher for the entire
    // synchronous chain, including the short continuations.
    const execute=w.run_scene??w.run;
    // Grouped guest blocks are independent of the rendering profile.
    if (!handler?.active()) return execute(budget);
    let status=execute(budget);
    for (let i=0;i<32;i++) {
      if (status===unmapped) {
        stop.pc=cpu[8];
        // Only active character hooks install the convex support marker.
        // Older engines and rejected inputs use the existing JS handler.
        if (!(stop.pc===0x400180 && w.scene_support?.()) && !handler.resume(stop)) break;
      } else if (status===2 && cpu[8]===0xc00160) {
        if (!handler.allocate?.(cpu)) break;
      } else if (status===2 && cpu[8]===0xc00190) {
        if (!handler.temporary?.(cpu)) break;
      } else break;
      status=execute(1024);
      // Avoid forcing a thread switch for an ordinary stretch of
      // translated code following the last synthetic stop.
      if (!status) return execute(budget);
    }
    return status;
  }
  return {...w,run};
}
