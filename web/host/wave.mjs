// The game registers a stdcall IOProc which reads loose files and BSA entries.
// Keep it in charge of I/O, including any page faults while filling the buffer.
const words=new Map(Object.entries({mmioOpenA:3,mmioClose:2,mmioRead:3,mmioGetInfo:3,
  mmioAdvance:3,mmioDescend:4,mmioAscend:3}));
const size=16384,notFound=0x109,invalid=0x106;
const riff=0x46464952,wave=0x45564157,fmt=0x20746d66,data=0x61746164;
export function waveReader({guest,get,put,span},reserve) {
  const handles=new Map();
  let next=0x66000000;
  function* io(file,message,a=0,b=0) {
    const reply=yield {target:0x691950,args:[file.ptr,message,a,b]};
    return reply.eax;
  }
  function* open(path,info,flags,frame) {
    if (flags!==0x10000 || !span(info,72,frame) || get(info+4)!==0x564157 ||
        get(info+8)!==0x691950 || !span(path,1,frame) || handles.size>=64) return 0;
    const end=guest.subarray(path,path+260).indexOf(0);
    if (end<=0 || !span(path,end+1,frame)) return 0;
    const block=reserve(size+72);
    if (!block) return 0;
    const {ptr}=block,base=ptr+72,id=next++;
    const file={ptr,base,block,pos:0,limit:0,chunk:null};
    guest.copyWithin(ptr,info,info+72);
    put(ptr,flags);put(ptr+20,size);put(ptr+24,base);put(ptr+68,id);
    if (yield* io(file,3,path)) {block.dispose();return 0;}
    handles.set(id,file);
    return id;
  }
  function* read(file,n) {
    if (n<=0 || n>size) return false;
    const got=yield* io(file,0,file.base,n);
    if (got!==n) return false;
    file.pos+=got;
    return true;
  }
  function* skip(file,end) {
    if (end<file.pos || end>file.limit) return false;
    if (end===file.pos) return true;
    if ((yield* io(file,2,end,0)) || get(file.ptr+44)!==end) return false;
    file.pos=end;
    return true;
  }
  function describe(file,at,id,n,type,start) {
    put(at,id);put(at+4,n);put(at+8,type);put(at+12,start);put(at+16,0);
    file.chunk={at,id,end:start+n};
    return 0;
  }
  function* descend(file,at,parent,flags,frame) {
    if (!span(at,20,frame)) return invalid;
    const p=file.base;
    if (!parent && !flags && !file.pos) {
      if (!(yield* read(file,12)) || get(p)!==riff || get(p+8)!==wave) return notFound;
      file.limit=get(p+4)+8;
      if (file.limit<12 || file.limit>0x7fffffff) return notFound;
      file.root=at;
      return describe(file,at,riff,file.limit-8,wave,8);
    }
    const id=get(at);
    if (parent!==file.root || flags!==16 || (id!==fmt && id!==data)) return invalid;
    for (let i=0;i<256 && file.pos+8<=file.limit;i++) {
      if (!(yield* read(file,8))) break;
      const n=get(p+4),end=file.pos+n;
      if (end>file.limit) break;
      if (get(p)===id) return describe(file,at,id,n,0,file.pos);
      if (!(yield* skip(file,end+(n&1)))) break;
    }
    return notFound;
  }
  function* run(name,[id,b,c,d],frame) {
    if (name==='mmioOpenA') return yield* open(id,b,c,frame);
    const file=handles.get(id);
    if (!file) return invalid;
    const {chunk,ptr,base}=file;
    if (name==='mmioClose') {
      handles.delete(id);
      const result=yield* io(file,4);
      file.block.dispose();
      return result;
    }
    if (name==='mmioDescend') return yield* descend(file,b,c,d,frame);
    if (!chunk) return invalid;
    if (name==='mmioAscend') {
      if (b!==chunk.at || c) return invalid;
      return (yield* skip(file,chunk.end+(chunk.end&1)))?0:invalid;
    }
    if (name==='mmioRead') {
      const n=Math.min(c,chunk.end-file.pos);
      if (!n) return 0;
      if (n>size || !span(b,n,frame) || !(yield* read(file,n))) return 0xffffffff;
      guest.copyWithin(b,base,base+n);
      return n;
    }
    if (chunk.id!==data || c || !span(b,72,frame)) return invalid;
    const n=name==='mmioAdvance'?Math.min(size,chunk.end-file.pos):0;
    if (name==='mmioAdvance' && (!n || !(yield* read(file,n)))) return invalid;
    put(ptr+28,base);put(ptr+32,base+n);put(ptr+36,base+size);put(ptr+40,file.pos-n);
    guest.copyWithin(b,ptr,ptr+72);
    return 0;
  }
  return {dll:'winmm.dll',words:n=>words.get(n),call:(name,args,thread,frame)=>({sequence:run(name,args,frame)})};
}
