// Independent instances keep a missed fast path from contaminating the control.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {planeInputs,base,flag,accept,reject} from './plane_inputs.mjs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const offsets=[0,1,2,3];
function fixture() {
  const w=new WebAssembly.Instance(mod).exports,m=w.memory.buffer;
  const cpu=new Uint8Array(m,w.regs(),w.bytes()),r=new Uint32Array(m,w.regs(),16);
  const fields=new DataView(m,w.regs(),w.bytes()),g=new DataView(m,w.guest());
  const page=new Uint8Array(m,w.guest()+base,2048),dirty=new Uint32Array(m,w.dirty(),4);
  const init=planeInputs(w.reset,cpu,page,r,fields,g);
  function run(budget,trial) {
    const top=w.__stack_pointer.value;
    let left;
    try{left=w.probe(1,budget,trial);}
    catch(error){
      if(!(error instanceof WebAssembly.RuntimeError)) throw error;
      left=error.message;
      w.__stack_pointer.value=top;
    }
    return [left,w.last(),w.watch(),dirty.slice(),cpu.slice(),page.slice()];
  }
  return {init,run,r,w,mask:()=>g.getUint32(r[6]+140,true)};
}
const old=fixture(),fast=fixture();
let checks=0,hits=0,traps=0;
function compare(args,budget,eligible){
  old.init(args);fast.init(args);
  const a=old.run(budget,0),b=fast.run(budget,1),key=JSON.stringify({args,budget});
  assert.deepEqual(b,a,key);
  const trap=typeof a[0]==='string', complete=[accept,reject].includes(old.r[8]);
  assert.equal(fast.w.count(),+(!trap && complete && eligible),key);
  checks++;hits+=fast.w.count();traps+=+trap;
  return a[0];
}

// Full masks, arbitrary high bits, every budget boundary, all displacements.
for(let mask=0;mask<64;mask++) for(const mode of ['mixed','inside','clear']) {
  const offset=mask%4;
  for(let budget=0;budget<=33;budget++) compare({mask,mode,offset},budget,true);
  const cleared=mode==='clear'?63:mode==='inside'?0:21;
  assert.equal(fast.mask(),(flag|(mask&~cleared))>>>0);
  assert.equal(fast.r[8],accept);
}
for(const mode of ['outside','beyond']) for(let plane=0;plane<6;plane++){
  for(let budget=0;budget<=33;budget++) compare({plane,mode},budget,true);
  assert.equal(fast.r[8],reject);assert.equal(fast.r[1],plane);
}
for(const offset of offsets){
  compare({offset,mode:'cancel'},32,true);
  assert.equal(fast.mask(),flag);
  for(const bad of ['aliasPlane','aliasSphere','owner','sphere','plane','wrap','index','restart'])
    for(const budget of [1,2,9,32]) compare({offset,bad},budget,false);
  for(let start=1;start<6;start++) compare({start,offset},32,false);
  for(let watch=1;watch<16;watch++) compare({watch,offset},32,false);
  for(const top of [0,1,2,3,4,5,6,7]) for(const cw of [0x3f,0x13f,0x23f,0x33f,0xf7f])
    compare({top,cw,offset},32,!top && cw===0x23f);
  for(const radius of [-0,0,-2,1,Infinity,NaN]) compare({offset,radius},32,Number.isFinite(radius));
  for(const bad of ['special','coordinate','late']){
    for(const bits of [0,0x80000000,1,0x807fffff,0x7f7fffff,0x7f800000,0xff800000,0x7fa01234,0xffc12345])
      compare({offset,bad,bits},32,(bits&0x7f800000)!==0x7f800000);
  }
}
for(let seed=1;seed<=512;seed++) compare({seed,mask:seed%64,mode:'random',offset:seed%4},32,true);
console.log({checks,hits,traps});

if(process.argv[3]==='--bench'){
  const rounds=16384,median=a=>a.toSorted((x,y)=>x-y)[a.length>>1];
  for(const args of [{mask:0},{mask:21},{mode:'inside'},{mode:'clear'},{mode:'outside',plane:0},
                     {mode:'outside',plane:3},{cw:0x37f}]) {
    const times=[[],[]],delta=[];
    for(let i=-6;i<21;i++){
      for(const trial of [i&1,1-(i&1)]){
        fast.init(args);
        const before=performance.now();
        fast.w.probe(rounds,32,trial);
        const ns=(performance.now()-before)*1e6/rounds;
        assert.equal(fast.w.count(),trial&&!args.cw?rounds:0);
        if(i>=0) times[trial].push(ns);
      }
      if(i>=0) delta.push(times[0].at(-1)-times[1].at(-1));
    }
    console.log(JSON.stringify({args,oldNs:median(times[0]),newNs:median(times[1]),savedNs:median(delta),
      faster:delta.filter(v=>v>0).length}));
  }
}
