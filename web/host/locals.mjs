// Dynamic TLS indices are process-wide. Values and last error live in the
// selected thread's TEB. The loader's static TLS vector at FS:[2C] is separate.
const contracts = new Map(Object.entries({
  TlsAlloc:0,TlsFree:1,TlsGetValue:1,TlsSetValue:2,GetLastError:0,SetLastError:1,
  DuplicateHandle:7,GetCurrentThreadId:0,GetCurrentThread:0,GetCurrentProcessId:0,GetCurrentProcess:0,
  InterlockedIncrement:1,InterlockedDecrement:1,InterlockedExchange:2
}));
export function threadLocals(guest, layout, { processId=1 }={}) {
  const view=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
  const base=Number(layout.regions.tebTls.startVA);
  const end=Number(layout.regions.tebTls.endVA);
  const {threadSlots,tebTlsStride:stride}=layout;
  if (![base,end,threadSlots,stride].every(Number.isSafeInteger) || base<65536 ||
      threadSlots<1 || stride<0x8000 || base+threadSlots*stride>end || end>guest.length)
    throw RangeError('invalid TEB layout');
  const threads=new Map(), used=new Uint8Array(1088);
  const put=(a,v)=>view.setUint32(a,v,true), get=a=>view.getUint32(a,true);
  function teb(thread) {
    if (!threads.has(thread)) throw Error('unknown guest thread');
    return threads.get(thread);
  }
  function attach(thread,slot) {
    if (!Number.isInteger(slot) || slot<0 || slot>=threadSlots || thread!==(thread>>>0) ||
        !thread || threads.has(thread)) throw Error('invalid guest thread');
    const p=base+stride*slot;
    if (get(p+0x18)!==p || [...threads.values()].includes(p)) throw Error('uninitialized or occupied TEB');
    threads.set(thread,p);
    put(p+0x20,processId);
    put(p+0x24,thread);
    put(p+0x34,0);
    put(p+0xf94,p+0x4000);
    guest.fill(0,p+0xe10,p+0xf10);
    guest.fill(0,p+0x4000,p+0x5000);
  }
  const addr=(p,i)=>i<64 ? p+0xe10+4*i : p+0x4000+4*(i-64);
  function setError(thread,error) { put(teb(thread)+0x34,error); }
  function call(name,[a,b],thread) {
    const p=teb(thread);
    switch(name) {
      case 'DuplicateHandle':
        // NULL is not a current-process pseudo-handle. Never synthesize a
        // thread handle or overwrite the destination for this failed call.
        if (a===0) return {eax:0,error:6};
        return {pending:'unclassified handle duplication'};
      case 'GetCurrentThreadId': return {eax:thread};
      case 'GetCurrentProcessId': return {eax:processId};
      case 'GetCurrentThread': return {eax:0xfffffffe};
      case 'GetCurrentProcess': return {eax:0xffffffff};
      case 'SetLastError': setError(thread,a); return {eax:0};
      case 'GetLastError': return {eax:get(p+0x34)};
      case 'TlsAlloc': {
        const i=used.indexOf(0);
        if (i<0) return {eax:0xffffffff,error:8};
        used[i]=1;
        for (const t of threads.values()) put(addr(t,i),0);
        return {eax:i};
      }
      case 'TlsFree': case 'TlsGetValue': case 'TlsSetValue':
        if (!used[a]) return {eax:0,error:87};
        if (name==='TlsGetValue') return {eax:get(addr(p,a)),error:0};
        if (name==='TlsFree') used[a]=0;
        else put(addr(p,a),b);
        return {eax:1};
      case 'InterlockedIncrement': case 'InterlockedDecrement': case 'InterlockedExchange': {
        if (a<65536 || a+4>guest.length || a%4) throw RangeError('unaligned or invalid interlocked address');
        const old=get(a), exchange=name==='InterlockedExchange';
        const result=exchange ? b : (old+(name==='InterlockedIncrement'?1:-1))>>>0;
        put(a,result);
        return {eax:exchange ? old : result};
      }
      default: throw Error('unexpected thread service');
    }
  }
  return {attach,teb,setError,call,words:name=>contracts.get(name),
          detach(thread) { teb(thread); threads.delete(thread); }};
}
