import {GAME_DIR} from '../host/process.mjs';
import {saveDir} from './profile.mjs';
import {relative} from './readonly.mjs';

const words=new Map([['FindFirstFileA',2],['FindNextFileA',2],['FindClose',1]]);
const base=GAME_DIR.replaceAll('\\','/').toLowerCase()+'/';
const saveSearch=saveDir.replaceAll('\\','/').toLowerCase()+'/*.ess';
const invalid=0xffffffff;
const recordBytes=320;

// The diagnostic XP profile uses UTC. FAT stores local wall time in 2 s units.
export function fatMillis(stamp) {
  if (!Number.isInteger(stamp) || stamp<0 || stamp>invalid) throw RangeError('invalid FAT timestamp');
  const year=1980+(stamp>>>25), month=(stamp>>>21)&15, day=(stamp>>>16)&31;
  const hour=(stamp>>>11)&31, minute=(stamp>>>5)&63, second=2*(stamp&31);
  const ms=Date.UTC(year,month-1,day,hour,minute,second);
  const t=new Date(ms);
  if (month<1 || month>12 || !day || day!==t.getUTCDate() ||
      hour>23 || minute>59 || second>59) throw RangeError('invalid FAT calendar');
  return ms;
}

export function fileSearch(guest,{mount,pluginPlan}={}) {
  const handles=new Map(), modified=new Map();
  let next=0x63000000;
  for (const row of pluginPlan?.ordered??[]) modified.set('data/'+row.key,row.modifiedMs);
  function call(name,[arg,dest],thread,frame) {
    function check(p,n) {
      if (p<65536 || p+n>guest.length || (frame && p<frame.end && p+n>frame.start))
        throw RangeError('invalid search buffer');
    }
    function emit(row) {
      check(dest,recordBytes);
      const leaf=row.path.split('/').at(-1);
      if (!/^[ -~]{1,255}$/.test(leaf)) return false;
      const output=new Uint8Array(recordBytes), v=new DataView(output.buffer);
      v.setUint32(0,row.directory?16:32,true);
      const ms=modified.get(row.path.toLowerCase()) ??
        (row.fatTime!=null?fatMillis(row.fatTime):undefined);
      if (ms!==undefined) v.setBigUint64(20,BigInt(ms)*10000n+116444736000000000n,true);
      if (!row.directory) {
        v.setUint32(28,Math.floor(row.bytes/4294967296),true);
        v.setUint32(32,row.bytes%4294967296,true);
      }
      output.set(new TextEncoder().encode(leaf),44);
      guest.set(output,dest);
      return true;
    }
    if (name==='FindFirstFileA') {
      if (!mount) return {pending:'missing search mount'};
      check(arg,1);
      const bytes=guest.subarray(arg,arg+260), n=bytes.indexOf(0);
      if (n<0) return {eax:invalid,error:206};
      check(arg,n+1);
      let path=String.fromCharCode(...bytes.subarray(0,n)).replaceAll('\\','/').toLowerCase();
      // This isolated, read-only profile starts with an empty Saves directory.
      // Never enumerate the installation or a host directory for player saves.
      if (path===saveSearch) return {eax:invalid,error:2};
      if (path.startsWith(base)) path=path.slice(base.length);
      if (path.startsWith('./')) path=path.slice(2);
      const i=path.lastIndexOf('/'), dir=path.slice(0,Math.max(0,i)), mask=path.slice(i+1);
      // A bare dependency name probes the working directory first. Never
      // redirect it into Data or treat a drive-rooted path as a relative one.
      if (i!==-1 && dir!=='data' && !dir.startsWith('data/')) return {pending:'unmounted search path'};
      if (!mask || !/^[ -~]+$/.test(mask) || /[:<>|"\\]/.test(mask) || /[. ]$/.test(mask))
        return {eax:invalid,error:123};
      if (mask.length>255) return {eax:invalid,error:206};
      if (dir) {
        try { relative(dir); } catch { return {eax:invalid,error:123}; }
        if (!mount.has(dir) || !mount.stat(dir).directory) return {eax:invalid,error:3};
      }
      const rows=mount.list(dir,mask);
      if (!rows.length) return {eax:invalid,error:2};
      if (next>=0x64000000) return {eax:invalid,error:8};
      if (!emit(rows[0])) return {pending:'non-ASCII search result'};
      const h=next;
      next+=4;
      handles.set(h,{rows,i:1});
      return {eax:h};
    }
    const cursor=handles.get(arg);
    if (!cursor) return {eax:0,error:6};
    if (name==='FindClose') {
      handles.delete(arg);
      return {eax:1};
    }
    if (cursor.i===cursor.rows.length) return {eax:0,error:18};
    if (!emit(cursor.rows[cursor.i])) return {pending:'non-ASCII search result'};
    cursor.i++;
    return {eax:1};
  }
  return {call,words:n=>words.get(n),count:()=>handles.size};
}
