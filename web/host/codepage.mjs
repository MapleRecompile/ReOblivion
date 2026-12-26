// English XP profile. Keep numeric code-page identities separate from aliases.
const words = new Map([
  ['GetACP',0], ['GetOEMCP',0], ['IsValidCodePage',1], ['GetCPInfo',2],
  ['MultiByteToWideChar',6], ['WideCharToMultiByte',8],
  ['lstrcpyA',2], ['lstrcatA',2],
]);
const ACP=1252, OEM=437, ASCII=20127, UTF8=65001;
const pages=new Set([ACP,OEM,ASCII,UTF8]);
const aliases=new Map([[0,ACP],[1,OEM],[3,ACP]]);
const ansi='€\u0081‚ƒ„…†‡ˆ‰Š‹Œ\u008dŽ\u008f\u0090‘’“”•–—˜™š›œ\u009džŸ';
const oem='ÇüéâäàåçêëèïîìÄÅÉæÆôöòûùÿÖÜ¢£¥₧ƒ'+
  'áíóúñÑªº¿⌐¬½¼¡«»░▒▓│┤╡╢╖╕╣║╗╝╜╛┐'+
  '└┴┬├─┼╞╟╚╔╩╦╠═╬╧╨╤╥╙╘╒╓╫╪┘┌█▄▌▐▀'+
  'αßΓπΣσµτΦΘΩδ∞φε∩≡±≥≤⌠⌡÷≈°∙·√ⁿ²■\u00a0';

function decodeByte(cp,b) {
  if (b<128) return b;
  if (cp===ASCII) return undefined;
  if (cp===OEM) return oem.charCodeAt(b-128);
  return b<160 ? ansi.charCodeAt(b-128) : b;
}
const reverse=new Map([ACP,OEM,ASCII].map(cp=>{
  const map=new Map();
  for (let b=0;b<256;b++) {
    const c=decodeByte(cp,b);
    if (c!==undefined) map.set(c,b);
  }
  return [cp,map];
}));

// XP allows encoded surrogate halves. Reject overlong forms and values > U+10FFFF.
function readUtf8(bytes,p,end) {
  const b=bytes[p];
  if (b<128) return b;
  if (b<0xc2 || b>0xf4) return undefined;
  const count=b<0xe0 ? 2 : b<0xf0 ? 3 : 4;
  if (p+count>end) return undefined;
  let c=b & (127>>count);
  for (let i=1;i<count;i++) {
    const next=bytes[p+i];
    if ((next & 192)!==128) return undefined;
    c=(c<<6) | (next & 63);
  }
  if ((count===3 && c<2048) || (count===4 && c<65536) || c>0x10ffff) return undefined;
  return c;
}
function utf8Length(c) {
  return c<128 ? 1 : c<2048 ? 2 : c<65536 ? 3 : 4;
}
function writeUtf8(bytes,p,c,n) {
  if (n===1) { bytes[p]=c; return; }
  for (let i=n-1;i>0;i--) {
    bytes[p+i]=128 | (c & 63);
    c>>>=6;
  }
  bytes[p]=(n===2 ? 192 : n===3 ? 224 : 240) | c;
}

const fail=error=>({eax:0,error});
const invalid=()=>fail(87);
const overlaps=(p,n,q,m)=>p<q+m && q<p+n;

export function codePages(guest) {
  const view=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
  const valid=(p,n)=>p===(p>>>0) && p>=65536 && p+n<=guest.length;
  const wide=p=>view.getUint16(p,true);

  function call(name,args,thread) { // LastError belongs to the caller’s thread.
    if (name==='lstrcpyA' || name==='lstrcatA') {
      // The ANSI APIs copy bytes, including the NUL, without transcoding.
      // They supply no capacity. Check both guest spans before writing.
      const [dest,source]=args;
      if (!valid(dest,1) || !valid(source,1)) return {eax:0};
      const end=guest.indexOf(0,source);
      const write=name==='lstrcatA'?guest.indexOf(0,dest):dest;
      if (end<0 || write<0 || !valid(write,end-source+1)) return {eax:0};
      // The file loader can pass its own path field back as the source.
      if (name==='lstrcpyA' && dest===source) return {eax:dest};
      if (overlaps(dest,write-dest+end-source+1,source,end-source+1))
        return {pending:'overlapping-ANSI-strings'};
      guest.copyWithin(write,source,end+1);
      return {eax:dest};
    }
    if (name==='GetACP') return {eax:ACP};
    if (name==='GetOEMCP') return {eax:OEM};
    if (!words.has(name)) return {pending:'unknown-code-page-service'};
    const [id,flags,src,len,dst,cap,def=0,used=0]=args;
    const cp=aliases.get(id) ?? id;
    if (name==='IsValidCodePage') {
      if (pages.has(id)) return {eax:1};
      if (id<=3 || id>65535) return {eax:0};
      return {pending:'unverified-code-page-'+id};
    }
    if (id>65535) return invalid();
    if (!pages.has(cp)) return {pending:'unverified-code-page-'+id};
    if (name==='GetCPInfo') {
      const p=args[1];
      if (!valid(p,20)) return invalid();
      guest.fill(0,p,p+20);
      view.setUint32(p,cp===UTF8 ? 4 : 1,true);
      guest[p+4]=63;
      return {eax:1};
    }

    const toWide=name==='MultiByteToWideChar';
    const inSize=toWide ? 1 : 2, outSize=toWide ? 2 : 1;
    const n=len|0, capacity=cap|0;
    if (src===dst || !n || n< -1 || capacity<0 || !valid(src,inSize) ||
        (capacity && !valid(dst,capacity*outSize))) return invalid();
    if (cp===UTF8) {
      if (!toWide && (def || used)) return invalid();
      if (flags!==0 && !(toWide && flags===8)) return fail(1004);
    } else if (toWide) {
      if ((flags & ~15) || (flags & 3)===3) return fail(1004);
      if (flags & 6) return {pending:'composite-or-glyph-conversion'};
    } else {
      if (flags & ~0x670) return fail(1004);
      if (flags & 0x270) return {pending:'composite-conversion'};
      if ((def && !valid(def,1)) || (used && !valid(used,4))) return invalid();
    }

    let end=src+n*inSize;
    if (n===-1) {
      end=src;
      while (end+inSize<=guest.length && (toWide ? guest[end] : wide(end))) end+=inSize;
      end+=inSize;
    }
    if (end>guest.length || (capacity && overlaps(src,end-src,dst,capacity*outSize))) return invalid();
    if (used && (overlaps(used,4,src,end-src) || (capacity && overlaps(used,4,dst,capacity))))
      return invalid();
    const fallback=def ? guest[def] : 63;

    // Measure and validate first. No guest byte changes on pending or insufficient output.
    function convert(write) {
      let size=0, substituted=false, dropped=false;
      for (let p=src;p<end;) {
        if (toWide) {
          let c=cp===UTF8 ? readUtf8(guest,p,end) : decodeByte(cp,guest[p]);
          if (c===undefined) {
            if (flags & 8) return fail(1113);
            if (cp===UTF8) { dropped=true; p++; continue; }
            c=63;
          }
          p+=cp===UTF8 ? utf8Length(c) : 1;
          if (c>=65536) {
            c-=65536;
            if (write) view.setUint16(dst+2*size,0xd800+(c>>10),true);
            size++;
            c=0xdc00+(c & 1023);
          }
          if (write) view.setUint16(dst+2*size,c,true);
          size++;
        } else {
          let c=wide(p);
          p+=2;
          if (cp===UTF8) {
            if (c>=0xd800 && c<=0xdbff && p<end && (wide(p) & 0xfc00)===0xdc00) {
              c=65536+((c-0xd800)<<10)+(wide(p)-0xdc00);
              p+=2;
            }
            const count=utf8Length(c);
            if (write) writeUtf8(guest,dst+size,c,count);
            size+=count;
          } else {
            let b=reverse.get(cp).get(c);
            if (cp===ACP && !(flags & 0x400) && c===0x191) b=0x83;
            if (b===undefined) {
              // Microsoft bestfit1252 WCTABLE has no mapping for U+039C (uppercased micro sign).
              if (!(flags & 0x400) && !(cp===ACP && c===0x39c))
                return {pending:'unverified-best-fit-'+cp};
              b=fallback;
              substituted=true;
            }
            if (write) guest[dst+size]=b;
            size++;
          }
        }
      }
      if (used && (write || !capacity)) view.setUint32(used,+substituted,true);
      return dropped ? {eax:size,error:1113} : {eax:size};
    }
    const query=convert(false);
    if (!capacity || !query.eax) return query;
    return query.eax>capacity ? fail(122) : convert(true);
  }
  return {call,words:name=>words.get(name)};
}
