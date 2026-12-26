// Scheduling and QPC use one monotonic timeline. Calendar time is independent.
const contracts=new Map([['GetSystemTimeAsFileTime',1],['GetTickCount',0],
  ['QueryPerformanceCounter',1],['QueryPerformanceFrequency',1]]);
const epoch=116444736000000000n;
export function processClock(guest,{now=()=>performance.now(),utc=Date.now}={}) {
  const mem=new DataView(guest.buffer,guest.byteOffset,guest.length);
  let last=0;
  function microseconds() {
    const ticks=Math.floor(now()*1000);
    if (!Number.isSafeInteger(ticks) || ticks<0) throw RangeError('invalid monotonic clock');
    last=Math.max(last,ticks);
    return last;
  }
  function call(name,[p],thread,frame) {
    if (name==='GetTickCount') return {eax:Math.floor(microseconds()/1000)>>>0};
    if (!(p>=65536 && p+8<=guest.length) || (frame && p<frame.end && p+8>frame.start))
      throw RangeError('invalid clock output');
    let n;
    switch (name) {
      case 'GetSystemTimeAsFileTime': {
        const ms=utc();
        if (!Number.isSafeInteger(ms)) throw RangeError('invalid UTC');
        n=BigInt(ms)*10000n+epoch;
        if (n<0n || n>0xffffffffffffffffn) throw RangeError('invalid FILETIME');
        break;
      }
      case 'QueryPerformanceCounter': n=BigInt(microseconds()); break;
      case 'QueryPerformanceFrequency': n=1000000n; break;
      default: throw Error('unexpected clock service');
    }
    mem.setBigUint64(p,n,true);
    return {eax:name==='GetSystemTimeAsFileTime'?0:1};
  }
  return {call,words:name=>contracts.get(name),microseconds};
}
