import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const [path,stateArg]=process.argv.slice(2);
const states=JSON.parse(stateArg);
const {instance:{exports:w}}=await WebAssembly.instantiate(readFileSync(path));
const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.bytes());
const regs=new DataView(cpu.buffer,cpu.byteOffset,cpu.length);
const memory=new DataView(w.memory.buffer,w.guest());
const dirty=new Uint8Array(w.memory.buffer,w.dirty(),16);
const scratch=new Uint8Array(w.memory.buffer,w.guest()+0x10000,0x1000);
const special=[0,0x80000000,1,0x807fffff,0x3f800000,0xbf800000,0x7f800000,0xff800000,
  0x7fc01234,0xffa04321,0x7f800001,0x7f7fffff];
const put=(addr,x)=>memory.setUint32(addr,x,true);
function init(state,control,i,off,mask,overlap,trap) {
  const sp=0x10100+off,m=0x10200+off,v=0x10300+off,out=0x10400+off;
  cpu.fill((i*31+state+15)&255);
  scratch.fill(0);
  w.arm(mask);
  regs.setUint32(208,state,true);
  regs.setUint16(212,control,true);
  const bad=0x7fff0000;
  const r=(k,x)=>regs.setUint32(4*k,x,true);
  r(1,trap===1?bad:m);
  r(3,m-0x108);
  r(4,trap===2?bad:sp);
  r(7,trap===1?bad:v+4);
  put(sp,0x405000);
  put(sp+4,trap===3?bad:[out,m,v,sp,m+1][overlap]);
  put(sp+8,trap===4?bad:v);
  put(sp+12,trap===5?bad:m);
  for(const addr of [v,m,out]) for(let j=0;j<9;j++) {
    const x=i<0?0x3f900000+j*42421:special[(j+i)%special.length];
    put(addr+4*j,x);
  }
}
function check(run,top,cw,args,n=1) {
  function take(mode) {
    init(...args);
    let status=0,hits=0;
    try {hits=run(n,mode);} catch(e) {
      if (!(e instanceof WebAssembly.RuntimeError)) throw e;
      status=e.message;
    }
    return {hits,status,state:[cpu.slice(),scratch.slice(),dirty.slice()]};
  }
  const ref=take(0),test=take(1);
  assert.equal(test.status,ref.status);
  assert.deepEqual(test.state,ref.state);
  if(args[4] || args[0]!==top || args[1]!==cw || test.status) assert.equal(test.hits,0);
  if(!args[4] && !args[6] && args[0]===top && args[1]===cw) assert.equal(test.hits,n);
  return [test.hits,Number(!!test.status)];
}
const median=rows=>rows.toSorted((a,b)=>a-b)[Math.floor(rows.length/2)];
for(const [name,run] of Object.entries(w)) {
  if (!name.startsWith('run_')) continue;
  const [top,cw]=states[Number.parseInt(name.slice(4),16)];
  let checks=0,hits=0,traps=0;
  function verify(...args) {
    const [ok,fault]=check(run,top,cw,args);
    checks++;hits+=ok;traps+=fault;
  }
  for(let i=0;i<12;i++) for(let off=0;off<4;off++) for(let overlap=0;overlap<5;overlap++) {
    verify(top,cw,i,off,0,overlap,0);
    verify(top,cw,i,off,1+(i%7),overlap,0);
    verify(top,cw,i,off,8,overlap,0);
    verify(top,cw,i,off,0,overlap,1+(i%5));
    verify(i%8,cw^0x400,i,off,0,overlap,0);
    verify((top+1)%8,cw,i,off,0,overlap,0);
  }
  assert.ok(hits>=240 && traps);
  for(let i=0;i<16;i++) for(let state=0;state<8;state++) {
    verify(state,63|(i<<8),-1,i%4,0,i%5,0);
  }
  function measure(state) {
    const args=[state,cw,-1,0,0,0,0],n=50000;
    const expected=state===top?n:0;
    assert.deepEqual(check(run,top,cw,args,n),[expected,0]);
    function batch(mode) {
      init(...args);
      const start=performance.now();
      const h=run(n,mode);
      const ns=(performance.now()-start)*1e6/n;
      assert.equal(h,expected*mode);
      return ns;
    }
    const stats=[];
    for(let i=0;i<19;i++) {
      const [a,b,c,d]=(i%2?[1,0,0,1]:[0,1,1,0]).map(batch);
      if(i>=6) stats.push(i%2?[(b+c)/2,(a+d)/2]:[(a+d)/2,(b+c)/2]);
    }
    return {baseNs:median(stats.map(v=>v[0])),trialNs:median(stats.map(v=>v[1])),
      ratio:median(stats.map(([x,y])=>y/x)),wins:stats.filter(([x,y])=>y<x).length};
  }
  console.log(JSON.stringify({name,top,cw,checks,hits,traps,match:measure(top),miss:measure((top+1)%8)}));
}
