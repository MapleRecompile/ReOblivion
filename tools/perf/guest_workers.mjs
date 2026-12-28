// Offline limits for fixed traces. No guest execution, shared memory or replay.
import {readFile,open} from 'node:fs/promises';
import {createHash} from 'node:crypto';
import {pathToFileURL} from 'node:url';
import {Worker,isMainThread,parentPort,workerData} from 'node:worker_threads';

const budget=1000/60,round=n=>Math.round(n*1000)/1000;
const average=list=>list.reduce((sum,v)=>sum+v,0)/list.length;
const rate=(frames,ms)=>ms?round(frames*1000/ms):null;
function check(ok,message) {if (!ok) throw Error(message);}

// Each window without a switch ran at most one guest CPU context. For a
// generous bound on moving existing threads, discard the *entire* duration
// of every window containing a switch, including main-thread work and waits.
export function guestWindows(samples) {
  check(Array.isArray(samples) && samples.length>1,'missing scheduler samples');
  const group=()=>({windows:0,intervals:0,ms:0,switches:0,blockedIO:0,blockedWait:0,
    waitMs:0,yieldMs:0,received:0,over16_67:0});
  const all=group(),single=group(),switched=group();
  for (let i=1;i<samples.length;i++) {
    const a=samples[i-1],b=samples[i];
    const row={windows:1,intervals:b.frame-a.frame,ms:b.elapsedMs-a.elapsedMs,
      switches:b.switches-a.switches,blockedIO:b.io,blockedWait:b.waits,
      waitMs:b.waitMs,yieldMs:b.yieldMs,received:b.received-a.received,
      over16_67:b.timing.overMs['16.67']};
    check(Object.values(row).every(v=>Number.isFinite(v) && v>=0) && row.ms>0 &&
      Number.isSafeInteger(row.switches) && row.intervals>0 && row.intervals===b.timing.intervals &&
      Math.abs(row.ms-b.timing.ms)<.01 && row.over16_67<=row.intervals &&
      row.waitMs+row.yieldMs<=row.ms,'inconsistent scheduler sample '+i);
    for (const bucket of [all,row.switches?switched:single])
      for (const [key,value] of Object.entries(row)) bucket[key]+=value;
  }
  const summarize=g=>({...g,ms:round(g.ms),waitMs:round(g.waitMs),yieldMs:round(g.yieldMs),
    fps:rate(g.intervals,g.ms)});
  return {threadsSeen:[...new Set(samples.map(s=>s.threads))],
    all:summarize(all),noSwitch:summarize(single),someSwitch:summarize(switched),
    fpsWithoutSwitchedWindowsCost:rate(all.intervals,single.ms),
    fpsWithoutExplicitIOWait:rate(all.intervals,all.ms-all.waitMs)};
}

// p is the share of *wall time* which would have to scale perfectly, given
// N total lanes including the original one. p>1 means the target is impossible
// in this model. A mean-frame bound says nothing about individual stalls.
export function requiredWork(meanMs) {
  check(Number.isFinite(meanMs) && meanMs>0,'bad wall time');
  const saved=Math.max(0,1-budget/meanMs);
  const percent=lanes=>round(100*saved/(1-1/lanes));
  return {meanMs:round(meanMs),fps:rate(1,meanMs),requiredReductionPct:percent(Infinity),
    requiredParallelPct:{2:percent(2),3:percent(3),4:percent(4),8:percent(8)}};
}

function sampleCosts(rows) {
  const probes=rows.filter(r=>r.guestUs!==undefined);
  const controls=rows.filter(r=>r.frame>2 && r.guestUs===undefined);
  check(probes.length===controls.length && probes.length>0 && probes.every((r,i)=>
    r.frame+1===controls[i].frame && r.wallUs===r.ioUs+r.yieldUs+r.readbackUs+r.runUs &&
    r.runUs===r.guestUs+r.drawUs+r.otherUs),'invalid paired walk samples');
  const ms=key=>average(probes.map(r=>r[key]))/1000;
  const wall=ms('wallUs'),guest=ms('guestUs');
  const sim=lanes=>rate(1,wall-guest+guest/lanes);
  return {probes:probes.length,controlMeanMs:round(average(controls.map(r=>r.wallUs))/1000),
    probeMeanMs:round(wall),guestMs:round(guest),drawMs:round(ms('drawUs')),
    otherMs:round(ms('otherUs')),negativeResiduals:probes.filter(r=>r.otherUs<0).length,
    probeFPSIfAllGuestScales:{1:sim(1),2:sim(2),4:sim(4),8:sim(8)}};
}

function hostCalls({calls,intervals}) {
  const byName=new Map(calls.top.map(({name,count})=>[name,count]));
  const count=name=>byName.get('kernel32.dll!'+name);
  const interlocked=count('InterlockedIncrement')+count('InterlockedDecrement');
  const critical=count('EnterCriticalSection')+count('LeaveCriticalSection');
  check(Number.isSafeInteger(interlocked+critical) && intervals>0 &&
    [...byName.values()].reduce((a,b)=>a+b,calls.other)===calls.total,'invalid walk call counts');
  return {intervals,total:calls.total,interlocked,critical,perFrame:round(calls.total/intervals),
    syncPerFrame:round((interlocked+critical)/intervals),
    nsPerSyncIfWholeFrameSpentOnIPC:round(budget*1e6*intervals/(interlocked+critical))};
}

// Inspect only the module's declared memory. Refuse a different build rather
// than silently attaching a new layout to an old trace. No instantiation.
async function inspectWasm(path,expected) {
  const file=await open(path,'r');
  try {
    const hash=createHash('sha256');
    for await (const chunk of file.createReadStream({autoClose:false})) hash.update(chunk);
    check(hash.digest('hex')===expected,'Wasm does not match the soak build');
    const header=Buffer.alloc(32);
    await file.read(header,0,8,0);
    check(header.readUInt32LE()===0x6d736100 && header.readUInt32LE(4)===1,'Wasm header');
    let offset=8;
    for (;;) {
      const {bytesRead}=await file.read(header,0,header.length,offset);
      let cursor=1;
      const uint=()=>{
        let n=0;
        for (let shift=0;shift<=28;shift+=7) {
          check(cursor<bytesRead,'short Wasm header');
          const value=header[cursor++];
          n+=(value&127)*2**shift;
          if (!(value&128)) return n;
        }
        throw Error('invalid section size');
      };
      const length=uint(),id=header[0];
      check(id!==2,'unexpected Wasm imports');
      if (id===5) {
        check(uint()===1,'expected one defined memory');
        const flags=uint(),minPages=uint();
        check(flags<4,'unsupported Wasm memory layout');
        return {imported:false,shared:!!(flags&2),minPages,minBytes:minPages*65536,
          maxPages:flags&1?uint():null};
      }
      offset+=cursor+length;
    }
  } finally {await file.close();}
}

// One integer request and its reply, one outstanding at a time. Diagnostic
// Node latency only. Do not extrapolate this to a browser throughput limit.
async function echoProbe() {
  const worker=new Worker(new URL(import.meta.url),{workerData:'guest-echo'});
  const messages=1000,rounds=[];
  try {
    await new Promise((resolve,reject)=>{
      worker.once('error',reject);
      worker.once('exit',code=>reject(Error('worker stopped '+code)));
      let start;
      worker.on('message',n=>{
        if (n%messages===0) {
          const now=performance.now();
          if (start!==undefined) rounds.push(round((now-start)*1000/messages));
          if (rounds.length===5) return resolve();
          start=now;
        }
        worker.postMessage(n+1);
      });
      worker.postMessage(0);
    });
  } finally {await worker.terminate();}
  return {node:process.version,platform:process.platform,arch:process.arch,messagesPerRound:messages,
    roundTripUs:rounds,medianUs:[...rounds].sort((a,b)=>a-b)[2]};
}

async function report(args) {
  const root=new URL('../../reports/tes4-1.0.228-cb6aa2fb/',import.meta.url);
  const source=async name=>JSON.parse(await readFile(new URL(name+'.json',root),'utf8'));
  const {reload}=await source('exterior-chrome-soak-1800-local');
  const blocks=await source('walk-blocks'),costs=await source('walk-costs');
  const sha=reload.wasmSha256;
  check(sha===blocks.wasmSha256,'walk and soak builds differ');
  const walkMeansMs={cold:[],warm:[]};
  for (let i=1;i<=3;i++) {
    const cache=await source('exterior-cache-'+i+'-local');
    check(cache.wasmSha256===sha,'unexpected cache build');
    for (const k of ['cold','warm']) {
      check(cache[k].timing.intervals===blocks.intervals,'walk interval count');
      walkMeansMs[k].push(cache[k].timing.meanMs);
    }
  }
  const out={wasmSha256:sha,browser:reload.browser,soak:guestWindows(reload.soak),
    walkMeansMs,warmWalk:requiredWork(average(walkMeansMs.warm)),
    simulatedHostCalls:hostCalls(blocks),olderWalkProbes:{}};
  for (const [k,{wasm,rows}] of Object.entries(costs.runs))
    out.olderWalkProbes[k]={wasm,...sampleCosts(rows)};
  if (args.includes('--wasm')) out.memory=await inspectWasm(args[args.indexOf('--wasm')+1],sha);
  if (args.includes('--echo')) out.echo=await echoProbe();
  return out;
}

if (!isMainThread && workerData==='guest-echo') parentPort.on('message',n=>parentPort.postMessage(n));
else if (process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href)
  console.log(JSON.stringify(await report(process.argv.slice(2)),null,2));
