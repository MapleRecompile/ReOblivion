// A synchronous host call may yield stdcall callbacks. Return to the normal
// budgeted driver for every one so imports, I/O and nested calls can suspend.
export function callbackStack(w,guest,teb,thread=1) {
  const state=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(state.buffer,state.byteOffset,9);
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const get=p=>view.getUint32(p,true), put=(p,v)=>view.setUint32(p,v,true);
  const top=get(teb+4), bottom=get(teb+8), sentinel=get(regs[4]);
  if (sentinel!==0x20000 || bottom>=top || top>guest.length || bottom<65536)
    throw Error('unexpected callback stack layout');
  const frames=[];
  function advance(frame,reply) {
    const {sequence,site,pc,esp,next,cleanup,symbol}=frame;
    const {value,done}=sequence.next(reply);
    if (done) {
      if (!Number.isInteger(value) || value<0 || value>0xffffffff) throw Error('callback result');
      regs[0]=value;
      regs[4]=esp+cleanup;
      regs[8]=next;
      return {handled:true,site,pc,esp,symbol,next,eax:value};
    }
    const {target,args,data}=value;
    if (!Number.isInteger(target) || target<0x401000 || target>=0x9eb000 ||
        !Array.isArray(args) || args.length>32 ||
        (data!==undefined && (!(data instanceof Uint8Array) || data.length>4096)))
      throw Error('invalid guest callback');
    const bytes=data?.length??0;
    const dataPtr=esp-((bytes+3)&~3), sp=dataPtr-4*(1+args.length);
    if (sp<bottom || esp+cleanup>top) throw RangeError('callback stack limit');
    const words=args.map(x=>x===null && bytes?dataPtr:x);
    if (!words.every(x=>Number.isInteger(x) && x>=0 && x<=0xffffffff))
      throw RangeError('callback argument');
    frames.push({frame,bytes,dataPtr});
    if (data) guest.set(data,dataPtr);
    put(sp,sentinel);
    words.forEach((n,i)=>put(sp+4+4*i,n));
    regs[4]=sp;
    regs[8]=target;
    return {handled:true,site,pc,esp,symbol,next:target,callback:true,args:words,depth:frames.length};
  }
  function start(event) {
    if (frames.length>=16 || event.thread!==thread || event.esp!==regs[4] || event.pc!==regs[8])
      throw Error('callback nesting or thread mismatch');
    return advance({...event,state:state.slice(),seh:get(teb),
      caller:guest.slice(event.esp,event.esp+event.cleanup)});
  }
  function resume() {
    const {frame,dataPtr,bytes}=frames.at(-1);
    const saved=new Uint32Array(frame.state.buffer,0,9);
    if (regs[8]!==sentinel || regs[4]!==dataPtr || frame.seh!==get(teb) ||
        [3,5,6,7].some(i=>saved[i]!==regs[i]) || (w.flags()&0x400) ||
        !frame.caller.every((v,i)=>guest[frame.esp+i]===v))
      throw Error('stdcall callback corrupted caller');
    const result={eax:regs[0],data:guest.slice(dataPtr,dataPtr+bytes)};
    frames.pop();
    state.set(frame.state);
    return advance(frame,result);
  }
  return {start,resume,depth:()=>frames.length};
}
