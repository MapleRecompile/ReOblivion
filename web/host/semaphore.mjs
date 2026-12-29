const signatures=new Map(Object.entries({
  CreateSemaphoreA:4,ReleaseSemaphore:3,WaitForSingleObject:2,CloseHandle:1
}));
const first=0x60000000,limit=0x61000000,forever=0xffffffff;
export function semaphores(guest,time) {
  const objects=new Map(),waits=new Map();
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  let next=first;
  function call(name,[a,b,c,d],thread,frame) {
    if (name==='CreateSemaphoreA') {
      if (a || d) return {pending:'named or inherited semaphore'};
      if (!(c>0 && c<=0x7fffffff && b<=c)) return {eax:0,error:87};
      if (next>=limit) return {eax:0,error:8};
      const handle=next;
      next+=4;
      objects.set(handle,{value:b,maximum:c});
      return {eax:handle};
    }
    const object=objects.get(a);
    if (!object) {
      if (a<first || a>=limit) return {pending:'unclassified wait handle'};
      return {eax:name==='WaitForSingleObject'?forever:0,error:6};
    }
    switch (name) {
      case 'CloseHandle':
        if ([...waits.values()].some(w=>w.handle===a)) return {pending:'close during wait'};
        object.value=0;
        objects.delete(a);
        return {eax:1};
      case 'ReleaseSemaphore':
        if (!b || b>0x7fffffff) return {eax:0,error:87};
        if (b+object.value>object.maximum) return {eax:0,error:298};
        if (c) {
          if (c<65536 || c+4>guest.length || (frame && c<frame.end && c+4>frame.start))
            throw RangeError('invalid semaphore output');
          view.setUint32(c,object.value,true);
        }
        object.value+=b;
        return {eax:1};
      case 'WaitForSingleObject': {
        const prior=waits.get(thread);
        if (prior && (prior.handle!==a || prior.timeout!==b)) throw Error('different pending wait');
        const now=time.microseconds();
        if (prior && prior.deadline<=now) {
          waits.delete(thread);
          return {eax:258};
        }
        if (object.value) {
          object.value--;
          waits.delete(thread);
          return {eax:0};
        }
        if (!b) return {eax:258};
        const wait=prior??{handle:a,timeout:b,deadline:b===forever?Infinity:now+b*1000};
        waits.set(thread,wait);
        return {pending:'wait',handle:a,deadline:wait.deadline};
      }
      default: throw Error('unexpected semaphore call');
    }
  }
  // A pending semaphore wait pins the handle until its retry. Avoid a
  // second map lookup for every scheduler scan; only call() consumes it.
  function watch(handle) {
    const object=objects.get(handle);
    if (object) return ()=>object.value>0;
  }
  return {words:name=>signatures.get(name),call,watch,ready:h=>objects.get(h)?.value>0,count:()=>objects.size};
}
