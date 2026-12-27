import {GAME_DIR} from '../host/process.mjs';
import {saveDir,saveLeaf} from './profile.mjs';
import {relative} from './readonly.mjs';

const words=new Map([['FindFirstFileA',2],['FindNextFileA',2],['FindClose',1],['GetFileAttributesExA',3]]);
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

export function fileSearch(guest,{mount,pluginPlan,saves}={}) {
  const handles=new Map(), modified=new Map();
  let next=0x63000000;
  for (const row of pluginPlan?.ordered??[]) modified.set('data/'+row.key,row.modifiedMs);
  function call(name,[arg,dest,out],thread,frame) {
    function check(p,n) {
      if (p<65536 || p+n>guest.length || (frame && p<frame.end && p+n>frame.start))
        throw RangeError('invalid search buffer');
    }
    // WIN32_FILE_ATTRIBUTE_DATA matches the first 36 bytes of WIN32_FIND_DATAA.
    function attributes(row,size) {
      const output=new Uint8Array(size), v=new DataView(output.buffer);
      v.setUint32(0,row.directory?16:32,true);
      const ms=row.modifiedMs??modified.get(row.path.toLowerCase()) ??
        (row.fatTime!=null?fatMillis(row.fatTime):undefined);
      if (ms!==undefined) v.setBigUint64(20,BigInt(ms)*10000n+116444736000000000n,true);
      if (!row.directory) {
        v.setUint32(28,Math.floor(row.bytes/4294967296),true);
        v.setUint32(32,row.bytes%4294967296,true);
      }
      return output;
    }
    function emit(row) {
      check(dest,recordBytes);
      const leaf=row.path.split('/').at(-1);
      if (!/^[ -~]{1,255}$/.test(leaf)) return false;
      const output=attributes(row,recordBytes);
      output.set(new TextEncoder().encode(leaf),44);
      guest.set(output,dest);
      return true;
    }
    function begin(rows) {
      if (!rows.length) return {eax:invalid,error:2};
      if (next>=0x64000000) return {eax:invalid,error:8};
      if (!emit(rows[0])) return {pending:'non-ASCII search result'};
      const h=next;
      next+=4;
      handles.set(h,{rows,i:1});
      return {eax:h};
    }
    const stat=name==='GetFileAttributesExA';
    if (stat || name==='FindFirstFileA') {
      const fail=error=>({eax:stat?0:invalid,error});
      if (stat && dest!==0) return fail(87);
      if (!mount) return {pending:'missing search mount'};
      check(arg,1);
      const bytes=guest.subarray(arg,arg+260), n=bytes.indexOf(0);
      if (n<0) return fail(206);
      check(arg,n+1);
      let path=String.fromCharCode(...bytes.subarray(0,n)).replaceAll('\\','/').toLowerCase();
      if (!stat && path===saveSearch) return begin(saves?.list()??[]);
      if (saveLeaf(path)) {
        const row=saves?.stat(path);
        if (!row) return fail(2);
        // The save comparator queries each exact path for its FILETIME.
        if (!stat) return begin([row]);
        check(out,36);
        guest.set(attributes(row,36),out);
        return {eax:1};
      }
      if (path.startsWith(base)) path=path.slice(base.length);
      if (path.startsWith('./')) path=path.slice(2);
      if (stat) {
        // Resolve exactly the guest path. A failed root lookup leaves
        // Data and archive fallback to the original resource manager.
        if (!path || /[*?]/.test(path)) return fail(123);
        if (!/^[ -~]+$/.test(path)) return {pending:'non-ASCII attribute path'};
        try { relative(path); } catch { return fail(123); }
        if (!mount.has(path)) {
          const parent=path.slice(0,Math.max(0,path.lastIndexOf('/')));
          return fail(parent && (!mount.has(parent) || !mount.stat(parent).directory)?3:2);
        }
        check(out,36);
        guest.set(attributes(mount.stat(path),36),out);
        return {eax:1};
      }
      const i=path.lastIndexOf('/'), dir=path.slice(0,Math.max(0,i)), mask=path.slice(i+1);
      // A bare dependency name probes the working directory first. Never
      // redirect it into Data or treat a drive-rooted path as a relative one.
      // The PC death menu probes XBoxSaves at 00456413. That directory
      // is absent from this mount and distinct from the player's ESS.
      if (path==='xboxsaves/*.*') return fail(3);
      if (i!==-1 && dir!=='data' && !dir.startsWith('data/')) return {pending:'unmounted search path'};
      if (!mask || !/^[ -~]+$/.test(mask) || /[:<>|"\\]/.test(mask) || /[. ]$/.test(mask))
        return {eax:invalid,error:123};
      if (mask.length>255) return {eax:invalid,error:206};
      if (dir) {
        try { relative(dir); } catch { return {eax:invalid,error:123}; }
        if (!mount.has(dir) || !mount.stat(dir).directory) return {eax:invalid,error:3};
      }
      return begin(mount.list(dir,mask));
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
