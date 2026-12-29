import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const base=0x20000;
function fixture(trial) {
  const w=new WebAssembly.Instance(mod).exports,m=w.memory.buffer;
  const cpu=new Uint8Array(m,w.regs(),w.bytes()),r=new Uint32Array(m,w.regs(),16);
  const f=new DataView(m,w.regs(),w.bytes()),g=new DataView(m,w.guest());
  const page=new Uint8Array(m,w.guest()+base,2048),dirty=new Uint32Array(m,w.dirty(),4);
  function init({offset=0,top=0,cw=0x23f,watch=0,alias=0,bits,seed=7,df=0,small=-1}={}) {
    w.reset(watch);cpu.fill(0x5a);page.fill(0x9b);
    const sp=base+1024+offset,p=alias===1?sp-128:base+128+offset,q=alias===2?sp-112:base+384+offset;
    const dst=[base+640+offset,p,q,p+3,q-1,sp-104,sp][alias];
    r.set([0x531b4321,p,0,0xabcdef,sp,0x12345678,0x31415926,0x12345,0x532410]); r[15]=df;
    f.setUint32(208,top,true);f.setUint16(212,cw,true);
    f.setUint16(214,0xfd2a,true);f.setUint16(216,0x95aa,true);
    for(const address of [p,q]) for(let i=0;i<13;i++) {
      seed=(Math.imul(seed,1664525)+1013904223)>>>0;
      g.setFloat32(address+i*4,(seed|0)*2**(-31+(seed%58)-29),true);
    }
    // Opposite large products cancel exactly. A tiny third product
    // disappears if added to either one before cancellation.
    if(small>=0) for(let i=0;i<3;i++) {
      const a=i===small?2**-15:2**25;
      const b=i===small?a:(i===(small+1)%3?a:-a);
      for(let j=0;j<3;j++) {
        g.setFloat32(p+4*(j*3+i),a,true);
        g.setFloat32(q+4*(i*3+j),b,true);
      }
      g.setFloat32(q+4*(9+i),b,true);
    }
    if(bits!==undefined) g.setUint32(p,bits,true);
    g.setUint32(sp,0x700be7,true);g.setUint32(sp+4,dst,true);g.setUint32(sp+8,q,true);
  }
  function check(budget) {
    const left=w.probe(1,budget,trial);
    return [left,w.last(),w.watch(),dirty.slice(),cpu.slice(),page.slice()];
  }
  return {init,check,w,r};
}
const engines=[0,1].map(fixture);
let checks=0,hits=0;
function compare(input,expect) {
  for(const budget of [0,1,2,3,4,5,6,0xffffffff]) {
    const [old,fast]=engines.map(e=>{e.init(input);return e.check(budget);});
    for(let j=0;j<old.length;j++) {
      const k=typeof old[j]==='number'?-1:old[j].findIndex((v,k)=>v!==fast[j][k]);
      if(k!==-1) throw Error(JSON.stringify({input,budget,j,k,old:old[j][k],fast:fast[j][k]}));
      assert.deepEqual(fast[j],old[j],JSON.stringify({input,budget,j}));
    }
    assert.equal(engines[1].w.count(),+(expect&&budget>=5));
    hits+=engines[1].w.count();checks++;
  }
}
for(let seed=0;seed<512;seed++) compare({seed,offset:seed%8,alias:[0,3,4][seed%3]},true);
for(let small=0;small<3;small++)for(const offset of [0,1,15,255])
  compare({small,offset},true);
for(let alias=0;alias<7;alias++)compare({alias},[0,3,4].includes(alias));
for(let top=1;top<8;top++)compare({top},false);
for(const cw of [0x37f,0x33f,0x27f])compare({cw},true);
for(const cw of [0x13f,0x3f,0x63f,0xa3f,0xe3f])compare({cw},false);
for(const bits of [0,0x80000000,1,0x807fffff,0x4e7fffff,0x4e800000,0x7fc12345,0x7f800001,0xff800000])
  compare({bits},(bits&0x7fffffff)<0x4e800000);
for(let watch=1;watch<16;watch++)compare({watch},false);
compare({df:1},false);
console.log({checks,hits});
if(process.argv.includes('--bench')) {
  for(let i=0;i<2;i++) {
    const times=[[],[]],n=20000;
    for(let k=0;k<25;k++) for(let j=0;j<2;j++) {
      const t=(k+j+i)%2,e=engines[t];
      e.init({seed:k});
      const start=performance.now();
      e.w.probe(n,5,t);
      const ns=(performance.now()-start)*1e6/n;
      assert.equal(e.r[8],0x700be7);
      assert.equal(e.w.count(),n*t);
      if(k>=10)times[t].push(ns);
    }
    console.log({medianNs:times.map(a=>a.sort((a,b)=>a-b)[7])});
  }
}
