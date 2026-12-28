// Compare two D3DX hosts on one compiled guest and actual import stub.
// Keep the dispatcher and guest memory identical on both sides.
import {readFile} from 'node:fs/promises';
import {resolve} from 'node:path';
import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
import {startupHost} from '../../web/host/startup.mjs';

const [build='build/post',base='.',candidate='.']=process.argv.slice(2);
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const slot=imports.find(i=>i.name==='D3DXMatrixMultiply');
const pc=Number(slot.stubVA),ret=0x6d22f1;
const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(resolve(build,'oblivion.wasm')),{});
const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
const view=new DataView(guest.buffer,guest.byteOffset,guest.byteLength);
const cpu=new Uint32Array(w.memory.buffer,w.regs(),9);
w.enter(ret);
const sp=cpu[4]-16,a=0x19000007,b=0x19000080,out=0x19000200;
for (let i=0;i<16;i++) {
  view.setFloat32(a+4*i,Math.cos(i),true);
  view.setFloat32(b+4*i,Math.sin(3*i),true);
}
[ret,out,a,b].forEach((v,i)=>view.setUint32(sp+4*i,v,true));
async function setup(dir) {
  const {d3dx}=await import(pathToFileURL(resolve(dir,'web/host/d3dx.mjs')));
  return startupHost(w,imports,{services:[d3dx(guest)]});
}

const hosts=[await setup(base),await setup(candidate)],times=[[],[]];
const calls=100000,rounds=17;
for (let r=-3;r<rounds;r++) {
  let reference;
  for (const k of r%2?[1,0]:[0,1]) {
    const host=hosts[k];
    guest.fill(0,out,out+64);
    const start=performance.now();
    for (let i=0;i<calls;i++) {
      view.setFloat32(a,i,true);
      cpu[4]=sp;
      cpu[8]=pc;
      if (w.run(1)!==2) throw Error('expected D3DX import');
      const event=host.handle();
      if (!event.handled || event.eax!==out || cpu[0]!==out || cpu[8]!==ret || cpu[4]!==sp+16)
        throw Error('unexpected D3DX return');
    }
    const ms=performance.now()-start;
    if (r>=0) times[k].push(ms);
    const result=guest.slice(out,out+64);
    if (reference) assert.deepEqual(reference,result);
    else reference=result;
  }
}
for (const host of hosts)
  assert.equal(host.completed().get(slot.dll+'!'+slot.name),calls*(rounds+3));
const medianMs=times.map(values=>values.sort((a,b)=>a-b)[rounds>>1]);
console.log(JSON.stringify({calls,rounds,medianMs}));
