// A blank, offline, disposable Chrome target and a single inline worker.
// Only keep trace marks carrying this run's random prefix.
import {spawn} from 'node:child_process';
import {randomUUID} from 'node:crypto';
import {once} from 'node:events';
import {mkdtemp,rm} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {fileURLToPath} from 'node:url';

async function experiment(prefix,compare) {
  function worker() {
    onmessage=async({data:{prefix,compare}})=>{
      const samples=[];
      for (let i=0;i<6;i++) {
        const begin=prefix+'w'+i+'a',end=prefix+'w'+i+'b';
        const start=performance.now();
        performance.mark(begin);
        if (compare) console.timeStamp(begin);
        if (i%2) {
          postMessage(i);
          await new Promise(r=>setTimeout(r,55));
        } else {
          while (performance.now()-start<43) {}
        }
        performance.mark(end);
        if (compare) console.timeStamp(end);
        samples.push(performance.now()-start);
      }
      postMessage(samples);
    };
  }
  const url=URL.createObjectURL(new Blob(['('+worker.toString()+')()'],{type:'text/javascript'}));
  const w=new Worker(url);
  try {
    return await new Promise((resolve,reject)=>{
      w.onerror=()=>reject(Error('inline Worker failed'));
      w.onmessage=({data})=>{
        if (Array.isArray(data)) return resolve(data);
        const a=prefix+'m'+data+'a',b=prefix+'m'+data+'b';
        const start=performance.now();
        performance.mark(a);
        if (compare) console.timeStamp(a);
        while (performance.now()-start<22) {}
        performance.mark(b);
        if (compare) console.timeStamp(b);
      };
      w.postMessage({prefix,compare});
    });
  } finally {w.terminate(); URL.revokeObjectURL(url);}
}

export function assess(marks,elapsed) {
  const result={trusted:false,marks:marks.length,withThreadTime:marks.filter(m=>Number.isFinite(m.tts)).length};
  function check(ok,reason) {if (!ok) throw Error(reason);}
  const points=new Map(marks.map(mark=>[mark.key,mark]));
  function span(key) {
    const a=points.get(key+'a'),b=points.get(key+'b');
    check(a && b && Number.isInteger(a.pid) && a.pid>0 && Number.isInteger(a.tid) && a.tid>0 &&
          a.pid===b.pid && a.tid===b.tid && b.ts>a.ts,'invalid mark pair');
    const wall=b.ts-a.ts;
    const cpu=Number.isFinite(a.tts) && Number.isFinite(b.tts)?b.tts-a.tts:null;
    return {a,b,wall,cpu};
  }
  try {
    check(elapsed.length===6 && marks.length===18 && points.size===18,'missing or duplicate marks');
    result.frames=[];
    let worker,main,last;
    for (const [i,ms] of elapsed.entries()) {
      const {a,b,wall,cpu}=span('w'+i);
      worker??=a;
      check(worker.pid===a.pid && worker.tid===a.tid && (!last || a.ts>=last.ts),'Worker identity or order changed');
      check(Math.abs(wall-ms*1000)<3000,'wall clock mismatch');
      const row={phase:i%2?'sleep':'busy',wallUs:wall,cpuUs:cpu};
      if (i%2) {
        const decoy=span('m'+i);
        main??=decoy.a;
        check(decoy.a.pid===main.pid && decoy.a.tid===main.tid && worker.pid===main.pid && worker.tid!==main.tid &&
          decoy.a.ts>=a.ts && decoy.b.ts<=b.ts,'missing overlapping main-thread work');
        row.mainUs=decoy.cpu;
        check(decoy.cpu===null || decoy.cpu<=decoy.wall+1000,'implausible main thread time');
      }
      result.frames.push(row);
      if (last && a.tts!=null) check(a.tts>=last.tts,'thread time reversed');
      last=b;
    }
    check(result.withThreadTime===18,'no complete thread timestamps');
    for (const {phase,wallUs,cpuUs,mainUs} of result.frames) {
      check(cpuUs>=0 && cpuUs<=wallUs+1000,'implausible thread time');
      if (phase==='sleep') check(cpuUs<5000 && mainUs>10000,'sleep did not isolate Worker');
      else check(cpuUs>20000,'insufficient busy Worker time');
    }
    result.trusted=true;
  } catch (e) {result.reason=e.message;}
  return result;
}

async function probe(chrome,compare) {
  const dir=await mkdtemp(join(tmpdir(),'reoblivion-clock-'));
  const child=spawn(chrome,['--headless','--no-first-run','--disable-background-networking',
    '--disable-sync','--disable-extensions','--disable-component-update','--disable-default-apps',
    '--host-resolver-rules=MAP * ~NOTFOUND','--proxy-server=http://127.0.0.1:1',
    '--user-data-dir='+dir,'--remote-debugging-pipe','about:blank'],
    {stdio:['ignore','ignore','ignore','pipe','pipe']});
  const exited=once(child,'close').catch(()=>{});
  const prefix='clock-'+randomUUID()+'-';
  const marks=[],stamps=[],pending=new Map();
  let next=0,buffer='',complete;
  const ended=new Promise(resolve=>{complete=resolve;});
  const timeout=setTimeout(()=>child.kill('SIGKILL'),20000);
  function send(method,params={},sessionId) {
    return new Promise((resolve,reject)=>{
      pending.set(++next,{resolve,reject});
      child.stdio[3].write(JSON.stringify({method,params,id:next,sessionId})+'\0');
    });
  }
  child.stdio[3].on('error',()=>child.kill());
  child.stdio[4].setEncoding('utf8').on('data',chunk=>{
    const parts=(buffer+chunk).split('\0');
    buffer=parts.pop();
    for (const line of parts) {
      const {id,result,error,method,params}=JSON.parse(line);
      if (id && pending.has(id)) {
        const {resolve,reject}=pending.get(id);
        pending.delete(id);
        if (error) reject(Error(error.message));else resolve(result);
      }
      if (method==='Tracing.tracingComplete') complete(params);
      if (method==='Tracing.dataCollected') for (const {pid,tid,ts,tts,name,args} of params.value) {
        const label=name==='TimeStamp'?args?.data?.message:name;
        if (typeof label==='string' && label.startsWith(prefix))
          (name==='TimeStamp'?stamps:marks).push({pid,tid,ts,tts,key:label.slice(prefix.length)});
      }
    }
  });
  async function run() {
    const {product}=await send('Browser.getVersion');
    const {targetId}=await send('Target.createTarget',{url:'about:blank'});
    const {sessionId}=await send('Target.attachToTarget',{targetId,flatten:true});
    await send('Network.enable',{},sessionId);
    await send('Network.emulateNetworkConditions',{offline:true,latency:0,downloadThroughput:0,uploadThroughput:0},sessionId);
    const includedCategories=compare?['blink.user_timing','devtools.timeline']:['blink.user_timing'];
    await send('Tracing.start',{traceConfig:{includedCategories,
      excludedCategories:['*']},transferMode:'ReportEvents'});
    const {result,exceptionDetails}=await send('Runtime.evaluate',{
      expression:'('+experiment.toString()+')('+JSON.stringify(prefix)+','+compare+')',awaitPromise:true,returnByValue:true},sessionId);
    if (exceptionDetails) throw Error('Worker trial failed '+exceptionDetails.text);
    await send('Tracing.end');
    if ((await ended).dataLossOccurred) throw Error('incomplete trace');
    return {product,includedCategories,mark:assess(marks,result.value),...(compare?{timeStamp:assess(stamps,result.value)}:{})};
  }
  try {
    return await Promise.race([run(),exited.then(()=>{throw Error('temporary Chrome exited or timed out');})]);
  } finally {
    child.kill();
    await exited;
    clearTimeout(timeout);
    await rm(dir,{recursive:true,force:true,maxRetries:3});
  }
}

if (fileURLToPath(import.meta.url)===process.argv[1]) {
  const compare=process.argv[3]==='--compare-console';
  if (process.argv.length!==(compare?4:3)) throw Error('usage: node tools/perf/worker_time_trace.mjs <Chrome binary> [--compare-console]');
  console.log(JSON.stringify(await probe(process.argv[2],compare),null,2));
}
