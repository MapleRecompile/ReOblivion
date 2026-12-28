// Cooperative critical sections. A contended Enter keeps its call frame until
// the owner releases the lock and the scheduler retries it.
export function criticalSections(guest) {
  const records=new Map();
  const mem=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
  const words=new Map([['InitializeCriticalSectionAndSpinCount',2],['InitializeCriticalSection',1],
    ['DeleteCriticalSection',1],['EnterCriticalSection',1],['LeaveCriticalSection',1],
    ['TryEnterCriticalSection',1]]);
  function sync(p,r) {
    mem.setUint32(p,0,true);
    mem.setUint32(p+4,r.depth-1,true);
    mem.setUint32(p+8,r.depth,true);
    mem.setUint32(p+12,r.owner,true);
    mem.setUint32(p+16,0,true);
    mem.setUint32(p+20,r.spin,true);
  }
  function check(p,thread) {
    if (!thread || thread!==(thread>>>0)) throw Error('critical section caller');
    if (p!==(p>>>0) || p<65536 || p%4 || p+24>guest.length) throw RangeError('critical section address');
  }
  // Keep references to the same records used by the scheduler. Check the
  // full address even on a hit; collisions always go through the map.
  // A prime count spreads both contiguous 24-byte records and locks at
  // identical offsets on separate guest pages.
  const slots=509,cache=new Array(slots).fill(null);
  function change(p,thread,leave,probe=false) {
    check(p,thread);
    const slot=p%slots;
    let r=cache[slot];
    if (r?.p!==p) {
      r=records.get(p);
      if (!r) throw Error('unknown critical section');
      cache[slot]=r;
    }
    if (leave) {
      if (r.owner!==thread) throw Error('leave by non-owner');
      if (--r.depth===0) r.owner=0;
    } else {
      if (r.owner && r.owner!==thread) return probe?0:{waitFor:r.owner};
      r.owner=thread;
      r.depth++;
    }
    sync(p,r);
    return leave?0:1;
  }
  function scalar(name) {
    if (name==='EnterCriticalSection') return (thread,p)=>change(p,thread,false);
    if (name==='LeaveCriticalSection') return (thread,p)=>change(p,thread,true);
  }
  function call(name,[p,spin=0],thread) {
    if (!words.has(name)) throw Error('critical section caller');
    if (name==='EnterCriticalSection' || name==='LeaveCriticalSection' || name==='TryEnterCriticalSection') {
      const result=change(p,thread,name==='LeaveCriticalSection',name==='TryEnterCriticalSection');
      return typeof result==='number'?{eax:result}:result;
    }
    check(p,thread);
    let r=records.get(p);
    if (name.startsWith('Initialize')) {
      if (r) throw Error('already initialized');
      r={p,owner:0,depth:0,spin:spin & 0x7fffffff};
      records.set(p,r);
      sync(p,r);
      return {eax:1};
    }
    if (!r) throw Error('unknown critical section');
    if (r.depth) throw Error('delete while owned');
    const slot=p%slots;
    if (cache[slot]===r) cache[slot]=null;
    records.delete(p);
    return {eax:0};
  }
  return {call,scalar, words: name=>words.get(name), count:()=>records.size,
    available:(p,id)=>!records.get(p)?.owner || records.get(p).owner===id};
}
