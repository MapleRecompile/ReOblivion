// Exercise the original linked list and both CRT getters, including
// every single-block yield, on two instances of the paired module.
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
import {createRuntime} from '../../web/host/runtime.mjs';

const [folder,control]=process.argv.slice(2);
async function load(directory) {
  const raw=await readFile(join(directory,'oblivion.wasm'));
  const report=JSON.parse(await readFile(join(directory,'objects.json')));
  assert.equal(createHash('sha256').update(raw).digest('hex'),report.wasm.sha256);
  return WebAssembly.compile(raw);
}
const module=await load(folder),baseline=control?await load(control):module;
const {layout}=JSON.parse(await readFile('generated/post/initializers/initializers.json'));
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const base=0x19000000,sp=base+0xf00,tebValue=base+0x400;
async function setup(trial) {
  const w=(await WebAssembly.instantiate(trial?module:baseline)).exports;
  const driver={...w,run:trial||control?w.run:w.run_prefix};
  const rt=createRuntime(driver,{layout,imports,clock:{now:()=>5}});
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const put=(p,v)=>rt.view.setUint32(p,v,true),get=p=>rt.view.getUint32(p,true);
  const sentinel=get(regs[4]);
  const bytes=rt.guest.subarray(base,base+4096);
  function invoke(name,...args) {
    regs[4]=sp;
    regs[8]=Number(imports.find(row=>row.name===name).stubVA);
    put(sp,0x968040);
    args.forEach((arg,i)=>put(sp+4*(i+1),arg));
    assert.equal(rt.step().symbol,'kernel32.dll!'+name);
    return regs[0];
  }
  const slot=invoke('TlsAlloc');
  assert.equal(invoke('TlsSetValue',slot,tebValue),1);
  invoke('SetLastError',0x7ff080ff);
  put(0xad3c4c,slot);
  put(0xb54658,get(0x9eb1e0));
  put(0xb54a84,base+0x500);
  put(0xad382c,base+0x600);
  function reset(names) {
    bytes.fill(0);
    put(tebValue+0x60,get(0xb54a84));
    put(tebValue+0x64,get(0xad382c));
    regs.fill(0);
    regs[4]=sp;
    regs[5]=names.length?base:0;
    regs[8]=0x523fc4;
    put(sp,0x12345678);
    put(sp+4,sentinel);
    names.forEach((name,i)=>{
      const node=base+i*8,item=base+0x100+i*64,text=base+0x800+i*64;
      put(node,item);
      put(node+4,i+1<names.length?node+8:0);
      put(item+0x1c,name===null?0:text);
      if (name) rt.guest.set(Buffer.from(name),text);
    });
  }
  return {cpu,bytes,reset,step:n=>rt.step(n),calls:()=>rt.stats().calls,
    error:()=>get(rt.locals.teb(1)+0x34),list:n=>Array.from({length:n},(_,i)=>get(base+8*i)),
    site:()=>[w.last(),w.flags(),w.stop_reason()]};
}
const a=await setup(false),b=await setup(true);
let steps=0,comparisons=0;
const cases=[[],['one'],['a','b'],['z','a'],['z','A','a','abc','ab'],['tt','tt',null,'t']];
for (const names of cases) for (const budget of [1,2,3,5,8,13,65536]) {
  a.reset(names);b.reset(names);
  for (let i=0;;i++) {
    assert.ok(i<5000);
    const expected=a.step(budget);
    assert.deepEqual(b.step(budget),expected);
    assert.deepEqual(b.cpu,a.cpu);
    assert.deepEqual(b.bytes,a.bytes);
    assert.deepEqual(b.site(),a.site());
    assert.equal(b.error(),a.error());
    steps++;
    if (expected.reason==='returned') break;
    assert.ok(expected.handled || expected.reason==='budget',JSON.stringify(expected));
  }
  const ordered=names.map((v,i)=>({key:(v??'').toLowerCase(),ptr:base+0x100+i*64}))
    .sort((x,y)=>x.key<y.key?-1:x.key>y.key?1:0);
  assert.deepEqual(a.list(names.length),ordered.map(item=>item.ptr));
  assert.equal(a.error(),0x7ff080ff);
  comparisons+=Math.max(0,names.length-1)**2;
  assert.deepEqual(a.calls(),b.calls());
  assert.equal(a.calls()['kernel32.dll!TlsGetValue']??0,comparisons*2);
}
console.log(JSON.stringify({steps,comparisons,cases:cases.length*7}));
