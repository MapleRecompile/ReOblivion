// Narrow English test profile. Stay within the CP1252 repertoire used by the
// CRT, avoiding browser locale, multi-code-unit case expansions and sort keys.
const contracts=new Map([['GetStringTypeW',4],['LCMapStringW',6],['GetUserDefaultLCID',0]]);
const includes=c=>c<=255 || '€‚ƒ„…†‡ˆ‰Š‹ŒŽ‘’“”•–—˜™š›œžŸ'.includes(String.fromCharCode(c));
const fail=error=>({eax:0,error});
function flags(c) {
  const s=String.fromCharCode(c);
  let bits=0x200;
  if (/\p{Lu}/u.test(s)) bits|=1;
  if (/\p{Ll}/u.test(s)) bits|=2;
  if (c>=48 && c<=57) bits|=4;
  if ((c>=9 && c<=13) || c===32 || c===160) bits|=8;
  if (c<32 || (c>=127 && c<=159)) bits|=32;
  if (c===9 || c===32 || c===160) bits|=64;
  if (/[A-Fa-f0-9]/.test(s)) bits|=128;
  if (/\p{L}/u.test(s)) bits|=256;
  if (!(bits&(4|8|32|256))) bits|=16;
  return bits;
}
export function englishLocale(guest) {
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const fits=(p,n)=>p>=65536 && p+2*n<=guest.length;
  const read=p=>view.getUint16(p,true);
  function call(name,args,thread,frame) {
    if (name==='GetUserDefaultLCID') return {eax:0x409};
    const classify=name==='GetStringTypeW';
    const [lcid,mode,src,count,dst,capacity]=classify?[0,...args,args[2]]:args;
    if (![0,0x400,0x800,0x409].includes(lcid) ||
        (classify ? mode!==1 : ![0x100,0x200].includes(mode)))
      return {pending:'unverified locale or mapping flags'};
    let n=count|0;
    if (!fits(src,1) || !n || n< -1 || (!classify && (capacity|0)<0)) return fail(87);
    if (n===-1) {
      n=0;
      do {
        if (!fits(src,n+1)) return fail(87);
      } while (read(src+2*n++)!==0);
    }
    if (!fits(src,n)) return fail(87);
    const measure=!classify && !capacity;
    if (!measure) {
      if (!classify && capacity<n) return fail(122);
      if (!fits(dst,n) || ((classify || src!==dst) && dst<src+2*n && src<dst+2*n)) return fail(87);
      if (frame && dst<frame.end && dst+2*n>frame.start) throw RangeError('overlapping call frame');
    }
    for (let i=0;i<n;i++) if (!includes(read(src+2*i))) return {pending:'unverified Unicode character'};
    if (!measure) for (let i=0;i<n;i++) {
      const c=read(src+2*i);
      let result;
      if (classify) result=flags(c);
      else {
        const s=String.fromCharCode(c);
        const mapped=mode===0x100?s.toLowerCase():s.toUpperCase();
        result=mapped.length===1?mapped.charCodeAt(0):c;
      }
      view.setUint16(dst+2*i,result,true);
    }
    return {eax:classify?1:n};
  }
  return {words:name=>contracts.get(name),call};
}
