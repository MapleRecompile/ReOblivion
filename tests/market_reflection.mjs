// Compare the reflection visitor with the original TES4 blocks up to the
// visible callback or return to the parent. Use an isolated guest instance.
import assert from 'node:assert/strict';
import {load} from '../tools/perf/trial_wasm.mjs';
import {prisonQueries} from '../web/host/prison_queries.mjs';

const {w}=await load(process.argv[2]??'build/release');
const mem=new Uint32Array(w.memory.buffer,w.guest(),0x10000000);
const bytes=new Uint8Array(mem.buffer,mem.byteOffset,mem.byteLength);
const f=new Float32Array(mem.buffer,mem.byteOffset,mem.length);
const r=new Uint32Array(mem.buffer,w.regs(),9);
const get=p=>mem[p/4],put=(p,n)=>mem[p/4]=n;
const {cull}=prisonQueries({mem,get,valid:(p,n)=>p>=65536&&!(p%4)&&p+n<=bytes.length});
const sp=0x9001000,owner=sp+256,parent=sp+512,obj=sp+2048,list=sp+3072,entry=list+256,ref=entry+256,base=ref+512;
const table=0x9fb0b8;
let count=0,shows=0;
// -1 has no extra data. Other values select the five jump targets.
for (const kind of [-1,0,1,2,3,4]) for(const flag of [0,1]) for(const bypass of [0,1])
for(const x of [-2,-1,0,1,2]) for(const z of [-2,-1,-0.999,0,1,2]) for(const mask of [1,3,63]){
  w.enter(0x494220);
  put(owner,table);put(owner+140,mask);
  put(parent+516,list);put(parent+520,1<<16);put(list,obj);
  put(sp,0x701383);put(sp+4,obj);
  r.set([obj,owner,table,owner,sp,123,0,parent,0x494220]);
  put(obj+20,kind<0?0:1);put(obj+16,list+4);put(list+4,entry);
  put(entry,entry+32);put(entry+36,0x4aa3b0);put(entry+12,ref);put(ref,ref+32);
  put(ref+32+0x170,0x7ff0e0);put(ref+28,base);put(base+4,18);
  bytes[0x494318]=Math.max(kind,0);
  if (kind>=0) put(0x494304+4*kind,[0x49429b,0x4942ab,0x4942bb,0x4942cb,0x4942d4][kind]);
  for(const p of [0xad9840,0xad9798,0xad9828,0xad9814])bytes[p]=flag;
  bytes[0xad9774]=bypass;
  f.set([1,0,0,0,0,1,0,0],owner/4+11);
  f.set([0,0,1,0],owner/4+36);f.set([x,0,z,1],obj/4+66);
  const cpu=r.slice();
  for(let i=0;i<128 && r[8]!==0x708964 && r[8]!==0x701383;i++)w.run(1);
  assert.ok([0x708964,0x701383].includes(r[8]),r[8].toString(16));
  const result=get(owner+140),stack=mem.slice(r[4]/4,sp/4);
  put(owner+140,mask);mem.fill(0,sp/4-10,sp/4);
  assert.ok(cull(cpu,true));
  assert.equal(cpu[8],r[8],JSON.stringify({kind,flag,bypass,x,z,mask}));
  assert.equal(get(owner+140),result);
  assert.deepEqual(cpu.slice(3),r.slice(3));
  if(cpu[8]===0x708964){assert.deepEqual(mem.slice(cpu[4]/4,sp/4),stack);shows++;}
  count++;
}
console.log({count,shows});
