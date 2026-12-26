import {localData} from './profile.mjs';
import {relative} from './readonly.mjs';

export const listPath=localData+'\\Oblivion\\Plugins.txt';
const first=0x62000000,limit=0x63000000,invalid=0xffffffff;
const words=new Map(Object.entries({CreateFileA:7,GetFileType:1,ReadFile:5,SetFilePointer:4,
  GetFileSize:2,CloseHandle:1}));

function encode({pluginPlan,mount}) {
  if (!pluginPlan) return null;
  if (!mount || pluginPlan.generation!==mount.generation || !pluginPlan.ordered.length ||
      pluginPlan.ordered.length>255) throw Error('plugin generation mismatch');
  const seen=new Set();
  const names=pluginPlan.ordered.map(row=>{
    const name=relative(row.name);
    if (name.includes('/') || /^[#; ]/.test(name) || !/^[ -~]+\.(esm|esp)$/i.test(name) ||
        row.key!==name.toLowerCase() || seen.has(row.key) ||
        !row.masters.every(m=>seen.has(m.toLowerCase())) ||
        mount.stat('Data/'+name).provider!==row.provider) throw Error('invalid plugin record');
    seen.add(row.key);
    return name;
  });
  if (names[0].toLowerCase()!=='oblivion.esm') throw Error('missing primary master');
  return new TextEncoder().encode(names.join('\r\n')+'\r\n');
}

export function pluginFile(guest,profile={},process,sync) {
  const data=encode(profile), handles=new Map();
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  let next=first,opens=0,read=0;
  const get=p=>view.getUint32(p,true), put=(p,n)=>view.setUint32(p,n,true);
  function call(name,args,thread,frame) {
    const [h,b,c,d,e,f,g]=args;
    function check(p,n) {
      if (p<65536 || p+n>guest.length || (frame && p<frame.end && p+n>frame.start))
        throw RangeError('invalid guest file buffer');
    }
    if (name==='CreateFileA') {
      check(h,1);
      const text=guest.subarray(h,h+260), n=text.indexOf(0);
      if (n<0 || String.fromCharCode(...text.subarray(0,n)).toLowerCase()!==listPath.toLowerCase())
        return {pending:'unmounted file'};
      if (b!==0x80000000 || c!==3 || e!==3 || f!==128 || g)
        return {pending:'unsupported plugin file mode'};
      if (d) {
        check(d,12);
        if (get(d)!==12 || get(d+4)) return {pending:'custom file security'};
      }
      if (!data) return {eax:invalid,error:2};
      if (next>=limit) return {eax:invalid,error:8};
      const handle=next;
      next+=4;
      opens++;
      handles.set(handle,{pos:0});
      return {eax:handle};
    }
    if (h<first || h>=limit) {
      if (name==='GetFileType') return process.call(name,args,thread,frame);
      if (name==='CloseHandle') return sync.call(name,args,thread,frame);
      return {pending:'unclassified file handle'};
    }
    const file=handles.get(h);
    if (!file) return {eax:name==='GetFileSize'||name==='SetFilePointer'?invalid:0,error:6};
    switch (name) {
      case 'GetFileType': return {eax:1};
      case 'GetFileSize':
        if (b) { check(b,4); put(b,0); }
        return {eax:data.length};
      case 'ReadFile': {
        if (e) return {pending:'overlapped plugin read'};
        check(d,4);
        const n=Math.max(0,Math.min(c,data.length-file.pos));
        if (n) {
          check(b,n);
          if (b<d+4 && d<b+n) throw RangeError('overlapping file outputs');
          guest.set(data.subarray(file.pos,file.pos+n),b);
        }
        put(d,n);
        file.pos+=n;
        read+=n;
        return {eax:1};
      }
      case 'SetFilePointer': {
        if (d>2) return {eax:invalid,error:87};
        if (c) check(c,4);
        const delta=c?BigInt.asIntN(64,(BigInt(get(c))<<32n)|BigInt(b)):BigInt(b|0);
        const pos=BigInt([0,file.pos,data.length][d])+delta;
        if (pos<0n) return {eax:invalid,error:131};
        if (pos>=0xffffffffn) return {pending:'large plugin seek'};
        if (c) put(c,0);
        file.pos=Number(pos);
        return {eax:file.pos};
      }
      case 'CloseHandle': handles.delete(h); return {eax:1};
    }
  }
  return {call,words:name=>words.get(name),stats:()=>({opens,read,handles:handles.size})};
}
