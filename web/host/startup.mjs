// First process-start contracts. Use the pinned 32-bit X86 context layout.
// Unsupported variants leave the pending call and every guest byte untouched.
export const XP_FIXTURE = Object.freeze({ major: 5, minor: 1, build: 2600, platform: 2,
                                         servicePack: 'Service Pack 3' });

export function startupHost(w, imports, { version, heaps, modules, critical, thread:defaultThread=1, scheduling, locals, services=[] } = {}) {
  const stubs = new Map();
  // Bind the counter once per symbol, even when multiple stubs alias it.
  // Only committed synchronous calls count here. Callback sequences finish
  // in the runtime, and blocked calls will retry the original frame.
  const counters=new Map();
  function completed() {
    const result=new Map();
    for (const [name,counter] of counters) if (counter.count) result.set(name,counter.count);
    return result;
  }
  const providers = [heaps,critical,locals,...services].filter(Boolean);
  const absentXP = new Set(['FlsAlloc','FlsGetValue','FlsSetValue','FlsFree']);
  // The provider set is normally fixed for the lifetime of one guest. A
  // debugger with moving interception points can opt out of prebinding.
  const fixed=!providers.some(p=>p.mutableBindings);
  function bind(slot) {
    const selector=slot.name??'#'+slot.ordinal;
    const symbol=slot.dll+'!'+selector;
    const service=providers.find(p=>slot.dll===(p.dll??'kernel32.dll') && p.words(selector)!==undefined);
    const contract=service?.words(selector);
    const resolve=modules && symbol==='kernel32.dll!GetProcAddress';
    const words=contract??(resolve?2:1);
    const scalar=fixed && (service===locals || service===critical) && service?.scalar?.(selector);
    const invokeFrame=fixed && service?.dll==='@com' && service.bindFrame?.(selector);
    let counter=counters.get(symbol);
    if (!counter) counters.set(symbol,counter={count:0});
    const valid=(slot.callingConvention ?? (service && 'stdcall'))==='stdcall' &&
      (slot.stackWords ?? contract)===words;
    return {symbol,selector,service,resolve,words,scalar,counter,valid,invokeFrame,yielding:scheduling?.yields(symbol)};
  }
  for (const item of imports) {
    const id = Number(item.stubVA);
    if (!Number.isSafeInteger(id) || id < 65536 || id % 16 || stubs.has(id))
      throw Error('invalid stub address');
    // PE imports and late-bound COM entries carry different metadata.
    // Keep one shape at the lookup site, even after both have executed.
    const slot=Object.freeze({...item});
    stubs.set(id,{slot,binding:fixed?bind(slot):null});
  }
  // PE and dynamic imports each use contiguous 16-byte stubs. Stop at
  // the first hole in each range, retaining the map for sparse lookups.
  function dense(start) {
    const slots=[];
    for (let p=start;p<=0xffffffff && stubs.has(p);p+=16) slots.push(stubs.get(p));
    return slots;
  }
  const first=stubs.keys().next().value, direct=dense(first);
  // Only fixed scalar contracts with an already checked signature can
  // take the short path. Keep special reference bindings on their handler.
  const immediate=direct.map(({binding:b})=>b?.valid && b.scalar && !b.reference?b:null);
  const dynamic=w.dynamic_base?.(), late=dynamic===first?[]:dense(dynamic);
  function lookupLate(pc) {
    const offset=(pc-dynamic)>>>4;
    return offset<late.length?late[offset]:stubs.get(pc);
  }
  const origin = w.guest() >>> 0;
  const bytes = w.capacity() >>> 0;
  const memory = new DataView(w.memory.buffer, origin, bytes);
  if (w.cpu_bytes() < 36 || w.module_count() !== 1) throw Error('unexpected guest ABI');
  const cpu = new DataView(w.memory.buffer, w.regs() >>> 0, 36);
  // Read the live stop reason directly, including for pending retries.
  // Standalone callers still need a checked stop even without runtime.step.
  const stop=w.stop_address?new Uint32Array(w.memory.buffer,w.stop_address(),1):null;
  const module = new DataView(w.memory.buffer, w.module_table() >>> 0, 12);
  const base = module.getUint32(0, true), imageEnd = base + module.getUint32(4, true);
  const fits = (p, n) => Number.isSafeInteger(p) && p >= 65536 && p <= bytes - n;
  const read = p => memory.getUint32(p, true);
  if (version && (!['major', 'minor', 'build', 'platform'].every(k =>
      Number.isInteger(version[k]) && version[k] >= 0 && version[k] <= 0xffffffff) ||
      typeof version.servicePack !== 'string' || !/^[ -~]{0,127}$/.test(version.servicePack)))
    throw Error('invalid guest version fixture');
  const info = version && Object.freeze({ ...version });

  function unbound({service,resolve,symbol}) {
    return !service && !resolve && !['kernel32.dll!GetVersionExA','kernel32.dll!GetModuleHandleA'].includes(symbol);
  }
  // A binding is only a provider contract. Argument-specific fallback paths
  // and dynamically created COM slots can still stop inside the provider.
  function importGaps() {
    const missing=[];
    for (const {slot,binding:cached} of stubs.values()) {
      if (slot.iatRva===undefined) continue;
      const binding=cached??bind(slot);
      if (unbound(binding)) missing.push({symbol:binding.symbol,iatRva:slot.iatRva});
    }
    return missing;
  }
  // Only known scalar providers can complete without invoking guest code
  // or changing scheduling state. Never skip a required explicit yield.
  function immediateAt(pc) {
    const index=(pc-first)>>>4;
    if (stop && !(pc&15) && index<immediate.length) return immediate[index];
  }
  function scalarFrame(bound,thread,pc,site,brief,defer) {
    const esp=cpu.getUint32(16,true),cleanup=4*(bound.words+1);
    if (!fits(esp,cleanup)) throw RangeError('guest stack');
    const next=read(esp),arg=bound.words?read(esp+4):undefined;
    if (next<base || next>=imageEnd) throw RangeError('return PC');
    const op=bound.scalar,eax=op(thread,arg);
    if (eax?.waitFor) return {handled:false,pc,symbol:bound.symbol,reason:'wait',owner:eax.waitFor,address:arg};
    writeResult(bound,esp,next,cleanup,eax);
    return defer || publish(bound,pc,esp,next,eax,site,thread,brief);
  }
  // Runtime supplies the live PC before any callbacks. A miss returns
  // undefined without consuming the import. A wait must not be retried here.
  const batchable=immediate.map(b=>b?.yielding?null:b);
  function advance(thread,pc) {
    if (!stop || stop[0]!==2 || pc&15) return;
    const index=(pc-first)>>>4;
    if (index>=batchable.length) return;
    const bound=batchable[index];
    if (bound) return scalarFrame(bound,thread,pc,undefined,undefined,true);
  }
  function handle(thread=defaultThread,site,brief) {
    if ((stop?stop[0]:w.stop_reason()) !== 2) throw Error('no pending host call');
    const pc=cpu.getUint32(32,true);
    const bound=immediateAt(pc);
    if (bound) return scalarFrame(bound,thread,pc,site,brief,false);
    const index=(pc-first)>>>4;
    const stub=pc&15?undefined:index<direct.length?direct[index]:lookupLate(pc);
    if (!stub || (!stop && (w.pc()>>>0)!==pc)) throw Error('unexpected import or EIP');
    const binding=stub.binding??bind(stub.slot);
    const {symbol,words,scalar}=binding;
    if (!scalar && unbound(binding)) return {handled:false,pc,symbol,reason:'unimplemented'};
    if (!binding.valid)
      throw Error('unexpected startup signature');
    const esp = cpu.getUint32(16, true);
    const cleanup = 4 * (words+1);
    if (!fits(esp, cleanup)) throw RangeError('guest stack');
    const next = read(esp), arg = words ? read(esp + 4) : undefined;
    if (next < base || next >= imageEnd) throw RangeError('return PC');
    // Keep argument arrays, provider callbacks and pending events off the
    // frequent TLS / critical-section path. Both paths commit identically.
    if (!scalar) return invoke(stub.slot,binding,thread,pc,esp,next,cleanup,arg,site,brief);
    const eax=scalar(thread,arg);
    if (eax?.waitFor)
      return {handled:false,pc,symbol,reason:'wait',owner:eax.waitFor,address:arg};
    return commit(binding,pc,esp,next,cleanup,eax,site,thread,brief);
  }
  function writeResult(binding,esp,next,cleanup,eax) {
    if (!Number.isInteger(eax)) throw Error('missing return value for '+binding.symbol);
    cpu.setUint32(0, eax, true);
    cpu.setUint32(16, esp + cleanup, true);
    cpu.setUint32(32, next, true);
    binding.counter.count++;
  }
  function commit(binding,pc,esp,next,cleanup,eax,site,thread,brief) {
    writeResult(binding,esp,next,cleanup,eax);
    return publish(binding,pc,esp,next,eax,site,thread,brief);
  }
  function publish(binding,pc,esp,next,eax,site,thread,brief) {
    const {symbol}=binding;
    // Only successful scheduled calls may share a marker. A debugger or
    // observer receives a fresh event that it can retain across turns.
    if (site!==undefined) {
      const event=brief??{handled:true,pc,symbol,esp,next,eax,site,thread};
      return scheduling?scheduling.completed(event,binding.yielding,site):event;
    }
    return {handled:true,pc,symbol,esp,next,eax};
  }
  function invoke(slot,binding,thread,pc,esp,next,cleanup,arg,site,brief) {
    const {symbol,selector,service,resolve,words}=binding;
    const pending=reason=>({handled:false,pc,symbol,reason});
    let eax;
    if (service) {
      const frame={start:esp,end:esp+cleanup};
      let result;
      if (binding.invokeFrame) result=binding.invokeFrame(arg,thread,frame,read);
      else {
        // Providers may keep their argument arrays across waits.
        let args;
        switch (words) {
          case 0: args=[]; break;
          case 1: args=[arg]; break;
          case 2: args=[arg,read(esp+8)]; break;
          case 3: args=[arg,read(esp+8),read(esp+12)]; break;
          default:
            args=words ? [arg] : [];
            for (let i=1;i<words;i++) args.push(read(esp+4+4*i));
        }
        result=service.call(selector,args,thread,frame);
      }
      if (typeof result === 'number') eax=result;
      else {
        if (result.sequence) return {sequence:result.sequence,pc,esp,thread,next,cleanup,symbol};
        if (result.pending==='io') return {...pending('io'),ready:result.ready};
        if (result.pending==='wait') return {...pending('wait'),handle:result.handle,deadline:result.deadline};
        if (result.pending) return pending(result.pending);
        if (result.waitFor) return { ...pending('wait'), owner:result.waitFor,address:arg };
        if (result.error !== undefined) {
          if (!locals) throw Error('missing thread error state');
          locals.setError(thread,result.error);
        }
        eax=result.eax;
      }
    } else if (resolve) {
      const query=modules.query(arg,read(esp+8));
      eax=query.address;
      if (eax===undefined) {
        if (!locals || info?.major!==5 || info.minor!==1 || query.dll!=='kernel32.dll' ||
            !absentXP.has(query.name)) return {...pending('unbound-export'),exportName:query.name};
        locals.setError(thread,127); // ERROR_PROC_NOT_FOUND
        eax=0;
      }
    } else if (slot.name === 'GetVersionExA') {
      if (!info) return pending('missing-version-fixture');
      if (!fits(arg, 148)) throw RangeError('OSVERSIONINFOA');
      if (read(arg) !== 148) return pending('unsupported-version-structure');
      if (arg < esp + 8 && esp < arg + 148) throw RangeError('overlapping call frame');
      const record = new Uint8Array(148);
      const data = new DataView(record.buffer);
      [148,info.major,info.minor,info.build,info.platform].forEach((v,i) => data.setUint32(4*i,v,true));
      record.set(new TextEncoder().encode(info.servicePack), 20);
      new Uint8Array(w.memory.buffer, origin + arg, 148).set(record);
      eax = 1;
    } else {
      eax = arg === 0 ? base : modules?.handle(arg);
      if (eax === undefined) return pending('named-module');
    }
    return commit(binding,pc,esp,next,cleanup,eax,site,thread,brief);
  }
  return { handle, advance, importGaps, completed };
}
