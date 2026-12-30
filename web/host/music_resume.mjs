// The Worker pump has at most one outstanding yield. Let fetch callbacks
// run first, then restore normal task priority once a music page arrives.
export function musicResume(scheduler,Controller=globalThis.TaskController) {
  let waiting;
  const noop=()=>{};
  let consecutive=0;
  async function park(timers) {
    if (!Controller) return scheduler.postTask(noop,{priority:'background'});
    const task=new Controller({priority:'background'});
    waiting=task;
    let alarm;
    try {
      // Optional for buffered streams only. Promote the same task, never
      // race the task boundary or the page read. Fall back to background
      // after four timed promotions with no read progress.
      if (timers && consecutive<4) alarm=timers.setTimeout(()=>{
        if (waiting!==task) return;
        consecutive++;
        promote(task);
      },2);
      await scheduler.postTask(noop,{signal:task.signal});
    } finally {
      if (alarm!==undefined) timers.clearTimeout(alarm);
      if (waiting===task) waiting=undefined;
    }
  }
  function ready() {
    consecutive=0;
    if (waiting) promote(waiting);
  }
  function promote(task) {
    waiting=undefined;
    task.setPriority('user-visible');
  }
  return {park,ready};
}

// Only a buffered, verified music request can borrow ordinary frame turns.
// Stop after six turns or 120 ms without a completed read. A normal task
// must still be able to deliver an error, a late reply or a slow page.
export function musicFrameTurns() {
  let count=0,deadline=0;
  function take(source,buffered,now) {
    if (!buffered || !source.pollMusicPage || count>=6 || (count && now>=deadline)) return false;
    if (!source.pollMusicPage()) return false;
    if (!count) deadline=now+120;
    count++;
    return true;
  }
  return {take,reset(){count=0;}};
}
