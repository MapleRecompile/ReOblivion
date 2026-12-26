// Cooperative critical sections. A contended Enter keeps its call frame until
// the owner releases the lock and the scheduler retries it.
export function criticalSections(guest) {
  const records=new Map();
  const mem=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
  const words=new Map([['InitializeCriticalSectionAndSpinCount',2],['InitializeCriticalSection',1],
    ['DeleteCriticalSection',1],['EnterCriticalSection',1],['LeaveCriticalSection',1],
    ['TryEnterCriticalSection',1]]);
  function sync(p,r) {
    const fields=[0,r.depth-1,r.depth,r.owner,0,r.spin];
    fields.forEach((v,i)=>mem.setUint32(p+4*i,v,true));
  }
  function call(name,[p,spin=0],thread) {
    if (!words.has(name) || !thread || thread!==(thread>>>0)) throw Error('critical section caller');
    if (p!==(p>>>0) || p<65536 || p%4 || p+24>guest.length) throw RangeError('critical section address');
    let r=records.get(p);
    if (name.startsWith('Initialize')) {
      if (r) throw Error('already initialized');
      r={owner:0,depth:0,spin:spin & 0x7fffffff};
      records.set(p,r);
      sync(p,r);
      return {eax:1};
    }
    if (!r) throw Error('unknown critical section');
    if (name==='DeleteCriticalSection') {
      if (r.depth) throw Error('delete while owned');
      records.delete(p);
      return {eax:0};
    }
    if (name==='LeaveCriticalSection') {
      if (r.owner!==thread) throw Error('leave by non-owner');
      if (--r.depth===0) r.owner=0;
      sync(p,r);
      return {eax:0};
    }
    if (r.owner && r.owner!==thread)
      return name==='TryEnterCriticalSection' ? {eax:0} : {waitFor:r.owner};
    r.owner=thread;
    r.depth++;
    sync(p,r);
    return {eax:1};
  }
  return {call, words: name=>words.get(name), count:()=>records.size,
    available:(p,id)=>!records.get(p)?.owner || records.get(p).owner===id};
}
