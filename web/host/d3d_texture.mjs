import {coreManagedCopy} from '../../third_party/RecompCore/web/managed.mjs';
import {textureLayout,region} from '../gpu/texture.mjs';

const invalid=0x8876086c, exhausted=0x8876017c;
const resource='IDirect3DResource9',base='IDirect3DBaseTexture9',texture='IDirect3DTexture9';
const textureIID='2712c385e53d004f9b3af11ac38c18b5';
const surface='IDirect3DSurface9',cube='IDirect3DCubeTexture9';
const readOnly=0x10,noDirty=0x8000;
const methods=[['GetDevice',2],['SetPrivateData',5],['GetPrivateData',4],['FreePrivateData',2],
  ['SetPriority',2],['GetPriority',1],['PreLoad',1],['GetType',1],
  ['SetLOD',2],['GetLOD',1],['GetLevelCount',1],['SetAutoGenFilterType',2],
  ['GetAutoGenFilterType',1],['GenerateMipSubLevels',1],['GetLevelDesc',3],
  ['GetSurfaceLevel',3],['LockRect',5],['UnlockRect',2],['AddDirtyRect',2]];

export function textureFactory(com,reserve,{bc=false,limits={}}={}) {
  com.ancestor(resource,'5dc0ee057d8f6243b999d1baf357c704');
  com.ancestor(base,'7ea80c583c1d544d991db7d3e3c298ce',resource);
  com.define(texture,textureIID,methods,base);
  com.define(cube,'812ff3ff53d93a47922393d652aba93f',[...methods.slice(0,15),
    ['GetCubeMapSurface',4],['LockRect',6],['UnlockRect',3],['AddDirtyRect',3]],base);
  const {guest,get,put,span,retain,drop}=com;
  const resources=new Map(),renderViews=new Map(),cpuViews=new Map();
  // Index the 16 pixel samplers directly on every draw. Keep binding order
  // separately so Reset and device teardown release resources as before.
  const bindings=new Array(16).fill(null),active=new Set();
  function release(row) {
    if (--row.refs===0) row.dispose();
  }
  function bind(stage,ptr) {
    if (!Number.isInteger(stage) || stage<0 || stage>=bindings.length) return invalid;
    const old=bindings[stage];
    // A stage keeps the texture alive even after its last public release.
    // Rebinding a stale pointer must still fail without dropping that stage.
    if (old && old.ptr===ptr) return old.external?0:invalid;
    const next=ptr?resources.get(ptr):undefined;
    if (ptr && (!next?.external || next.pool===2)) return invalid;
    if (next) {
      next.refs++;
      if (!old) active.add(stage);
    } else if (old) active.delete(stage);
    bindings[stage]=next??null;
    if (old) release(old);
    return 0;
  }
  function clearBindings() {
    for (const stage of active) release(bindings[stage]);
    active.clear();
    bindings.fill(null);
  }
  function sample(stage) {
    const row=bindings[stage];
    if (!row) return null;
    if (row.locks || (row.copy && !row.copy.ensure())) return false;
    return row.sample();
  }
  const side=Math.min(4096,limits.maxTextureDimension2D??4096);
  let created=0,cpuBytes=0,uploads=0,uploadedBytes=0,targets=0,targetBytes=0;
  function createCube(device,target,[edge,count,usage,format,pool,out,handle],frame) {
    if (![21,22,32,33].includes(format)) return invalid;
    return create(device,target,[edge,edge,count,usage,format,pool,out,handle],frame,undefined,true);
  }
  function createOffscreen(device,target,[w,h,format,pool,out,shared],frame) {
    if (pool!==2 || format!==22 || shared) return invalid;
    return create(device,target,[w,h,1,0,format,pool,out,0],frame,undefined,false,true);
  }
  function create(device,target,args,frame,initialize,isCube=false,standalone=false) {
    const [w,h,count,usage,format,pool,out,handle]=args;
    if (!span(out,4,frame)) return invalid;
    const render=usage===1;
    if (handle || (!render && (usage || (pool!==1 && pool!==2))))
      return {pending:'unsupported D3D9 texture usage or pool'};
    if (render && (pool!==0 || initialize || ![21,22,32,33,113,114,116].includes(format))) return invalid;
    const layout=textureLayout(w,h,count,format,bc,side);
    if (!layout) return invalid;
    const {levels}=layout;
    if (isCube) {
      layout.cube=true;
      layout.bytes*=6;
    }
    // Keep the public mip chain per face. Locks, copies and CPU offsets
    // are independent for all face/mip combinations.
    const sub=isCube?Array.from({length:6},(_,face)=>levels.map(l=>({
      ...l,face,offset:l.offset+face*(layout.bytes/6)
    }))).flat():levels;
    const index=(face,mip)=>face<6 && mip<levels.length?face*levels.length+mip:-1;
    const views=new Map();
    let backing,ptr,pixels,gpu,copy,self,sampled,priority=0,lod=0;
    if (render) {
      if (!target.createRenderTexture) return {pending:'missing D3D9 render target storage'};
      if (target.lost()) return 0x88760868;
      gpu=target.createRenderTexture(layout);
      if (!gpu) return exhausted;
      if (gpu.pending) return gpu;
    } else {
      if (!reserve || (pool===1 && !target.createTexture)) return {pending:'missing D3D9 texture storage'};
      // Large managed mip chains can occupy most of the guest arena
      // across a cell transition. Only LockRect exposes an x86 pointer.
      // Keep their CPU copy in the worker and map just the locked range.
      if (pool===1 && (levels.length>1 || layout.block>1) &&
          layout.bytes>=65536 && cpuBytes+layout.bytes<=guest.length) {
        pixels=new Uint8Array(layout.bytes);
      } else {
        backing=reserve(layout.bytes);
        if (!backing) return exhausted;
        ptr=backing.ptr;
        pixels=guest.subarray(ptr,ptr+layout.bytes);
      }
    }
    // Texture and surface aliases use the same lock/unlock pair below.
    // A sampler needs to know if any face or mip is busy on every draw.
    const locked=()=>resource.locks!==0;
    function upload(i,rect) {
      gpu.upload(i%levels.length,rect,pixels.subarray(rect.start,rect.start+rect.length),sub[i].face);
      uploads++;
      uploadedBytes+=rect.rows*rect.rowBytes;
    }
    function allocate() {
      gpu=target.createTexture(layout);
      // A recreated managed resource has to repopulate every mip.
      if (copy) sub.forEach((l,i)=>upload(i,region(layout,l)));
    }
    function destroy() { gpu.destroy();gpu=sampled=undefined; }
    function parse(level,p,frame) {
      if (!p) return region(layout,level);
      if (span(p,16,frame)) return region(layout,level,[get(p),get(p+4),get(p+8),get(p+12)]);
    }
    function lock(i,out,rectPtr,flags,frame) {
      const l=sub[i];
      if (render || !l || l.lock || l.readback || !span(out,8,frame) || (backing && out<ptr+layout.bytes && ptr<out+8) ||
          flags&~(readOnly|noDirty|0x800)) return invalid;
      const rect=parse(l,rectPtr,frame);
      if (!rect) return invalid;
      let mapping;
      if (!backing) {
        mapping=reserve(rect.length);
        if (!mapping) return exhausted;
        if (out<mapping.ptr+rect.length && mapping.ptr<out+8) {
          mapping.dispose();
          return invalid;
        }
        guest.set(pixels.subarray(rect.start,rect.start+rect.length),mapping.ptr);
      }
      l.lock={rect,flags,mapping};
      resource.locks++;
      put(out,l.pitch);
      put(out+4,mapping?mapping.ptr:ptr+rect.start);
      return 0;
    }
    function unlock(i) {
      const l=sub[i];
      if (!l?.lock) return invalid;
      const {rect,flags,mapping}=l.lock;
      if (mapping && !(flags&readOnly)) {
        // Preserve the original pitch without writing adjacent blocks.
        if (rect.rowBytes===rect.pitch) {
          pixels.set(guest.subarray(mapping.ptr,mapping.ptr+rect.length),rect.start);
        } else for (let row=0;row<rect.rows;row++) {
          const at=mapping.ptr+row*rect.pitch;
          pixels.set(guest.subarray(at,at+rect.rowBytes),rect.start+row*rect.pitch);
        }
      }
      if (copy?.resident && !(flags&(readOnly|noDirty))) upload(i,rect);
      // A failed upload leaves this level locked for the retry. A nested
      // surface unlock may already have removed the same texture lock.
      if (l.lock) {
        mapping?.dispose();
        l.lock=undefined;
        resource.locks--;
      }
      return 0;
    }
    function describe(i,p,frame) {
      const l=levels[i];
      if (!l || !span(p,32,frame)) return invalid;
      [format,1,usage,pool,0,0,l.w,l.h].forEach((v,j)=>put(p+j*4,v));
      return 0;
    }
    function owner(out,frame) {
      if (!span(out,4,frame)) return invalid;
      retain(device);
      put(out,device);
      return 0;
    }
    function surfaceMethods(i,key) {
      return (op,[a,b,c],thread,f)=>{
        switch (op) {
          case 'GetDevice': return owner(a,f);
          case 'GetType': return 1;
          case 'GetContainer':
            if (!span(a,16,f) || !span(b,4,f)) return 0x80004003;
            return com.query(standalone?device:self,a,b);
          case 'GetDesc': return describe(i,a,f);
          case 'LockRect': return lock(key,a,b,c,f);
          case 'UnlockRect': return unlock(key);
        }
      };
    }
    function view(i,out,frame,face) {
      const key=isCube?index(face,i):i;
      const l=sub[key];
      if (!l || !span(out,4,frame)) return invalid;
      let ptrView=views.get(key);
      if (ptrView) retain(ptrView);
      else {
        ptrView=com.make(surface,surfaceMethods(i,key),()=>{renderViews.delete(ptrView);cpuViews.delete(ptrView);views.delete(key);drop(self);});
        views.set(key,ptrView);
        if (render) renderViews.set(ptrView,{ptr:ptrView,texture:gpu.texture,mip:i,format,
          width:l.w,height:l.h,opaque:layout.opaque,...(isCube?{face}:{})});
        else cpuViews.set(ptrView,{level:l,format,pool,bytes:pixels.subarray(l.offset,l.offset+l.size),
          changed(){ if (copy?.resident) upload(key,region(layout,l)); }});
        retain(self);
      }
      put(out,ptrView);
      return 0;
    }
    function run(op,[a,b,c,d,e],thread,f) {
      switch (op) {
        case 'GetDevice': return owner(a,f);
        case 'GetType': return isCube?5:3;
        case 'GetCubeMapSurface': return view(b,c,f,a);
        case 'GetLevelCount': return levels.length;
        case 'GetLevelDesc': return describe(a,b,f);
        case 'GetSurfaceLevel': return view(a,b,f);
        case 'LockRect': return isCube?lock(index(a,b),c,d,e,f):lock(a,b,c,d,f);
        case 'UnlockRect': return unlock(isCube?index(a,b):a);
        case 'GetPriority': return priority;
        case 'SetPriority': {const old=priority;if (copy) priority=a;return old;}
        case 'GetLOD': return lod;
        case 'SetLOD': {const old=lod;if (copy) lod=Math.min(a,levels.length-1);return old;}
        case 'PreLoad': copy?.ensure(); return 0;
        case 'AddDirtyRect': {
          const key=isCube?index(a,0):0;
          if (key<0) return invalid;
          const rect=parse(sub[key],isCube?b:a,f);
          if (render || !rect || locked()) return invalid;
          if (copy?.resident) upload(key,rect);
          return 0;
        }
      }
    }
    function dispose() {
      resources.delete(self);
      if (render) {
        destroy();
        targets--;
        targetBytes-=layout.bytes;
      } else {
        copy?.dispose();
        if (backing) backing.dispose();
        else for (const l of sub) l.lock?.mapping.dispose();
        cpuBytes-=layout.bytes;
      }
    }
    const resource={ptr:0,copy:null,layout,locks:0,dispose,pool,refs:1,external:true,
      sample() {
        // Lock and residency checks run before this lookup. Keep only the
        // current descriptor, leaving packets held by earlier draws intact.
        const texture=gpu.texture;
        if (!sampled || sampled.texture!==texture || sampled.lod!==lod)
          sampled=Object.freeze({ptr:self,texture,layout,lod});
        return sampled;
      }};
    function close() {
      resource.external=false;
      release(resource);
      drop(device);
    }
    try {
      if (initialize) initialize(pixels,layout);
      if (pool===1) {
        allocate();
        if (initialize) levels.forEach((level,i)=>upload(i,region(layout,level)));
        copy=coreManagedCopy(allocate,destroy,locked,target.lost);
      }
      if (standalone) {
        self=com.make(surface,surfaceMethods(0,0),()=>{
          cpuViews.delete(self);
          backing.dispose();
          cpuBytes-=layout.bytes;
          drop(device);
        });
        retain(device);
        cpuViews.set(self,{level:sub[0],format,pool,bytes:pixels,changed(){}});
        cpuBytes+=layout.bytes;
        put(out,self);
        return 0;
      }
      self=com.make(isCube?cube:texture,run,close);
    } catch (e) {
      gpu?.destroy();
      backing?.dispose();
      throw e;
    }
    retain(device);
    resource.ptr=self;
    resource.copy=copy;
    resources.set(self,resource);
    created++;
    if (render) { targets++; targetBytes+=layout.bytes; }
    else cpuBytes+=layout.bytes;
    put(out,self);
    return 0;
  }
  function copySurface(dst,src,convert) {
    const a=cpuViews.get(src),b=cpuViews.get(dst);
    if (!a || !b) return {pending:'unsupported D3DX surface storage'};
    if (a.level.lock || b.level.lock || a.level.readback || b.level.readback || src===dst) return invalid;
    const from=a.level,to=b.level;
    if (from.w!==to.w || from.h!==to.h) return {pending:'unsupported D3DX surface scaling'};
    const source=a.bytes,target=b.bytes;
    if (a.format===b.format) target.set(source);
    else if (!convert(source,a.format,from,target,b.format,to))
      return {pending:'unsupported D3DX surface conversion '+a.format+' to '+b.format};
    b.changed();
    return 0;
  }
  // The scheduler retries the same COM call after mapAsync. Publish bytes
  // only on that retry, never from a callback into possibly recycled storage.
  function readTarget(target,src,dst,thread) {
    const view=renderViews.get(src),row=cpuViews.get(dst);
    if (!view || row?.pool!==2 || row.format!==22 || row.format!==view.format) return invalid;
    const l=row.level;
    if (l.lock || view.width!==l.w || view.height!==l.h) return invalid;
    if (!target.readTarget) return {pending:'missing D3D9 render target readback'};
    let job=l.readback;
    if (job && (job.src!==src || job.thread!==thread)) return invalid;
    if (!job) {
      if (target.lost()) return 0x88760868;
      job=l.readback={src,thread};
      job.ready=Promise.resolve(target.readTarget(view)).then(bytes=>{job.bytes=bytes;},
        error=>{job.error=error;}).finally(()=>{job.done=true;});
    }
    if (!job.done) return {pending:'io',ready:job.ready};
    l.readback=undefined;
    if (target.lost()) return 0x88760868;
    if (job.error) throw job.error;
    if (!(job.bytes instanceof Uint8Array) || job.bytes.length!==l.size) return invalid;
    row.bytes.set(job.bytes);
    return 0;
  }
  function evict() {
    for (const {copy} of resources.values()) copy?.evict();
    return 0;
  }
  return {create,createCube,createOffscreen,readTarget,copySurface,evict,bind,clearBindings,sample,bound:stage=>!!bindings[stage],renderView:ptr=>renderViews.get(ptr),
    hasTargets:()=>targets!==0 && [...resources.values()].some(r=>!r.pool && r.external),
    stats:()=>({live:resources.size,created,cpuBytes,uploads,uploadedBytes,targets,targetBytes})};
}
