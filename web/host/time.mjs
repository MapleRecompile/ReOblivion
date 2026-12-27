// Scheduling and QPC use one monotonic timeline. Calendar time is independent.
const contracts=new Map([['GetLocalTime',1],['GetSystemTime',1],['GetSystemTimeAsFileTime',1],['GetTickCount',0],
  ['GetTimeZoneInformation',1],['CompareFileTime',2],['FileTimeToLocalFileTime',2],['FileTimeToSystemTime',2],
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
  function writeCalendar(at,ms) {
    const t=new Date(ms);
    const values=[t.getUTCFullYear(),t.getUTCMonth()+1,t.getUTCDay(),t.getUTCDate(),
      t.getUTCHours(),t.getUTCMinutes(),t.getUTCSeconds(),t.getUTCMilliseconds()];
    values.forEach((v,i)=>mem.setUint16(at+2*i,v,true));
  }
  function call(name,[p,q],thread,frame) {
    if (name==='GetTickCount') return {eax:Math.floor(microseconds()/1000)>>>0};
    if (!(p>=65536 && p+8<=guest.length) || (frame && p<frame.end && p+8>frame.start))
      throw RangeError('invalid clock output');
    if (name==='CompareFileTime') {
      if (!(q>=65536 && q+8<=guest.length) || (frame && q<frame.end && q+8>frame.start))
        throw RangeError('invalid FILETIME input');
      const a=mem.getBigUint64(p,true),b=mem.getBigUint64(q,true);
      return {eax:a<b?0xffffffff:a>b?1:0};
    }
    if (name==='GetTimeZoneInformation') {
      if (p+172>guest.length || (frame && p<frame.end && p+172>frame.start))
        throw RangeError('invalid time zone output');
      guest.fill(0,p,p+172);
      for (const offset of [4,88]) for (let i=0;i<3;i++)
        mem.setUint16(p+offset+i*2,'UTC'.charCodeAt(i),true);
      return {eax:0}; // TIME_ZONE_ID_UNKNOWN, no standard/daylight transitions.
    }
    // UTC is also the local time zone of this XP fixture. Preserve fractional
    // ticks for FILETIME copies and truncate only at the SYSTEMTIME boundary.
    if (name==='FileTimeToLocalFileTime' || name==='FileTimeToSystemTime') {
      const size=name==='FileTimeToSystemTime'?16:8;
      if (!(q>=65536 && q+size<=guest.length) || (frame && q<frame.end && q+size>frame.start))
        throw RangeError('invalid calendar output');
      const ticks=mem.getBigUint64(p,true);
      if (ticks>=0x8000000000000000n) return {eax:0,error:87};
      if (size===8) mem.setBigUint64(q,ticks,true);
      else {
        writeCalendar(q,Number(ticks/10000n-epoch/10000n));
      }
      return {eax:1};
    }
    let n;
    switch (name) {
      case 'GetLocalTime': // The emulated XP time zone is UTC.
      case 'GetSystemTime':
      case 'GetSystemTimeAsFileTime': {
        const ms=utc();
        if (!Number.isSafeInteger(ms)) throw RangeError('invalid UTC');
        n=BigInt(ms)*10000n+epoch;
        if (n<0n || n>0xffffffffffffffffn) throw RangeError('invalid FILETIME');
        if (name!=='GetSystemTimeAsFileTime') {
          if (p+16>guest.length || (frame && p<frame.end && p+16>frame.start) || n>=0x8000000000000000n)
            throw RangeError('invalid SYSTEMTIME output');
          writeCalendar(p,ms);
          return {eax:0};
        }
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
