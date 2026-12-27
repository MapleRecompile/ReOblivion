// Shared NiStream memory fixture. Intercept only the guest allocator.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';

const {instance:{exports:w}}=await WebAssembly.instantiate(
  await readFile(join(process.argv[2]??'build/post','oblivion.wasm')),{});
const {createRuntime}=await import('../../web/host/runtime.mjs');
const json=async file=>JSON.parse(await readFile(file));
const {layout}=await json('generated/post/initializers/initializers.json');
const imports=await json('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
export const rt=createRuntime(w,{layout,imports});
const v=new DataView(w.memory.buffer,w.guest(),w.capacity());
const bytes=new Uint8Array(v.buffer,v.byteOffset,v.byteLength);
const r=new Uint32Array(w.memory.buffer,w.regs(),8);
const get=p=>v.getUint32(p,true),put=(p,x)=>v.setUint32(p,x,true);
const obj=0x19000000,ctrl=obj+128,nif=ctrl+128,stream=nif+1024,src=stream+128,dest=src+2048;
export const allocations=[],releases=[];
function invoke(p,pc,...args) {
  return callGuest(p,pc,args,args.length);
}
export function cdecl(pc,...args) {
  return callGuest(0,pc,args,0);
}
export function cdeclWithTls(index,value,pc,...args) {
  return callGuest(0,pc,args,0,[index,value]);
}
function callGuest(p,pc,args,popped,tls) {
  w.enter(pc);
  // enter reinitializes the main thread's TEB.
  if (tls) assert.equal(rt.locals.call('TlsSetValue',tls,1).eax,1);
  const sp=r[4];
  r[1]=p;
  args.forEach((x,i)=>put(sp+4+i*4,x));
  let status=0;
  for (let i=0;i<5000 && !status;i++) {
    if (w.pc()===0x401ea0 || (w.pc()===0x401ec0 && releases.length)) {
      const allocate=w.pc()===0x401ea0;
      let addr=0;
      if (allocate) {
        assert.ok(allocations.length,'unexpected allocation from '+get(r[4]).toString(16));
        const [block,size]=allocations.shift();
        assert.equal(get(r[4]+4),size);
        addr=block;
        bytes.fill(0xcd,addr-4,addr+size+4);
      } else {
        assert.equal(get(r[4]+4),releases.shift(),'unexpected release');
      }
      const saved=r.slice();
      w.enter(get(r[4]));
      r.set(saved);
      r[4]+=4;
      r[0]=addr;
    }
    const step=rt.step(1);
    if (!step.handled && step.reason!=='budget') status=step.reason;
  }
  assert.deepEqual([status,r[4]],['returned',sp+4+popped*4],'stop '+w.pc().toString(16));
  return r[0];
}
const slot=(p,i,...args)=>invoke(p,get(get(p)+4*i),...args);
put(nif,0xa3c538);
put(nif+4,11);
put(nif+0xd8,0x14000005);
put(nif+0x21c,stream);
put(nif+0x220,stream);

export {w,r,v,bytes,get,put,obj,ctrl,nif,stream,src,dest,invoke,slot};
