// Consume the transient memory-op stream in an extra Wasm page. Neither
// the instrumented module nor any address/operand log is a report artifact.
import {readFile} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';

const base=0x9000000,sp=base+0x1800,src=base+64,dst=base+2048;
const scan=0x714c37,copy=0x691e70,list=0x6d7620,lookup=0x6dff70;
const chain=0x6d8100,compare=0x6e0080,cross=0x6e03f0;

// Count only complete stores overwritten without an intervening read.
// In the stricter model, preserve every field across any guest memory op.
// Calls, zone changes, bulk copies and potentially trapping math cut both.
export function analyze(stream,cpu,previous,guest,capacity,guarded) {
  const stats={},pending=new Map(),seen=new Set();
  const clear=()=>{pending.clear();seen.clear();};
  for (let k=0;k<stream.length;k+=2) {
    const p=stream[k],tag=stream[k+1],n=tag&15,write=tag>=16;
    if (!n) {clear();continue;}
    const offset=p-cpu;
    const key=p===previous && n===4?'previous':offset<0 || offset+n>60?null:
      offset+n<=32?'gpr':offset===32 && n===4?'eip':offset>=36?'flags':null;
    if (!key) {
      if ((p<cpu+60 && cpu<p+n) || (p<previous+4 && previous<p+n) ||
          (!guarded && p>=guest && p<guest+capacity)) clear();
      continue;
    }
    const row=stats[key]??={loads:0,stores:0,repeatLoads:0,overwritten:0};
    if (write) row.stores++;
    else {
      row.loads++;
      let found=true;
      for (let i=p;i<p+n;i++) if (!seen.has(i)) found=false;
      if (found) row.repeatLoads++;
    }
    const current={bytes:n};
    for (let i=p;i<p+n;i++) {
      const prior=pending.get(i);
      if (write) {
        if (prior && !--prior.bytes) row.overwritten++;
        pending.set(i,current);
      } else pending.delete(i);
      seen.add(i);
    }
  }
  return stats;
}

async function load(path,instrumented) {
  const binary=await readFile(path);
  const {instance:{exports:w}}=await WebAssembly.instantiate(binary,{});
  const cursor=instrumented?w.memory.grow(1)*65536:0;
  w.initialize_sections();
  w.bind_imports();
  const cpu=new Uint8Array(w.memory.buffer,w.regs(),w.cpu_bytes());
  const regs=new Uint32Array(cpu.buffer,cpu.byteOffset,9);
  const bytes=new Uint8Array(w.memory.buffer,w.guest()+base,8192);
  const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const put=(p,v)=>guest.setUint32(p,v,true);
  function start(pc,n) {
    w.enter(pc);
    bytes.fill(0);
    regs[4]=sp;
    regs[1]=regs[5]=base;
    put(sp,0x20000);
    if (pc===scan) {
      regs[1]=src;regs[6]=sp;regs[7]=0xdeadbeef;
      put(sp+8,n);
    } else if (pc===copy) {
      regs[3]=dst;regs[5]=0;
      put(sp+0x24,n);put(sp+0x74,src);put(sp+0x78,src+n);
    } else if (pc===list) {
      regs[0]=src;regs[2]=0xdeadbeef;
      for (let i=0;i<n;i++) put(src+12*i+8,i===n-1?0:src+12*(i+1));
    } else if (pc===lookup) put(0xae7180,n);
    else if (pc===chain) regs[7]=0xf3;
    else if (pc===cross) put(0xae7150,2);
    if (instrumented) w.trace_cursor.value=cursor;
  }
  function step(n) {
    return [w.run(n),w.pc(),w.last(),w.stop_reason(),cpu,bytes];
  }
  function inspect(guarded) {
    const length=(w.trace_cursor.value-cursor)/4;
    assert.ok(length>0 && length<=16384 && !(length%2));
    return analyze(new Uint32Array(w.memory.buffer,cursor,length),w.regs(),w.last_address(),
      w.guest(),w.capacity(),guarded);
  }
  function measure(pc,n,count,exit) {
    assert.ok(!instrumented);
    start(pc,n);
    const saved=regs.slice(),times=[],reps=8192;
    const run=w.run;
    for (let j=0;j<36;j++) {
      let status=0;
      const before=process.threadCpuUsage();
      for (let i=0;i<reps;i++) {
        regs.set(saved);
        if (pc===copy) put(sp+0x74,src);
        status|=run(count);
      }
      const {user,system}=process.threadCpuUsage(before);
      assert.equal(status,0,pc.toString(16));
      assert.equal(w.pc(),exit);
      if (j>=25) times.push((user+system)*1000/reps);
    }
    return +times.sort((a,b)=>a-b)[5].toFixed(2);
  }
  return {start,step,inspect,measure,hash:createHash('sha256').update(binary).digest('hex')};
}

// Relative exposure under specified loop lengths. Sampling counted
// expanded iterations even if the optimized build jumps over them.
export function project(report,paths,length) {
  const visits=Object.fromEntries(report.top.map(({pc,count})=>[+pc,count*report.period/report.intervals]));
  const strict={},guarded={};
  let ns=0;
  for (const path of paths) {
    const pc=+path.pc;
    let calls=visits[pc];
    if ([scan,copy,list].includes(pc)) calls=path.n===length?calls/length:0;
    if (pc===chain) calls/=8;
    if (pc===lookup) calls=path.n===2?visits[0x6dff83]:calls-visits[0x6dff83];
    assert.ok(Number.isFinite(calls) && calls>=0);
    ns+=path.ns*calls;
    for (const [out,rows] of [[strict,path.strict],[guarded,path.guarded]]) {
      for (const [key,row] of Object.entries(rows)) {
        for (const field of ['repeatLoads','overwritten']) {
          const name=key+'.'+field;
          out[name]=(out[name]??0)+row[field]*calls;
        }
      }
    }
  }
  for (const row of [strict,guarded]) for (const key in row) row[key]=Math.round(row[key]);
  return {length,modeledMs:+(ns/1e6).toFixed(3),strict,guarded};
}

async function main(path,trial) {
  const a=await load(path,false),b=await load(trial,true);
  const probes=[[lookup,2,5,0x20000],[lookup,8,2,0x20000],[chain,8,24,0x6d813b],
    [compare,0,2,0x20000],[cross,0,4,0x20000]];
  for (const n of [2,8,32]) probes.push([scan,n,2*n,0x714c46],[copy,n,2*n,0x691eab],[list,n,2*n,0x6d762b]);
  let checks=0;
  const paths=[];
  for (const [pc,n,count,exit] of probes) {
    for (let cut=0;cut<=count;cut++) {
      a.start(pc,n);b.start(pc,n);
      for (const budget of [cut,count-cut]) {
        const observed=b.step(budget);
        assert.deepEqual(observed,a.step(budget));
        assert.equal(observed[0],0);
        checks++;
      }
    }
    assert.equal(b.step(0)[1],exit,pc.toString(16));
    paths.push({pc:'0x'+pc.toString(16),n,count,ns:a.measure(pc,n,count,exit),strict:b.inspect(false),guarded:b.inspect(true)});
  }
  const estimates={};
  for (const key of ['steady','wide']) {
    const report=JSON.parse(await readFile(new URL(
      `../../reports/tes4-1.0.228-cb6aa2fb/walk-${key}.json`,import.meta.url)));
    estimates[key]={topFraction: +(report.top.reduce((n,row)=>n+row.count,0)/report.samples).toFixed(4),
      cases:[2,8,32].map(length=>project(report,paths,length))};
  }
  console.log(JSON.stringify({wasm:a.hash,node:process.version,checks,estimates,paths},null,2));
}
if (process.argv[1]===fileURLToPath(import.meta.url)) await main(...process.argv.slice(2));
