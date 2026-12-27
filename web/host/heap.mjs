// One owner for the guest heap region. Handles occupy an aligned slot and
// cannot alias any live allocation. Only the observed growable heaps are used.
export function guestHeaps(memory, { startVA, endVA }) {
  const start = Number(startVA), end = Number(endVA);
  if (![start,end].every(v => Number.isSafeInteger(v) && v % 16 === 0) ||
      !(start >= 65536 && end > start && end <= memory.length && end <= 2**32))
    throw RangeError('guest heap bounds');
  const free = [{ address:start, length:end-start }];
  const heaps = new Map();
  let used=0, peak=0;

  function take(bytes) {
    const slot = free.findIndex(r => r.length >= bytes);
    if (slot < 0) return 0;
    const range=free[slot], ptr=range.address;
    range.address += bytes;
    range.length -= bytes;
    if (!range.length) free.splice(slot,1);
    used += bytes;
    peak = Math.max(used,peak);
    return ptr;
  }
  function release(address,length) {
    let lo=0, hi=free.length;
    while (lo < hi) {
      const mid=(lo+hi)>>>1;
      if (free[mid].address < address) lo=mid+1;
      else hi=mid;
    }
    used -= length;
    const right=free[lo], left=free[lo-1];
    if (right && address+length === right.address) {
      length+=right.length;
      free.splice(lo,1);
    }
    if (left && left.address+left.length === address) left.length+=length;
    else free.splice(lo,0,{address,length});
  }
  const aligned = n => Math.max(16,Math.ceil(n/16)*16);
  function allocate(heap, size, zero) {
    const length=aligned(size), ptr=take(length);
    if (ptr) {
      if (zero) memory.fill(0,ptr,ptr+size);
      heap.set(ptr,{size,length});
    }
    return ptr;
  }
  const signatures = new Map([['HeapCreate',3],['HeapAlloc',3],['HeapFree',3],
    ['HeapSize',3],['HeapReAlloc',4],['HeapDestroy',1]]);
  function call(name,args) {
    if (args.length !== signatures.get(name) || args.some(n => n !== (n>>>0)))
      throw Error('invalid heap arguments');
    const [id,flags,ptr,n]=args;
    if (name==='HeapCreate') {
      const [options,initial,maximum]=args;
      if (options & ~1 || maximum) throw Error('unsupported heap configuration');
      if (initial+16>end-start-used) return 0;
      const handle=take(16);
      if (handle) heaps.set(handle,new Map());
      return handle;
    }
    const heap=heaps.get(id);
    if (!heap) throw Error('invalid heap handle');
    if (name==='HeapDestroy') {
      for (const [address,block] of heap) release(address,block.length);
      heaps.delete(id);
      release(id,16);
      return 1;
    }
    const allowed = name==='HeapAlloc' ? 9 : name==='HeapReAlloc' ? 25 : 1;
    if (flags & ~allowed) throw Error('unsupported heap flags');
    if (name==='HeapAlloc') return allocate(heap,ptr,flags&8);
    const block=heap.get(ptr);
    if (!block) throw Error('invalid or foreign heap pointer');
    if (name==='HeapSize') return block.size;
    if (name==='HeapFree') {
      heap.delete(ptr);
      release(ptr,block.length);
      return 1;
    }
    const len=aligned(n);
    if (len <= block.length) {
      if (flags&8 && n>block.size) memory.fill(0,ptr+block.size,ptr+n);
      if (len < block.length) release(ptr+len,block.length-len);
      heap.set(ptr,{size:n,length:len});
      return ptr;
    }
    const extra=len-block.length;
    const slot=free.findIndex(r => r.address===ptr+block.length && r.length>=extra);
    if (slot>=0) {
      const range=free[slot];
      range.address+=extra;
      range.length-=extra;
      if (!range.length) free.splice(slot,1);
      used+=extra;
      peak=Math.max(peak,used);
      if (flags&8) memory.fill(0,ptr+block.size,ptr+n);
      heap.set(ptr,{size:n,length:len});
      return ptr;
    }
    if (flags&16) return 0;
    const out=allocate(heap,n,flags&8);
    if (!out) return 0;
    memory.copyWithin(out,ptr,ptr+block.size);
    heap.delete(ptr);
    release(ptr,block.length);
    return out;
  }
  // Guest-addressable storage for COM locks, disjoint from all Win32 heap
  // allocations. No guest heap handle can release an outstanding reservation.
  function reserve(bytes) {
    if (!Number.isSafeInteger(bytes) || bytes<=0 || bytes>end-start) return;
    const length=aligned(bytes),ptr=take(length);
    if (!ptr) return;
    memory.fill(0,ptr,ptr+length);
    let live=true;
    return {ptr,dispose() {
      if (!live) throw Error('duplicate reservation release');
      live=false;
      release(ptr,length);
    }};
  }
  // Suspended-guest diagnostics only. Exclude free ranges, alignment
  // padding, handles and the separate graphics reservations.
  function visitAllocations(visit) {
    for (const heap of heaps.values())
      for (const [address,block] of heap) visit(address,block.size);
  }
  return { call,reserve,visitAllocations,words:name=>signatures.get(name),stats:()=>({used,peak,heaps:heaps.size,freeRuns:free.length}) };
}
