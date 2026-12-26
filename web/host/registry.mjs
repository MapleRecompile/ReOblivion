import {GAME_DIR} from './process.mjs';

// The virtual installation has one application key. Unknown paths stop
// for review. Never proxy a request to a system registry.
const path='software\\bethesda softworks\\oblivion';
const signatures=new Map([['RegOpenKeyExA',5],['RegQueryValueExA',6],['RegCloseKey',1]]);
export function registry(guest) {
  const mem=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const keys=new Set(),queries=new Set();
  const installed=new TextEncoder().encode(GAME_DIR+'\\\0');
  let next=0x61000000;
  function string(p) {
    if (p<65536 || p>=guest.length) throw RangeError('invalid registry string');
    const bytes=guest.subarray(p,p+512), end=bytes.indexOf(0);
    if (end<0 || bytes.subarray(0,end).some(b=>b>127)) throw RangeError('invalid registry string');
    return String.fromCharCode(...bytes.subarray(0,end)).toLowerCase();
  }
  function call(name,[h,p,reserved,type,out,size],thread,frame) {
    const outputs=[];
    function check(ptr,n) {
      if (ptr<65536 || ptr+n>guest.length || (frame && ptr<frame.end && frame.start<ptr+n) ||
          outputs.some(([lo,hi])=>ptr<hi && ptr+n>lo)) throw RangeError('invalid registry output');
      outputs.push([ptr,ptr+n]);
    }
    if (name==='RegOpenKeyExA') {
      if (h!==0x80000002 || string(p)!==path || type!==0xf003f)
        return {pending:'unverified registry key or access'};
      if (reserved) return {eax:87};
      check(out,4);
      if (next>=0x62000000) return {eax:8};
      keys.add(next);
      mem.setUint32(out,next,true);
      next+=4;
      return {eax:0};
    }
    if (!keys.has(h)) return {eax:6};
    if (name==='RegCloseKey') {
      keys.delete(h);
      return {eax:0};
    }
    if (reserved || (out && !size)) return {eax:87};
    const key=p?string(p):'';
    queries.add(key);
    if (key!=='installed path') return {eax:2};
    if (type) check(type,4);
    if (size) check(size,4);
    const enough=!out || mem.getUint32(size,true)>=installed.length;
    if (out && enough) check(out,installed.length);
    if (type) mem.setUint32(type,1,true);
    if (size) mem.setUint32(size,installed.length,true);
    if (!enough) return {eax:234};
    if (out) guest.set(installed,out);
    return {eax:0};
  }
  return {dll:'advapi32.dll',call,words:name=>signatures.get(name),
    stats:()=>({handles:keys.size,queries:[...queries]})};
}
