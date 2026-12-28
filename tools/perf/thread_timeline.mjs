// Charge one wall-clock interval to the selected task or an explicit wait.
// start and take may use the exact timestamps captured by the renderer.
export function threadClock(clock=()=>performance.now()) {
  let active=1,owner=1,last,frame;
  const empty=()=>({ms:{},switches:0,io:0,yield:0});
  function cut(now=clock()) {
    if (!(now>=last)) throw Error('invalid thread clock');
    frame.ms[owner]=(frame.ms[owner]??0)+(now-last);
    last=now;
  }
  function select(id) {
    if (frame) {
      if (owner!==active || active===id) throw Error('bad guest switch');
      cut();
      frame.switches++;
    }
    active=owner=id;
  }
  function pause(reason) {
    if (!frame) return;
    if (owner!==active || !['io','yield','probe'].includes(reason)) throw Error('bad pause');
    cut();
    owner=reason;
    if (reason!=='probe') frame[reason]++;
  }
  function resume() {
    if (!frame) return;
    if (owner===active) throw Error('bad resume');
    cut();
    owner=active;
  }
  function start(at=clock(),id=active) {
    if (frame) throw Error('already timing');
    last=at;
    active=owner=id;
    frame=empty();
  }
  function take(at=clock(),finish=false) {
    if (owner!==active || !frame) throw Error('bad sample');
    cut(at);
    const result=frame;
    frame=finish?undefined:empty();
    return result;
  }
  return {select,pause,resume,start,take};
}
