import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

function load(path) {
  const w=new WebAssembly.Instance(new WebAssembly.Module(readFileSync(path))).exports;
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.bytes());
  const regs=new DataView(w.memory.buffer,w.regs(),w.bytes());
  const guest=new DataView(w.memory.buffer,w.guest());
  function init(top,cw,a,b,c,offset,fault) {
    cpu.fill((top*17+cw)&255);
    regs.setUint32(208,top,true);
    regs.setUint16(212,cw,true);
    w.shift(fault===6?8:0);
    const ecx={1:0x7fff0000,3:0xa60f94-0x114,4:(12<<20)-0x118,5:0xffff};
    regs.setUint32(4,ecx[fault]??0x20000+offset,true);
    regs.setUint32(24,fault===2?0x7fff0000:0x30000+offset,true);
    guest.setUint32(0xa60f94,a,true);
    guest.setUint32(0x20114+offset,b,true);
    guest.setUint32(0x30114+offset,c,true);
  }
  function one(n,budget) {
    let error;
    try {w.probe(n,budget);} catch(e) {
      if (!(e instanceof WebAssembly.RuntimeError)) throw e;
      error=e.message;
    }
    return [error,w.last(),cpu.slice()];
  }
  return {init,one,probe:w.probe};
}
const [base,trial,both]=process.argv.slice(2).map(load);
const words=[0,0x80000000,1,0x807fffff,0x3f800000,0xbf800000,0x7f800000,0xff800000,
  0x7fc01234,0xffa04321,0x7f800001,0x7f7fffff];
function diff(args,n,budget) {
  base.init(...args);
  const ref=base.one(n,budget);
  for(const candidate of [trial,both]) {
    candidate.init(...args);
    assert.deepEqual(candidate.one(n,budget),ref);
  }
  return ref;
}
let checks=0,traps=0,second=0;
for(let top=0;top<8;++top) for(let mode=0;mode<16;++mode)
  for(const budget of [0,1,2]) for(const [i,a] of words.entries()) for(const [j,b] of words.entries()) {
    const modeFault=(i+j+mode)%17;
    const fault=modeFault<=2?modeFault:0;
    const [error,last]=diff([top,63|(mode<<8),a,b,words[(i+j)%words.length],j%4,fault],1,budget);
    checks++;
    if(error) traps++;
    else if(last===0x700ba2) second++;
  }
assert.deepEqual([checks,traps,second],[55296,3200,15000]);
for(const fault of [3,4,5,6]) for(let top=0;top<8;top++)
  diff([top,0x37f,0,0x3f800000,0x80000000,0,fault],1,2);
console.log({checks,traps,second,extra:32});
const median=rows=>rows.toSorted((a,b)=>a-b)[Math.floor(rows.length/2)];
for(const [version,candidate] of Object.entries({trial,both})) for(const b of [0,0x3f800000]) {
  const args=[0,0x37f,0,b,0x3f800000,0,0],n=200000;
  function batch(mod) {
    mod.init(...args);
    const t=performance.now();
    mod.probe(n,2);
    return (performance.now()-t)*1e6/n;
  }
  const [error,last]=diff(args,n,2);
  assert.equal(error,undefined);
  assert.equal(last,b?0x700ba2:0x700b8d);
  const stats=[];
  for(let i=0;i<17;++i) {
    const order=i%2?[candidate,base,base,candidate]:[base,candidate,candidate,base];
    const [x,y,z,q]=order.map(batch);
    if(i>=4) stats.push(i%2?[(y+z)/2,(x+q)/2]:[(x+q)/2,(y+z)/2]);
  }
  console.log({version,b,baseNs:median(stats.map(x=>x[0])),trialNs:median(stats.map(x=>x[1])),
    ratio:median(stats.map(([base,trial])=>trial/base)),wins:stats.filter(([x,y])=>x>y).length});
}
