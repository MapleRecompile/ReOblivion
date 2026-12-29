import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';

const mod=new WebAssembly.Module(readFileSync(process.argv[2]));
const w=new WebAssembly.Instance(mod).exports;
const mem=w.memory.buffer, bytes=new Uint8Array(mem,w.guest(),131072);
const ram=new DataView(mem,w.guest()), cpu=new Uint8Array(mem,w.regs(),w.bytes());
const r=new Uint32Array(mem,w.regs(),16), put=(at,value)=>ram.setUint32(at,value,true);
const first=0x933a40,second=0x933a4e,third=0x933a59;
function init({pc=first,obj=0x11001,byte=1,value=42,mask=0,alias=false,fail=''}) {
  w.reset(mask);
  cpu.fill(0x55);
  bytes.fill(0);
  const end=ram.byteLength;
  if(fail==='byte') obj=end-8;
  if(fail==='word') obj=end-30;
  r[0]=pc===first?1:obj;
  r[4]=fail==='store'?end-66:alias?obj+28-64:0x15000;
  r[6]=fail==='table'?end-16:0x12000;
  r[8]=pc;
  put(0x12010,fail==='object'?end-4:0x13001);
  put(0x13005,obj);
  if(obj && fail!=='byte') ram.setUint8(obj+8,byte);
  if(obj && fail!=='byte' && fail!=='word') put(obj+28,value);
}
function run(test,side){
  init(test);
  let trap=null;
  try{w.probe(1,test.budget,side);}
  catch(e){
    assert.ok(e instanceof WebAssembly.RuntimeError);
    assert.match(e.message,/out of bounds/);
    trap=e.message;
  }
  return {trap,cpu:cpu.slice(),guest:bytes.slice(),prev:w.last(),left:w.remaining(),watch:w.watch()};
}

if(process.argv[3]==='check'){
  let cases=0,traps=0;
  function check(test){
    const a=run(test,0),b=run(test,1);
    assert.deepEqual(b,a);
    assert.equal(Boolean(a.trap),Boolean(test.fail));
    cases++;
    if(a.trap) traps++;
  }
  for(const pc of [first,second,third])
    for(const budget of [0,1,2,3])
      for(const mask of [0,1,2,3,4])
        for(const byte of [0,1,128,255])
          for(const alias of [false,true])
            check({pc,budget,mask,byte,alias,obj:alias?0x11001:0x1ffe0,value:alias?-1:0x7fffffff});
  for(const budget of [0,1,2]) check({obj:0,budget});
  for(const fail of ['table','object','byte','word','store']) check({fail,budget:2});
  console.log(JSON.stringify({cases,traps}));
}else{
  const n=131072,median=x=>x.toSorted((a,b)=>a-b)[x.length>>1];
  const report={};
  for(const [name,test] of Object.entries({both:{},secondExit:{byte:0},firstExit:{obj:0},budget:{budget:0}})){
    const budget=test.budget??2;
    function timed(side){
      init(test);
      const t=process.threadCpuUsage();
      const sum=w.probe(n,budget,side);
      const d=process.threadCpuUsage(t);
      return [(d.user+d.system)*1000/n,sum];
    }
    const rows=[];
    for(let i=0;i<29;i++){
      const order=i%2?[0,1]:[1,0],pair=[];
      for(const side of order) pair[side]=timed(side);
      assert.equal(pair[0][1],pair[1][1]);
      const end={both:0x933a70,secondExit:0x933c0e,firstExit:0x933bf9,budget:second}[name];
      assert.equal(pair[0][1],(end*n)|0);
      if(i>=8) rows.push([pair[0][0],pair[1][0]]);
    }
    report[name]=[median(rows.map(x=>x[0])),median(rows.map(x=>x[1])),median(rows.map(([a,b])=>a-b))];
  }
  console.log(JSON.stringify(report));
}
