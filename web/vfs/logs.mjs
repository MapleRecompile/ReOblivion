import {relative} from './readonly.mjs';

// The game's startup diagnostics are per instance and have no access to
// asset providers, local files, persistent saves or another profile.
const allowed=new Set(['warnings.txt','programflow.txt','programmeroutput.txt']);
export function guestLogs(guest,initial=[]) {
  const files=new Map();
  for (const [name,bytes] of initial) {
    const key=relative(name).toLowerCase();
    if (!allowed.has(key) || files.has(key) || !(bytes instanceof Uint8Array))
      throw Error('invalid diagnostic log');
    files.set(key,bytes.slice());
  }
  function call(name,[p]) {
    if (name!=='DeleteFileA') throw Error('unexpected log service');
    if (p<65536 || p>=guest.length) return {eax:0,error:87};
    const data=guest.subarray(p,p+260);
    const end=data.indexOf(0);
    if (end<1) return {eax:0,error:123};
    if (data.subarray(0,end).some(c=>c>127)) return {pending:'unverified log encoding'};
    const key=String.fromCharCode(...data.subarray(0,end)).toLowerCase();
    if (!allowed.has(key)) return {pending:'outside diagnostic logs'};
    return files.delete(key)?{eax:1}:{eax:0,error:2};
  }
  return {call,words:name=>name==='DeleteFileA'?1:undefined};
}
