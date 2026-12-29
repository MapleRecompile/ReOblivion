// The Worker pump has at most one outstanding yield. Let fetch callbacks
// run first, then restore normal task priority once a music page arrives.
export function musicResume(scheduler,Controller=globalThis.TaskController) {
  let waiting;
  const noop=()=>{};
  async function park() {
    if (!Controller) return scheduler.postTask(noop,{priority:'background'});
    const task=new Controller({priority:'background'});
    waiting=task;
    try {
      await scheduler.postTask(noop,{signal:task.signal});
    } finally {
      if (waiting===task) waiting=undefined;
    }
  }
  function ready() {
    if (!waiting) return;
    const task=waiting;
    waiting=undefined;
    task.setPriority('user-visible');
  }
  return {park,ready};
}
