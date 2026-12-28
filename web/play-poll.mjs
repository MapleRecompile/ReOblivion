// Keep the player's original yield points at turn 0, 2048, 4096, ...
// The runtime ends a batch before a task switch or after any regular import,
// including Present. The caller still handles I/O, input, audio and display.
export function batchPoll(rt) {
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
        // For seven windows keep the low-overhead single-turn path.
        if (bursts>1024) skip=7;
        bursts=0;
      }
      return stop;
    }
  };
}
