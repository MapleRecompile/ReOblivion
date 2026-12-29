import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const constants=0x933a4e,refs=0x93446f,word=0x85d360;
const base=0x20000,limit=12<<20,globalFlag=0xb4f535;

function make(){
  const w=new WebAssembly.Instance(mod).exports,m=w.memory.buffer;
  const cpu=new Uint8Array(m,w.regs(),w.bytes()),r=new Uint32Array(m,w.regs(),16);
  const guest=new DataView(m,w.guest()),dirty=new Uint32Array(m,w.dirty(),4);
  const put=(p,v)=>guest.setUint32(p,v,true);
  const page=(p,n)=>new Uint8Array(m,w.guest()+p,n);
  const pages=[page(base-128,4096+128),page(globalFlag-16,32),page(limit-128,128),page(0xff80,256)];
  function init({pc=constants,bad='',offset=0,kind=1,watch=0}={}){
    w.reset(watch);cpu.fill(0x5a);pages.forEach(v=>v.fill(0xc7));
    const a=base+offset,sp=a+2048,ctx=a+128,dev=a+256,vt=a+320;
    r.set([a,0xaa55ffff,0x89111111,0x4,sp,ctx,ctx,5,pc,1,0,1,0,1,1,1]);
    put(ctx+0x28,dev);put(dev,vt);
    put(vt+0x178,0xce0000);put(vt+0x1b4,0xce0010);
    guest.setUint8(a+8,0x80);
    put(a+0x1c,9);put(a+0x14,0x1fffffff);put(a+0x18,kind);
    put(a+0x20,3);put(a+0x30,a+0x300);
    put(sp+0x14,base+6);guest.setUint8(ctx+8,0);
    guest.setUint8(globalFlag,0);guest.setUint16(ctx+4,0x191,true);
    if(bad==='disabled') guest.setUint8(a+8,0);
    if(bad==='minus') put(a+0x1c,-1);
    if(bad==='other') put(a+0x14,0x20000000);
    if(bad==='zero') put(a+0x14,0);
    if(bad==='late') put(a+0x14,0xf0000000);
    if(bad==='invalid') r[0]=0x50000000;
    if(bad==='stack') r[4]=0x50000000;
    if(bad==='device') put(ctx+0x28,0x50000000);
    if(bad==='target') put(dev,0x50000000);
    if(bad==='redirect') put(vt+(kind===1?0x178:0x1b4),0xdeadbeef);
    if(bad==='overlap'){
      const alias=a+0x14+offset;
      r[4]=alias-0x40;
      put(a+0x1c,0x10000000);
    }
    if(bad==='kindAlias'){r[4]=a+0x18-0x40;put(a+0x1c,kind);}
    if(bad==='near'){
      r[0]=limit-32;
      page(r[0],32).set(page(a,32));
    }
    if(bad==='low'){
      r[0]=0xfff7;
      page(r[0],32).set(page(a,32));
    }
    if(bad==='busy') guest.setUint8(ctx+8,1);
    if(bad==='later') r[7]=r[0]+1;
    if(bad==='esi') r[6]=0x50000000;
    if(bad==='ebp') r[5]=0x50000000;
    if(bad==='abs') guest.setUint8(globalFlag,255);
    if(bad==='early') guest.setUint16(ctx+4,0x18f,true);
  }
  function run(budget,trial){
    const top=w.__stack_pointer.value;
    let status;
    try{status=w.probe(1,budget,trial);}
    catch(err){
      if(!(err instanceof WebAssembly.RuntimeError)) throw err;
      status=err.message;
      w.__stack_pointer.value=top;
    }
    return [status,w.last(),w.watch(),dirty.slice(),cpu.slice(),...pages.map(p=>p.slice())];
  }
  const frame=()=>Array.from({length:5},(_,i)=>guest.getUint32(r[4]+4*i,true));
  return {init,run,frame,w,r};
}

const old=make(),fast=make();
let checks=0,traps=0,hits=0;
function compare(args,budget,hit){
  old.init(args);fast.init(args);
  const before=old.run(budget,0),after=fast.run(budget,1),key=JSON.stringify({args,budget});
  assert.deepEqual(after,before,key);
  assert.equal(fast.w.count(),+hit,key);
  if(typeof after[0]==='string') traps++;
  checks++;hits+=+hit;
}

for(const offset of [0,1,2,3]){
  for(const kind of [1,2,0,0x80000000]){
    for(const bad of ['','disabled','minus','other','zero','late','invalid','stack','device','target',
                      'redirect','overlap','kindAlias','near','low']){
      // The object at the arena edge only contains the predicate fields.
      const end=bad==='near'?5:8;
      for(let n=0;n<=end;n++){
        compare({offset,kind,bad},n,n>=5&&['','device','target','redirect','near'].includes(bad));
        if(!bad&&kind>=1&&kind<=2&&n===5+kind){
          const a=base+offset;
          assert.deepEqual(fast.frame(),[kind===1?0x933ae5:0x933b19,a+256,9,a+0x300,3]);
          assert.equal(fast.r[8],kind===1?0xce0000:0xce0010);
        }
      }
    }
    for(let watch=1;watch<16;watch++) compare({kind,offset,watch},8,false);
  }
  for(const [pc,failures] of [[refs,['busy','later','esi','stack']],[word,['abs','early','ebp']]]){
    for(const bad of ['',...failures]) for(let n=0;n<=4;n++)
      compare({pc,bad,offset},n,n>=3&&!bad);
    for(let watch=1;watch<16;watch++) compare({pc,watch,offset},3,false);
  }
}
console.log({checks,traps,hits});

if(process.argv[3]==='--bench'){
  const rounds=32768,median=values=>values.sort((a,b)=>a-b)[values.length>>1];
  for(const args of [{kind:1},{kind:2},{bad:'disabled'},{bad:'other'},{pc:refs},{pc:word}]){
    const budget=args.pc?3:8,t=[[],[]],delta=[];
    for(let k=-6;k<21;k++){
      for(const trial of [k&1,1-(k&1)]){
        fast.init(args);
        const start=performance.now();
        fast.w.probe(rounds,budget,trial);
        const ns=(performance.now()-start)*1e6/rounds;
        assert.equal(fast.w.count(),trial&&!args.bad?rounds:0);
        if(k>=0)t[trial].push(ns);
      }
      if(k>=0)delta.push(t[0].at(-1)-t[1].at(-1));
    }
    console.log(args,median(t[0]),median(t[1]),median(delta),delta.filter(v=>v>0).length);
  }
}
