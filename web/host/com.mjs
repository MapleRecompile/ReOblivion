import {coreCom} from '../../third_party/RecompCore/web/com.mjs';

const unknown='0000000000000000c000000000000046';
const baseMethods=[['QueryInterface',3],['AddRef',1],['Release',1]];

// Vtables live in the guest callback arena. Only the private stubs execute,
// using the driver's ordinary stdcall path, including nested callbacks.
export function guestCom(guest,layout) {
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const get=p=>view.getUint32(p,true), put=(p,x)=>view.setUint32(p,x,true);
  const {startVA,endVA}=layout.regions.callbacks;
  const base=Number(startVA), end=Number(endVA);
  if (!(base>=65536 && base%16===0 && base+65536<end && end<=guest.length))
    throw RangeError('COM guest arena');
  let table=base, next=base+65536, ready=false;
  // make() allocates 16-byte cells monotonically. Mirror the records only
  // for dispatch. Interface queries and refcounts still use coreCom.
  const receivers=[],receiverBase=next;
  const interfaces=Object.create(null), types=new Map(), slots=new Map();
  interfaces.IUnknown=[unknown,null];
  const span=(p,n,frame)=>Number.isInteger(p) && p>=65536 && n>=0 && p+n<=guest.length &&
    !(p<end && p+n>base) && !(frame && p<frame.end && p+n>frame.start);
  const guid=p=>span(p,16)?Array.from(guest.subarray(p,p+16),
    x=>x.toString(16).padStart(2,'0')).join(''):null;
  const core=coreCom({guest,put,interfaces,span:(p,n)=>p>=65536 && p+n<=guest.length});
  function ancestor(type,iid,parent='IUnknown') {
    if (ready || interfaces[type] || !interfaces[parent] || !/^[0-9a-f]{32}$/.test(iid))
      throw Error('invalid COM interface');
    interfaces[type]=[iid,parent];
  }
  function define(type,iid,spec,parent) {
    const methods=[...baseMethods,...spec];
    if (table+4*methods.length>base+65536) throw Error('invalid COM interface');
    ancestor(type,iid,parent);
    types.set(type,table);
    methods.forEach(([name,words],index)=>{
      if (!Number.isInteger(words) || words<1 || words>64) throw Error('invalid COM signature');
      slots.set(type+'#'+index+'.'+name,{type,index,name,words,ptr:table,vtable:types.get(type)});
      table+=4;
    });
  }
  function bind(imports) {
    const addresses=new Map(imports.filter(i=>i.dll===provider.dll).map(i=>[i.name,Number(i.stubVA)]));
    for (const [key,row] of slots) {
      const target=addresses.get(key);
      if (!target || target%16) throw Error('unbound COM slot '+key);
      put(row.ptr,target);
    }
    ready=true;
  }
  function make(type,run,dispose,owner=0,{separateCount=false}={}) {
    if (!ready || !types.has(type) || next+16>end) throw Error('invalid COM allocation');
    const identity=owner?core.objects.get(owner)?.identity:{ptr:next,views:new Map()};
    if (!identity || identity.views.has(interfaces[type][0])) throw Error('invalid COM view');
    const ptr=next;
    next+=16; // Never turn stale guest addresses into aliases of new receivers.
    put(ptr,types.get(type));
    core.register(ptr,type,run);
    identity.views.set(interfaces[type][0],ptr);
    const obj=core.objects.get(ptr);
    obj.identity=identity;
    const index=(ptr-receiverBase)>>>4;
    receivers[index]=obj;
    // Some clients release each interface to zero. Keep the aggregate
    // owner alive until the last independently counted view is released.
    if (separateCount) {
      identity.separate??=new Map();
      identity.separate.set(ptr,0);
    }
    obj.dispose=()=>{
      // Invalidate before dropping views. Their finalizers may reenter.
      receivers[index]=null;
      put(ptr,0);
      if (ptr===identity.ptr) {
        for (const view of identity.views.values()) if (view!==ptr) core.drop(view);
        identity.views.clear();
      }
      dispose?.();
    };
    return ptr;
  }
  function reference(identity,ptr,delta) {
    const counts=identity.separate;
    const separate=counts?.has(ptr);
    const n=separate?counts.get(ptr)+delta:0;
    if (n<0) throw Error('unbalanced COM view release');
    if (separate) counts.set(ptr,n);
    const total=delta>0?core.retain(identity.ptr):core.drop(identity.ptr);
    if (separate) return n;
    if (!counts) return total;
    let shared=total;
    for (const value of counts.values()) shared-=value;
    return shared;
  }
  function receiver(slot,ptr) {
    if (!Number.isInteger(ptr) || ptr<receiverBase || ptr>=next || ptr%16) return;
    const obj=receivers[(ptr-receiverBase)>>>4];
    if (obj && obj.type===slot.type && get(ptr)===slot.vtable) return obj;
  }
  function invoke(obj,slot,args,thread,frame,ptr) {
    return obj.run(slot.name,args,thread,frame,ptr)??{pending:'unimplemented COM method'};
  }
  const provider={dll:'@com',privateStubs:true,get dynamic(){return [...slots.keys()];},
    words:name=>slots.get(name)?.words,
    // The stub signature is fixed, but receiver identity and its guest
    // vtable must be checked anew, even when retrying a pending call.
    bindFrame(name) {
      const slot=slots.get(name);
      if (slot.index<3) return; // IUnknown uses its original argument layout.
      return (ptr,thread,frame,read)=>{
        const obj=receiver(slot,ptr);
        if (!obj) return {pending:'invalid COM receiver'};
        // The validated signature includes the receiver. Construct fresh
        // arrays at their final size for common draw and constant calls.
        const p=frame.start+8;
        // Three explicit arguments dominate the outdoor COM trace.
        if (slot.words===4) return invoke(obj,slot,[read(p),read(p+4),read(p+8)],thread,frame,ptr);
        let args;
        switch (slot.words) {
          case 1: args=[]; break;
          case 2: args=[read(p)]; break;
          case 3: args=[read(p),read(p+4)]; break;
          case 5: args=[read(p),read(p+4),read(p+8),read(p+12)]; break;
          // DrawIndexedPrimitive has six arguments after the receiver.
          case 7: args=[read(p),read(p+4),read(p+8),read(p+12),read(p+16),read(p+20)]; break;
          default:
            args=[];
            for (let i=p;i<frame.end;i+=4) args.push(read(i));
        }
        return invoke(obj,slot,args,thread,frame,ptr);
      };
    },
    call(name,args,thread,frame) {
      const slot=slots.get(name), [ptr,iid,out]=args, obj=receiver(slot,ptr);
      if (!obj) return {pending:'invalid COM receiver'};
      if (slot.index===0) {
        if (!span(out,4,frame)) return {eax:0x80004003};
        if (!span(iid,16,frame)) { put(out,0); return {eax:0x80004003}; }
        const view=obj.identity.views.get(guid(iid));
        if (view) {
          reference(obj.identity,view,1);
          put(out,view);
          return {eax:0};
        }
        return {eax:core.query(obj.identity.ptr,iid,out)};
      }
      if (slot.index===1) return {eax:reference(obj.identity,ptr,1)};
      if (slot.index===2) return {eax:reference(obj.identity,ptr,-1)};
      return invoke(obj,slot,args.slice(1),thread,frame,ptr);
    }};
  const apartments=new Map();
  const ole={dll:'ole32.dll',words:n=>n==='CoInitialize'?1:n==='CoUninitialize'?0:undefined,
    call(name,[reserved],thread) {
      const depth=apartments.get(thread)??0;
      if (name==='CoInitialize') {
        if (reserved) return 0x80070057;
        apartments.set(thread,depth+1);
        return depth?1:0;
      }
      if (!depth) return {pending:'unbalanced CoUninitialize'};
      if (depth===1) apartments.delete(thread);
      else apartments.set(thread,depth-1);
      return 0;
    }};
  return {ancestor,define,bind,make,query:core.query,retain:core.retain,drop:core.drop,provider,ole,apartments:()=>Object.fromEntries(apartments),span,guid,get,put,guest,view,
    stats:()=>Array.from(core.objects,([ptr,{type,identity}])=>({ptr,type,refs:core.objects.get(identity.ptr).refs}))};
}
