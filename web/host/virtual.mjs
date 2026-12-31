// Guest addresses only. No native mappings or code execution.
const PAGE = 4096, GRANULARITY = 65536;
const COMMIT = 0x1000, RESERVE = 0x2000, DECOMMIT = 0x4000, RELEASE = 0x8000;
const FREE = 0x10000, PRIVATE = 0x20000, READWRITE = 4;
const INVALID_PARAMETER = 87, INVALID_ADDRESS = 487, NO_ACCESS = 998, NO_MEMORY = 8;
const signatures = new Map([
  ['VirtualAlloc', 4], ['VirtualFree', 3], ['VirtualQuery', 3], ['VirtualProtect', 4]
]);
const down = (n, unit) => Math.floor(n / unit) * unit;
const up = n => Math.ceil(n / PAGE) * PAGE;
const fail = error => ({ eax: 0, error });
const supported = protection => [1, 2, READWRITE].includes(protection);

// The C++ initializer requests a contiguous 256 MiB. Subdivide the host-owned
// heap span before either allocator exists. No guest constants or stack slots move.
export function allocatorLayout(layout, poolBytes=256*1024*1024) {
  const {regions}=layout;
  const heap=regions.heap;
  const split=Number(heap.endVA)-poolBytes;
  if (regions.largeVirtual || !Number.isSafeInteger(split) || split%GRANULARITY ||
      poolBytes<=0 || split<=Number(heap.startVA)) throw RangeError('invalid heap split');
  return {...layout,regions:{...regions,heap:{...heap,endVA:split},
    largeVirtual:{startVA:split,endVA:heap.endVA}}};
}

// Graphics and sound locks need guest pointers. Prefer the 16-byte heap
// for small reservations, but allow either arena to handle fragmentation.
// The water FFT needs a contiguous 32 KiB even late in a cell transition.
export function mediaAllocator(layout,heaps,virtual) {
  if (layout.guestBytes<0x40000000) return heaps.reserve;
  return bytes=>bytes>=GRANULARITY ? virtual.reserveBacking(bytes) ?? heaps.reserve(bytes)
    : heaps.reserve(bytes) ?? virtual.reserveBacking(bytes);
}

export function virtualMemory(guest, layout) {
  const regions = layout.regions;
  const names = regions.largeVirtual ? ['virtualAlloc','largeVirtual'] : ['virtualAlloc'];
  const ranges = names.map(name => {
    const start=Number(regions[name].startVA), end=Number(regions[name].endVA);
    if (!(guest instanceof Uint8Array) || ![start,end].every(x =>
        Number.isSafeInteger(x) && x % GRANULARITY===0) ||
        start<GRANULARITY || start>=end || end>guest.length || end>2**32)
      throw RangeError('virtual allocation bounds');
    for (const [id, region] of Object.entries(regions)) {
      if (id!==name && Number(region.startVA)<end && Number(region.endVA)>start)
        throw RangeError('overlapping virtual allocation region');
    }
    return {start,end};
  });
  const start=Math.min(...ranges.map(r=>r.start)), end=Math.max(...ranges.map(r=>r.end));
  const containing=(p,limit)=>ranges.find(r=>p>=r.start && limit<=r.end);
  const view = new DataView(guest.buffer, guest.byteOffset, guest.byteLength);
  const capacity = ranges.reduce((sum,r)=>sum+r.end-r.start,0);
  const pages = (end-start) / PAGE;
  // Holes have no owner and are excluded from searches, queries and explicit commits.
  const owners = Array(pages).fill(null);
  const access = new Uint8Array(pages);
  let allocations = 0, reserved = 0, committed = 0, peakReserved = 0, peakCommitted = 0;
  const index = p => Math.floor((p - start) / PAGE);
  const va = i => start + i * PAGE;
  const owner = p => owners[index(p)];

  function writable(p, length) {
    const limit = p + length;
    if (p < GRANULARITY || limit > guest.length) return false;
    if (containing(p,limit)) {
      for (let i = index(p); i <= index(limit - 1); ++i)
        if (access[i] !== READWRITE) return false;
      return true;
    }
    const inside = region => region && p >= Number(region.startVA) && limit <= Number(region.endVA);
    if (inside(regions.heap) || inside(regions.tebTls)) return true;
    if (!inside(regions.stacks)) return false;
    const slot = down(p - Number(regions.stacks.startVA), layout.stackStride);
    const top = Number(regions.stacks.startVA) + slot + layout.stackStride;
    return p >= top - layout.stackReserve && limit <= top;
  }

  function find(size, {start,end}) {
    let base = start;
    while (base + size <= end) {
      let i = index(base);
      const limit = index(base + size);
      while (i < limit && !owners[i]) ++i;
      if (i === limit) return base;
      base = Math.ceil(owners[i].end / GRANULARITY) * GRANULARITY;
    }
    return 0;
  }

  function allocate([address, size, type, protection]) {
    if (![COMMIT, RESERVE, COMMIT | RESERVE].includes(type))
      return { pending: 'unsupported allocation flags' };
    if (!supported(protection)) return { pending: 'unsupported page protection' };
    if (!size) return fail(INVALID_PARAMETER);
    const reserve = !address || (type & RESERVE);
    const base = address ? down(address, reserve ? GRANULARITY : PAGE) :
      (find(up(size),ranges[0]) || (ranges.length>1 && find(up(size),ranges[1])));
    if (!base && !address) return fail(NO_MEMORY);
    const limit = up((address || base) + size);
    if (!containing(base,limit)) return fail(INVALID_ADDRESS);
    const first = index(base), last = index(limit);
    if (reserve) {
      for (let i = first; i < last; ++i) if (owners[i]) return fail(INVALID_ADDRESS);
      owners.fill({ base, end: limit, protection }, first, last);
      allocations++;
      reserved += limit - base;
      peakReserved = Math.max(peakReserved, reserved);
    } else if (!owners[first] || owners[first].backing || limit > owners[first].end) return fail(INVALID_ADDRESS);
    if (type & COMMIT) {
      for (let i = first; i < last; ++i) {
        if (!access[i]) {
          guest.fill(0, va(i), va(i + 1));
          committed += PAGE;
        }
        access[i] = protection;
      }
      peakCommitted = Math.max(peakCommitted, committed);
    }
    return { eax: base };
  }

  function free([address, size, type], backing) {
    if (type !== DECOMMIT && type !== RELEASE) return { pending: 'unsupported free flags' };
    const region = owner(address);
    if (!region || region.backing!==backing) return fail(INVALID_ADDRESS);
    if (type === RELEASE && size) return fail(INVALID_PARAMETER);
    if (!size && address !== region.base) return fail(INVALID_ADDRESS);
    const limit = size ? up(address + size) : region.end;
    if (limit > region.end) return fail(INVALID_ADDRESS);
    const first = index(address), last = index(limit);
    for (let i = first; i < last; ++i) {
      if (access[i]) committed -= PAGE;
      access[i] = 0;
    }
    if (type === RELEASE) {
      owners.fill(null, first, last);
      reserved -= region.end - region.base;
      allocations--;
    }
    return { eax: 1 };
  }

  function protect([address, size, protection, out]) {
    if (!supported(protection)) return { pending: 'unsupported page protection' };
    if (!size) return fail(INVALID_PARAMETER);
    const region = owner(address), limit = up(address + size);
    if (!region || region.backing || limit > region.end) return fail(INVALID_ADDRESS);
    const first = index(address), last = index(limit);
    for (let i = first; i < last; ++i) if (!access[i]) return fail(INVALID_ADDRESS);
    if (!writable(out, 4)) return fail(NO_ACCESS);
    if (out < limit && out + 4 > va(first) && protection !== READWRITE)
      return { pending: 'output loses write access' };
    view.setUint32(out, access[first], true);
    access.fill(protection, first, last);
    return { eax: 1 };
  }

  function query([address, out, length]) {
    if (length < 28 || address >= guest.length) return fail(INVALID_PARAMETER);
    const span=containing(address,address+1);
    if (!span) return { pending: 'query outside virtual arena' };
    if (!writable(out, 28)) return fail(NO_ACCESS);
    const first = index(address), region = owners[first], protection = access[first];
    let last = first + 1;
    while (last < index(span.end) && owners[last] === region && access[last] === protection) ++last;
    const fields = [va(first), region?.base ?? 0, region?.protection ?? 0, (last-first)*PAGE,
      protection ? COMMIT : region ? RESERVE : FREE, protection, region ? PRIVATE : 0];
    fields.forEach((n, i) => view.setUint32(out + 4*i, n, true));
    return { eax: 28 };
  }

  // Borrow unused space at the high end of the large arena for D3D lock
  // buffers. The normal VirtualAlloc search grows from the other end.
  // Reserve and commit through the same ownership map. Guest calls can
  // query the mapping, but cannot free or change the host's reservation.
  function reserveBacking(bytes) {
    if (ranges.length<2 || !Number.isSafeInteger(bytes) || bytes<=0) return;
    const {start:low,end:high}=ranges[1];
    const size=up(bytes);
    let ptr=down(high-size,GRANULARITY);
    while (ptr>=low) {
      let i=index(ptr+size)-1;
      const first=index(ptr);
      while (i>=first && !owners[i]) i--;
      if (i>=first) {
        ptr=down(owners[i].base-size,GRANULARITY);
        continue;
      }
      const result=allocate([ptr,bytes,COMMIT|RESERVE,READWRITE]);
      if (result.eax!==ptr) return;
      const token={};
      owners[first].backing=token;
      return {ptr,dispose(){
        if (free([ptr,0,RELEASE],token).eax!==1) throw Error('stale graphics reservation');
      }};
    }
  }

  // Inspect only readable, committed guest spans. Preserve reservation
  // boundaries and distinguish an interior span after a hole.
  function visitCommitted(visit) {
    for (let i=0;i<pages;) {
      const entry=owners[i];
      if (access[i]<2 || !entry || entry.backing) {i++;continue;}
      const first=i++;
      while (owners[i]===entry && access[i]>=2) i++;
      visit(va(first),(i-first)*PAGE,va(first)===entry.base);
    }
  }
  const handlers = { VirtualAlloc: allocate, VirtualFree: free, VirtualProtect: protect, VirtualQuery: query };
  function call(name, args) {
    if (!signatures.has(name)) return { pending: 'unsupported virtual memory call' };
    if (args.length !== signatures.get(name) || args.some(n => n !== (n >>> 0)))
      throw TypeError('virtual memory arguments must be DWORDs');
    return handlers[name](args);
  }
  return {
    words: name => signatures.get(name), call, writable, reserveBacking, visitCommitted,
    stats: () => ({ capacity, reserved, committed, free: capacity - reserved,
      peakReserved, peakCommitted, allocations })
  };
}
