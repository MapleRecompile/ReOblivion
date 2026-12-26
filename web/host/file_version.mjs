import {moduleResources} from './windows.mjs';
import {GAME_DIR} from './process.mjs';

const words=new Map([['GetFileVersionInfoSizeA',2],['GetFileVersionInfoA',4],['VerQueryValueA',4]]);
const align=n=>Math.ceil(n/4)*4;
const paths=['oblivion.exe',GAME_DIR.toLowerCase()+'\\oblivion.exe'];

// Parse the copied RT_VERSION tree. Child padding is relative to the block,
// including when the guest supplies an unaligned pointer.
function versionString(bytes,keys) {
  const view=new DataView(bytes.buffer,bytes.byteOffset,bytes.length);
  const word=p=>view.getUint16(p,true);
  function find(start,limit,depth) {
    for (let p=start;p+6<=limit;) {
      const end=p+word(p),count=word(p+2),type=word(p+4);
      if (end<p+8 || end>limit || type>1) return;
      let at=p+6,key='';
      for (;at+2<=end && word(at);at+=2) key+=String.fromCharCode(word(at));
      if (at+2>end) return;
      if (key.toLowerCase()===keys[depth]) {
        const data=align(at+2),next=data+count*(type?2:1);
        if (next>end) return;
        if (depth+1<keys.length) return find(align(next),end,depth+1);
        if (!type || !count || word(next-2)!==0) return;
        const result=new Uint8Array(count);
        for (let i=0;i<count-1;i++) {
          const c=word(data+2*i);
          if (!c || c>127) return;
          result[i]=c;
        }
        return result;
      }
      p=align(end);
    }
  }
  return find(0,bytes.length,0);
}

export function fileVersion(guest,virtual) {
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const put=(p,v)=>view.setUint32(p,v,true);
  function name(p) {
    if (p<65536 || p>=guest.length) return;
    const text=guest.subarray(p,p+260),end=text.indexOf(0);
    if (end>=0) return String.fromCharCode(...text.subarray(0,end)).toLowerCase();
  }
  function call(op,[a,b,c,d],thread,frame) {
    const valid=(p,n)=>virtual.writable(p,n) && !(frame && p<frame.end && p+n>frame.start);
    const fail=error=>({eax:0,error});
    const row=moduleResources(guest).lookup(16,1);
    if (!row || row.bytes<6) return fail(1813);
    // Keep room for ANSI conversion inside the caller-owned version block.
    const size=align(row.bytes)+Math.ceil(row.bytes/2);
    if (op==='GetFileVersionInfoSizeA') {
      if (b && !valid(b,4)) return fail(998);
      if (b) put(b,0);
      return paths.includes(name(a))?size:fail(2);
    }
    if (op==='GetFileVersionInfoA') {
      if (!paths.includes(name(a))) return fail(2);
      if (c<size) return fail(122);
      if (!valid(d,size)) return fail(998);
      guest.set(guest.subarray(row.ptr,row.ptr+row.bytes),d);
      guest.fill(0,d+row.bytes,d+size);
      return 1;
    }
    const query=name(b);
    if (op!=='VerQueryValueA' || !/^\\stringfileinfo\\040904b0\\(file|product)version$/.test(query))
      return {pending:'unsupported version query'};
    if (!valid(a,size) || !valid(c,4) || !valid(d,4) || Math.abs(c-d)<4 ||
        [c,d].some(p=>p<a+size && p+4>a)) return fail(998);
    const result=versionString(guest.subarray(a,a+row.bytes),['vs_version_info',...query.slice(1).split('\\')]);
    if (!result) return fail(13);
    const ptr=a+align(row.bytes);
    guest.set(result,ptr);
    put(c,ptr);
    put(d,result.length);
    return 1;
  }
  return {dll:'version.dll',words:n=>words.get(n),call};
}
