// Run both full CRT entries and compare every possible single budget cut.
import {readFile} from 'node:fs/promises';
import assert from 'node:assert/strict';
import {join} from 'node:path';

const base=0x9000000,sp=base+3840;
const word=0x9683a0,fold=0x9694e0;
async function load(dir) {
  const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile(join(dir,'oblivion.wasm')),{});
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const mem=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
  const data=new DataView(mem.buffer,mem.byteOffset,mem.byteLength);
  const put=(a,v)=>data.setUint32(a,v,true);
  const bytes=mem.subarray(base,base+4096);
  w.initialize_sections();
  w.bind_imports();
  function init({pc,n,other=0,align=0,gap=null,change=false,edge=0}) {
    w.enter(pc);
    bytes.fill(0);
    const a=edge===1?mem.length-n-1:base+align;
    const b=edge===2?mem.length-n-1:gap!==null?a+gap:base+1024+((align+1)%4);
    mem.fill(97,a,a+n);
    mem.fill(97,b,b+n);
    mem[a+n]=0;
    mem[b+n]=other;
    if(other && !edge) mem[b+n+1]=0;
    if (change) {
      mem.fill(97,a+n,a+n+8);
      mem.fill(97,b+n,b+n+8);
      mem[b+n]=other;
    }
    put(sp,data.getUint32(regs[4],true));
    put(sp+4,a);
    put(sp+8,b);
    regs[4]=sp;
    regs[0]=0x778899aa;
  }
  function run(count) {
    return [w.run(count),w.pc()>>>0,w.last()>>>0,w.stop_reason(),cpu,bytes];
  }
  function measure(pc,n,count) {
    init({pc,n});
    const start=performance.now();
    for(let i=0;i<count;i++){
      regs[4]=sp;
      regs[8]=pc;
      if(w.run(4096)!==1 || regs[0]!==0 || regs[4]!==sp+4) throw Error('unexpected return');
    }
    return performance.now()-start;
  }
  return {init,run,measure};
}
const [first,second,profile]=process.argv.slice(2);
assert.ok(first && second,'provide base and string-prefix build directories');
const a=await load(first),b=await load(second);
let checks=0;
const cases=[];
for (const pc of [word,fold]) {
  for (let n=0;n<20;n++)for(const other of [0,65,255])cases.push({pc,n,other,align:n%4});
  for (let n=0;n<16;n++) for (const other of [65,66,255]) cases.push({pc,n,other,change:true});
  for (const gap of [1,2,3]) cases.push({pc,n:24,gap});
  for(const n of [7,15,31])for (const edge of [1,2])cases.push({pc,n,edge});
  for(const n of [0,1,3,4,5,15,16,31,64])cases.push({pc,n,gap:0});
}
for (const params of cases) {
  a.init(params);
  let steps=0,status;
  while ((status=a.run(1)[0])===0) assert.ok(++steps<1024);
  assert.equal(status,1);
  for(let split=0;split<=steps;split++){
    a.init(params);b.init(params);
    for(const count of [split,steps-split,1]){
      const left=a.run(count),right=b.run(count);
      assert.deepEqual(left,right);
      checks++;
    }
  }
}
function paired(measure) {
  const ms=[[],[]];
  for (let i=-3;i<13;i++) for (const j of i%2?[1,0]:[0,1]) {
    const t=measure(j?b:a);
    if (i>=0) ms[j].push(t);
  }
  return ms.map(row=>+row.sort((x,y)=>x-y)[6].toFixed(4));
}

const times=[];
for (const pc of [word,fold]) for (const n of [0,4,12,32,256]) {
  const count=n<256?50000:5000;
  times.push({pc:pc.toString(16),n,count,ms:paired(m=>m.measure(pc,n,count))});
}
let weighted;
if (profile) {
  // Model only the dominant word loop. Each head is represented by one
  // equal pair ending at its observed batch boundary, not original contents.
  const sample=JSON.parse(await readFile(profile,'utf8')).sample;
  assert.equal(sample.prefixHist.length,3);
  const firstInterval=sample.prefixHist[1];
  assert.equal(firstInterval.length,36);
  const bins=firstInterval.slice(0,17);
  assert.ok(bins.every(n=>Number.isSafeInteger(n) && n>=0));
  assert.equal(bins[16],0,'cannot recover lengths in overflow bin');
  assert.equal(bins.reduce((sum,n,i)=>sum+i*n,0),firstInterval[17]);
  const count=bins.reduce((x,y)=>x+y,0);
  assert.ok(count>0 && count<2000000);
  weighted={count,ms:paired(m=>bins.reduce((sum,n,i)=>sum+(n?m.measure(word,4*i,n):0),0))};
}
console.log(JSON.stringify({checks,times,weighted}));
