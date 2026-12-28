// Keep the player's original yield points at turn 0, 2048, 4096, ...
// The runtime ends a batch before a task switch or after any regular import,
// including Present. The caller still handles I/O, input, audio and display.
export function batchPoll(rt) {
  // Only the verified opt-in helper requests continuous batching. Keep
  // fallback JS polling adaptive if Wasm could not be initialized.
  const cooldown=rt.sidecarActive===true && rt.continuousBatch===true?0:7;
  let skip=0,bursts=0;
  const progress={count:0};
  return {
    get count(){return progress.count;},
    next(i) {
      if (skip) {
        progress.count=1;
        if (!(i%2048)) skip--;
        return rt.poll(65536);
      }
      const limit=2048-(i+2047)%2048;
      const stop=rt.pollBatch(limit,65536,progress);
      if (!(progress.count>=1 && progress.count<=limit))
        throw Error('poll batch crossed yield boundary');
      bursts++;
      if (progress.count===limit) {
        // More than half the original calls still reached the outer loop.
        // Normally use the single-turn path for seven windows.
        if (bursts>1024) skip=cooldown;
        bursts=0;
      }
      return stop;
    }
  };
}
