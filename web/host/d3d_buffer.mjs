import {coreManagedCopy} from '../../third_party/RecompCore/web/managed.mjs';

const invalid=0x8876086c,exhausted=0x8876017c,lost=0x88760868;
const dynamic=0x200,writeOnly=8,readOnly=0x10,noOverwrite=0x1000,discard=0x2000;
const vertex='IDirect3DVertexBuffer9',index='IDirect3DIndexBuffer9';
const methods=[['GetDevice',2],['SetPrivateData',5],['GetPrivateData',4],['FreePrivateData',2],
  ['SetPriority',2],['GetPriority',1],['PreLoad',1],['GetType',1],
  ['Lock',5],['Unlock',1],['GetDesc',2]];

export function bufferFactory(com,reserve) {
  com.define(vertex,'b5b14bb670fdf64dbf9119d0a12455e3',methods,'IDirect3DResource9');
  com.define(index,'5ed69d7cf7d32945acee785830acde35',methods,'IDirect3DResource9');
  const {put,span,guest,retain,drop}=com;
  const resources=new Map();
  let created=0,bytes=0,uploads=0,uploadedBytes=0;
  function create(device,target,indices,args,frame) {
    const [size,usage,format,pool,out,shared]=args;
    if (!size || !span(out,4,frame)) return invalid;
    if (indices && (![101,102].includes(format) || size%(format===101?2:4))) return invalid;
    if (pool===1 && (usage&dynamic)) return invalid;
    if (shared || pool>1 || (usage&~(dynamic|writeOnly)))
      return {pending:'unsupported D3D9 buffer usage or pool'};
    if (!reserve || !target.createBuffer) return {pending:'missing D3D9 buffer storage'};
    if (target.lost()) return lost;
    const capacity=Math.ceil(size/4)*4;
    if (capacity>guest.length) return exhausted;
    const gpu=target.createBuffer(indices,capacity);
    if (!gpu) return exhausted;
    if (gpu.pending) return gpu;
    const backing=reserve(capacity);
    if (!backing) { gpu.destroy(); return exhausted; }
    const {ptr}=backing,type=indices?7:6;
    const desc=indices?[format,type,usage,pool,size]:[100,type,usage,pool,size,format];
    const buffer={gpu,indices,format,size,lock:null,ensure};
    let self,priority=0,replacement;
    function upload(start,end) {
      buffer.gpu.upload(start,guest.subarray(ptr+start,ptr+end));
      uploads++;
      uploadedBytes+=end-start;
    }
    function destroy() { buffer.gpu.destroy(); buffer.gpu=undefined; }
    if (pool===1) buffer.copy=coreManagedCopy(()=>{
      buffer.gpu=replacement;
      replacement=undefined;
      upload(0,capacity);
    },destroy,()=>!!buffer.lock,target.lost);
    function ensure() {
      if (target.lost()) return lost;
      if (buffer.lock) return invalid;
      if (buffer.gpu) return 0;
      replacement=target.createBuffer(indices,capacity);
      if (!replacement) return exhausted;
      if (replacement.pending) return replacement;
      buffer.copy.ensure();
      return 0;
    }
    function run(op,[a,b,c,d],thread,f) {
      switch (op) {
        case 'GetDevice':
          if (!span(a,4,f)) return invalid;
          retain(device);
          put(a,device);
          return 0;
        case 'SetPriority': {
          const old=priority;
          if (pool===1) priority=a;
          return old;
        }
        case 'GetPriority': return priority;
        case 'PreLoad': return ensure();
        case 'GetType': return type;
        case 'GetDesc':
          if (!span(a,4*desc.length,f)) return invalid;
          desc.forEach((x,i)=>put(a+4*i,x));
          return 0;
        case 'Lock': {
          const length=b||size-a,mode=d&(discard|noOverwrite);
          if (buffer.lock || a>=size || length>size-a || !span(c,4,f) ||
              (c<ptr+capacity && ptr<c+4) || (d&~(readOnly|0x800|discard|noOverwrite)) ||
              (mode && (!(usage&dynamic) || mode===(discard|noOverwrite))) ||
              ((d&readOnly) && ((usage&writeOnly) || mode))) return invalid;
          if (target.lost()) return lost;
          buffer.lock={offset:a,length,flags:d};
          put(c,ptr+a);
          return 0;
        }
        case 'Unlock': {
          if (!buffer.lock) return invalid;
          const {offset,length,flags}=buffer.lock;
          buffer.lock=null;
          if (target.lost()) return lost;
          if (buffer.gpu && !(flags&readOnly)) {
            // Queue writes use whole words. The shadow also owns the padding
            // and any adjacent 16-bit index that shares a boundary word.
            const start=offset-offset%4,end=Math.ceil((offset+length)/4)*4;
            upload(start,end);
          }
          return 0;
        }
      }
    }
    function dispose() {
      resources.delete(self);
      bytes-=capacity;
      if (buffer.copy) buffer.copy.dispose(); else destroy();
      backing.dispose();
      drop(device);
    }
    try { self=com.make(indices?index:vertex,run,dispose); }
    catch (error) { gpu.destroy(); backing.dispose(); throw error; }
    retain(device);
    resources.set(self,buffer);
    created++;
    bytes+=capacity;
    put(out,self);
    return 0;
  }
  function evict() {
    for (const {copy} of resources.values()) copy?.evict();
  }
  return {create,evict,hasDefault:()=>[...resources.values()].some(b=>!b.copy),lookup:ptr=>resources.get(ptr),
    stats:()=>({live:resources.size,created,bytes,uploads,uploadedBytes})};
}
