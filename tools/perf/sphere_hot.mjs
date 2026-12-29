import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const base=0x20000;
function fixture(trial) {
  const w=new WebAssembly.Instance(mod).exports,m=w.memory.buffer;
  const cpu=new Uint8Array(m,w.regs(),w.bytes()),r=new Uint32Array(m,w.regs(),16);
  const f=new DataView(m,w.regs(),w.bytes()),g=new DataView(m,w.guest());
  const page=new Uint8Array(m,w.guest()+base,2048),dirty=new Uint32Array(m,w.dirty(),4);
  function init({offset=0,top=0,cw=0x23f,x=1,radius=8,watch=0,alias=0,bits=0}={}) {
    w.reset(watch);cpu.fill(0x5a);page.fill(0x9b);
    const sp=base+1024+offset,p=alias===1?sp-16:base+offset,q=alias===2?sp-24:base+256+offset;
    r.set([0x531b4321,p,0,0,sp,0,0x12345678,0,0x749d40]);
    f.setUint32(208,top,true);f.setUint16(212,cw,true);
    f.setUint16(214,0xfd2a,true);f.setUint16(216,0x95aa,true);
    for(const [address,values] of [[p,[x,2,3,radius]],[q,[0,1,4,2]]])
      values.forEach((v,i)=>g.setFloat32(address+i*4,v,true));
    if(bits) g.setUint32(p,bits,true);
    g.setUint32(sp,0x700be7,true);g.setUint32(sp+4,q,true);
  }
  function check(budget) {
    const left=w.probe(1,budget,trial);
    return [left,w.last(),w.watch(),dirty.slice(),cpu.slice(),page.slice()];
  }
  return {init,check,w,r};
}
const engines=[0,1,2].map(fixture);
let checks=0,hits=0;
function compare(input) {
  for(let budget=0;budget<=4;budget++) {
    const [old,dot,fast]=engines.map(e=>{e.init(input);return e.check(budget);});
    assert.deepEqual(fast,old,JSON.stringify({input,budget}));
    assert.deepEqual(dot,old);
    assert.equal(engines[2].w.count(),+(budget>0&&!input.watch));
    checks++;hits+=engines[2].w.count();
  }
}
for(let top=0;top<8;top++) for(const cw of [0x3f,0x23f,0x63f,0xa3f,0xe3f])
  for(const x of [0,1,-0,1e20,2**-149,2**-25,Infinity,-Infinity,NaN])
    for(const radius of [1,8,Math.PI,NaN]) compare({x,radius,cw,top,offset:top%4});
for(const bits of [0x7f800001,0x7fc12345,0xff800001,0xffc12345,0x7f7fffff])
  for(const alias of [0,1,2]) compare({bits,alias});
for(let watch=1;watch<16;watch++) compare({watch});
console.log({checks,hits});
if(process.argv.includes('--bench')) {
  for(let k=0;k<12;k++) engines.forEach((e,i)=>{
    e.init({x:k%2?1:20});
    e.w.probe(60000,3,i);
  });
  for(const x of [1,20,1,20]) {
    const times=[[],[],[]],n=40000;
    for(let k=0;k<21;k++) for(let j=0;j<3;j++) {
      const trial=(k+j)%3,e=engines[trial];
      e.init({x});
      const start=performance.now();
      e.w.probe(n,3,trial);
      const ns=(performance.now()-start)*1e6/n;
      assert.equal(e.r[8],x===1?0x700be7:0x749dd6);
      if(k>=6) times[trial].push(ns);
    }
    console.log({x,medianNs:times.map(a=>a.sort((a,b)=>a-b)[7])});
  }
}
