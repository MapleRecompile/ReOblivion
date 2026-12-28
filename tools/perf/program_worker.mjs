// Compare identical synthetic WebGPU preparation on the calling thread vs
// transferable command batches. No game runtime, browser, device or GPU.
import {Worker,isMainThread,parentPort} from 'node:worker_threads';
import {readFile} from 'node:fs/promises';
import assert from 'node:assert/strict';
import {prepareProgram} from './program_fixture.mjs';

const trace=JSON.parse(await readFile(new URL('../../tests/perf/fixtures/program_walk.json',import.meta.url)));
const sequence=Uint8Array.from(trace.runs.flatMap(([id,n])=>Array(n).fill(id)));
assert.equal(sequence.length,trace.draws);
const frames=44,batch=10;
const boundary=i=>Math.floor(i*sequence.length/frames);
const now=()=>performance.now();
// Optional fixed CPU workload, identical on both producers. Use a fixed
// iteration count rather than sleeping through a contested time slice.
const steps=Number(process.argv[2]??0);
assert.ok(Number.isSafeInteger(steps) && steps>=0 && steps<=2000000);
function compute(seed) {
  for (let i=0;i<steps;i++) seed=Math.imul(seed^(seed>>>16),1664525)+1013904223|0;
  return seed;
}
const prepare=()=>prepareProgram('.',trace.samplers,sequence,batch);
const modes=['direct','active1','active2','full1','full2'];
const header=16; // Immutable pipeline and material IDs, VB offset and first index.
const stride=mode=>header+(mode.startsWith('full')?8320:960);
const capacity=mode=>Math.ceil(sequence.length/frames)*stride(mode);
function stats(times) {
  const a=times.toSorted((a,b)=>a-b);
  return {median:a[a.length>>1],p95:a[Math.ceil(a.length*.95)-1]};
}
function update(vs,ps,j) {
  vs[0]=j;
  ps[16]=j>>>2;
}

if (!isMainThread) {
  const cases=new Map();
  for (const mode of modes.slice(1)) cases.set(mode,await prepare());
  let next=0;
  parentPort.on('message',({mode,frame,buffer,check})=>{
    if (mode==='echo') {
      parentPort.postMessage({buffer},[buffer]);
      return;
    }
    const begin=now(),ctx=cases.get(mode),{packet}=ctx;
    assert.equal(frame,next);
    next=(next+1)%frames;
    if (!frame) ctx.begin();
    const words=new Uint32Array(buffer),size=stride(mode),full=mode.startsWith('full');
    const {vs,ps}=packet.constants;
    let p=0;
    for (let j=boundary(frame);j<boundary(frame+1);j++,p+=size) {
      const k=p>>>2;
      ctx.select(words[k],words[k+1]);
      packet.offset=words[k+2];
      packet.start=words[k+3];
      const base=p+header;
      vs.F=new Uint8Array(buffer,base,full?4096:768);
      ps.F=new Uint8Array(buffer,base+vs.F.length,full?3584:192);
      if (full) {
        vs.I=new Uint8Array(buffer,base+7680,256);
        vs.B=new Uint8Array(buffer,base+7936,64);
        ps.I=new Uint8Array(buffer,base+8000,256);
        ps.B=new Uint8Array(buffer,base+8256,64);
      }
      if (check) {
        assert.equal(words[k],sequence[j]);
        assert.equal(vs.F[0],j&255);
        assert.equal(ps.F[16],(j>>>2)&255);
        if (full) assert.equal(ps.B[63],j&255);
      }
      ctx.draw();
      if ((j+1)%batch===0) ctx.flush();
    }
    ctx.flush();
    // Scratch data is copied into the renderer's own staging array before
    // returning ownership. No subsequent draw may read the detached views.
    const result=next===0?ctx.result():null;
    parentPort.postMessage({buffer,frame,render:now()-begin,result},[buffer]);
    assert.equal(buffer.byteLength,0);
  });
  parentPort.postMessage({ready:true});
} else {
  const ctx=await prepare();
  const started=now();
  const worker=new Worker(new URL(import.meta.url));
  const waiters=[];
  worker.on('message',msg=>waiters.shift()(msg));
  const receive=()=>new Promise(resolve=>waiters.push(resolve));
  const ready=await receive();
  assert.ok(ready.ready);
  const startupMs=now()-started;
  const echo={};
  for (const mode of ['active1','full1']) {
    let buffer=new ArrayBuffer(capacity(mode));
    const delays=[];
    for (let i=-10;i<100;i++) {
      const t=now(),pending=receive();
      worker.postMessage({mode:'echo',buffer},[buffer]);
      buffer=(await pending).buffer;
      if (i>=0) delays.push(now()-t);
    }
    echo[mode]=stats(delays);
  }
  const pool=new Map();
  for (const mode of modes.slice(1)) pool.set(mode,
    Array.from({length:Number(mode.at(-1))},()=>new ArrayBuffer(capacity(mode))));
  const banks=new Uint8Array(8320),vs=banks.subarray(0,4096),ps=banks.subarray(4096,7680);
  const activeVS=vs.subarray(0,768),activePS=ps.subarray(0,192);
  function direct() {
    const {packet}=ctx,latency=[];
    let seed=1,work=0;
    const begin=now();
    ctx.begin();
    for (let i=0;i<frames;i++) {
      const before=now();
      seed=compute(seed);
      const t=now();
      work+=t-before;
      for (let j=boundary(i);j<boundary(i+1);j++) {
        ctx.select(sequence[j],(j>>>1)%32);
        packet.offset=(j>>>1)*12;
        packet.start=j*3;
        update(packet.constants.vs.F,packet.constants.ps.F,j);
        ctx.draw();
        if ((j+1)%batch===0) ctx.flush();
      }
      ctx.flush();
      latency.push(now()-t);
    }
    const wall=(now()-begin)/frames;
    return {result:{...ctx.result(),seed},wall,work:work/frames,producer:wall-work/frames,render:0,wait:0,latency};
  }
  async function transfer(mode,check) {
    const available=pool.get(mode),inflight=[],latency=[];
    const full=mode.startsWith('full'),size=stride(mode);
    let producer=0,wait=0,render=0,result,seed=1,work=0;
    async function reclaim() {
      const t=now(),{pending,frame,start}=inflight.shift();
      const reply=await pending;
      wait+=now()-t;
      assert.equal(reply.frame,frame);
      assert.equal(reply.buffer.byteLength,capacity(mode));
      render+=reply.render;
      latency.push(reply.received-start);
      available.push(reply.buffer);
      result=reply.result;
    }
    const begin=now();
    for (let frame=0;frame<frames;frame++) {
      if (!available.length) await reclaim();
      const before=now();
      seed=compute(seed);
      const start=now();
      work+=start-before;
      const buffer=available.pop(),words=new Uint32Array(buffer),bytes=new Uint8Array(buffer);
      let p=0;
      for (let j=boundary(frame);j<boundary(frame+1);j++,p+=size) {
        const k=p>>>2;
        words[k]=sequence[j];
        words[k+1]=(j>>>1)%32;
        words[k+2]=(j>>>1)*12;
        words[k+3]=j*3;
        update(vs,ps,j);
        // Guest registers are mutable. Snapshot every draw, never enqueue
        // pointers into the live bank even for two consecutive equal states.
        if (full) {
          banks[8319]=j;
          bytes.set(banks,p+header);
        } else {
          bytes.set(activeVS,p+header);
          bytes.set(activePS,p+header+768);
        }
      }
      const pending=receive().then(reply=>{reply.received=now();return reply;});
      inflight.push({pending,frame,start});
      worker.postMessage({mode,frame,buffer,check},[buffer]);
      assert.equal(buffer.byteLength,0);
      producer+=now()-start;
    }
    while (inflight.length) await reclaim();
    return {result:{...result,seed},wall:(now()-begin)/frames,work:work/frames,producer:producer/frames,render:render/frames,
      wait:wait/frames,latency};
  }
  const rounds=9,samples=Object.fromEntries(modes.map(k=>[k,[]]));
  try {
    for (let r=-3;r<rounds;r++) {
      let reference;
      for (const mode of r%2?modes.toReversed():modes) {
        const row=mode==='direct'?direct():await transfer(mode,r===-3);
        assert.equal(row.result.calls.draw,sequence.length);
        reference??=row.result;
        assert.deepEqual(row.result,reference);
        if (r>=0) samples[mode].push(row);
      }
    }
    const results={};
    for (const mode of modes) {
      const rows=samples[mode];
      const summary={bufferBytes:mode==='direct'?0:capacity(mode)*pool.get(mode).length};
      for (const key of ['wall','work','producer','render','wait'])
        summary[key]=stats(rows.map(row=>row[key])).median;
      summary.latency=stats(rows.flatMap(row=>row.latency));
      results[mode]=summary;
    }
    console.log(JSON.stringify({draws:sequence.length,frames,rounds,steps,startupMs,echo,results}));
  } finally {
    await worker.terminate();
    ctx.close();
  }
}
