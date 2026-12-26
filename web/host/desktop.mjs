// A browser instance has a private top-level window list and a guest-local
// account. No native desktop or host username is queried.
export function desktop(guest,{windows=new Map()}={}) {
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const account=new TextEncoder().encode('Player\0');
  function valid(p,n,frame) {
    if (p<65536 || p+n>guest.length || (frame && p<frame.end && p+n>frame.start))
      throw RangeError('invalid desktop output');
  }
  function match(ptr) {
    if (!ptr) return ()=>true;
    if (ptr<65536 || ptr>=guest.length) return null;
    const data=guest.subarray(ptr,ptr+512),end=data.indexOf(0);
    if (end<0 || data.subarray(0,end).some(c=>c>127)) return null;
    const name=String.fromCharCode(...data.subarray(0,end)).toLowerCase();
    return value=>value.toLowerCase()===name;
  }
  const user={
    dll:'user32.dll',words:n=>n==='FindWindowA'?2:undefined,
    call(name,[classPtr,titlePtr]) {
      const klass=match(classPtr),title=match(titlePtr);
      if (!klass || !title) return {pending:'unsupported window name or atom'};
      for (const [h,item] of windows)
        if (!item.parent && klass(item.className) && title(item.title)) return {eax:h};
      return {eax:0};
    }
  };
  const accountInfo={
    dll:'advapi32.dll',words:n=>n==='GetUserNameA'?2:undefined,
    call(name,[dst,length],thread,frame) {
      valid(length,4,frame);
      if (view.getUint32(length,true)<account.length) {
        view.setUint32(length,account.length,true);
        return {eax:0,error:122};
      }
      valid(dst,account.length,frame);
      if (dst<length+4 && length<dst+account.length) throw RangeError('overlapping account output');
      guest.set(account,dst);
      view.setUint32(length,account.length,true);
      return {eax:1};
    }
  };
  return [user,accountInfo];
}
