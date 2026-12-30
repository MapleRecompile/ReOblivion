// Private acceptance child only. No DevTools listener or discovery on TCP.
import {spawn} from 'node:child_process';
import {appendFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {setTimeout as delay} from 'node:timers/promises';
import {leaf,summarize} from './walk_cpu.mjs';

export function reduce(profile,timeline=false) {
  // Streaming compilation changes V8 URLs. Identify the game by its
  // translated block names and scriptId so unrelated Wasm stays separate.
  const frames=profile.nodes.map(n=>n.callFrame);
  const scripts=new Set(frames.filter(f=>/(zone|fn|unit)_[0-9a-f]{8}/.test(f.functionName)).map(f=>f.scriptId));
  const nodes=profile.nodes.map(({id,callFrame:f})=>{
    const callFrame={...f};
    if (scripts.has(f.scriptId)) {
      callFrame.url='wasm://wasm/oblivion.wasm-chrome';
      const label=/(zone|fn|unit)_[0-9a-f]{8}|dispatch|region/.exec(f.functionName);
      if (label) callFrame.functionName=label[0];
    } else if (f.url.startsWith('http://127.0.0.1:')) callFrame.url='file:///'+f.url.split('/').at(-1);
    return {id,callFrame};
  });
  const elapsedUs=profile.endTime-profile.startTime;
  if (timeline) {
    const {samples,timeDeltas}=profile;
    if (!samples.length || samples.length!==timeDeltas.length) throw Error('missing spike samples');
    const labels=[],index=new Map(),unique=new Map();
    for (const {id,callFrame} of nodes) {
      const [kind,name]=leaf(callFrame);
      if (timeline==='phases') {
        // Preserve JS declaration lines, never the function or its URL.
        const label=kind==='js' && name!=='other' && name!=='spike_anchor.mjs' &&
          Number.isSafeInteger(callFrame.lineNumber) && callFrame.lineNumber>=0 ?
          name+':'+(callFrame.lineNumber+1) : name;
        const key=kind+'/'+label;
        if (!unique.has(key)) {
          unique.set(key,labels.length);
          labels.push([kind,label]);
        }
        index.set(id,unique.get(key));
      } else {
        index.set(id,labels.length);
        labels.push([kind,name]);
      }
    }
    let us=0;
    const ticks=samples.map((id,i)=>{
      if (!index.has(id) || !Number.isInteger(timeDeltas[i])) throw Error('invalid spike sample');
      return [us+=timeDeltas[i],index.get(id)];
    });
    return {elapsedUs,labels,ticks};
  }
  // Attribute JS leaves to declaration lines, never retain URLs or names.
  const locations=new Map(),counts=new Map();
  for (const {id,callFrame:f} of nodes) {
    const [kind,file]=leaf(f);
    if (kind==='js' && file!=='other' && Number.isSafeInteger(f.lineNumber) && f.lineNumber>=0)
      locations.set(id,file+':'+(f.lineNumber+1));
  }
  for (const id of profile.samples) {
    const location=locations.get(id);
    if (location) counts.set(location,(counts.get(location)??0)+1);
  }
  const jsLocations=[...counts].sort((a,b)=>b[1]-a[1]).slice(0,32);
  return {...summarize({...profile,nodes}),elapsedUs,jsLocations};
}

export function checkArgs(args) {
  if (!args.includes('--headless') || !args.some(a=>a.startsWith('--user-data-dir=/')) ||
      !/^http:\/\/127\.0\.0\.1:\d+\/$/.test(args.at(-1)) ||
      args.some(a=>a.startsWith('--remote-debugging'))) throw Error('private acceptance launch required');
}

async function launch([chrome,log,rate,...args]) {
  checkArgs(args);
  const interval=Number(rate);
  const save=row=>appendFileSync(log,JSON.stringify(row)+'\n');
  const child=spawn(chrome,[...args.slice(0,-1),'--remote-debugging-pipe',args.at(-1)],
    {stdio:['ignore','ignore','ignore','pipe','pipe']});
  function stop() {
    child.kill();
    setTimeout(()=>{if (child.exitCode===null && !child.signalCode) child.kill('SIGKILL')},5000).unref();
  }
  process.once('exit',()=>{if (child.exitCode===null && !child.signalCode) child.kill()});
  process.on('SIGTERM',stop);
  process.on('SIGINT',stop);
  const pending=new Map();
  child.stdio[3].on('error',stop);
  let next=0,buffer='';
  function send(method,params={},sessionId) {
    return new Promise((resolve,reject)=>{
      const id=++next;
      pending.set(id,{resolve,reject});
      child.stdio[3].write(JSON.stringify({method,params,sessionId,id})+'\0');
    });
  }
  async function event({method,params}) {
    if (method==='Target.attachedToTarget' && params.targetInfo.type==='worker' &&
        params.targetInfo.url===args.at(-1)+'tests/host/exterior_worker.mjs') {
      await send('Profiler.enable',{},params.sessionId);
      await send('Profiler.setSamplingInterval',{interval},params.sessionId);
      save({event:'armed'});
    }
    if (method==='Profiler.consoleProfileStarted') save({event:'started'});
    if (method==='Profiler.consoleProfileFinished' && ['walk-steady','walk-spike','walk-phases'].includes(params.title)) {
      const {profile}=params;
      save({event:'result',interval,...reduce(profile,params.title==='walk-phases'?'phases':params.title==='walk-spike')});
    }
  }
  child.stdio[4].setEncoding('utf8').on('data',chunk=>{
    const parts=(buffer+chunk).split('\0');
    buffer=parts.pop();
    for (const line of parts) {
      const data=JSON.parse(line),promise=pending.get(data.id);
      if (promise) {
        pending.delete(data.id);
        if (data.error) promise.reject(data.error);
        else promise.resolve(data.result);
      } else event(data).catch(err=>save({event:'failed',code:err.code}));
    }
  });
  // The ordinary acceptance runner terminates this launcher once it receives
  // /result. Leave it in charge of cleanup even if the page cannot attach.
  for (let i=0;i<200;i++) {
    const {targetInfos}=await send('Target.getTargets');
    const page=targetInfos.find(t=>t.type==='page' && t.url===args.at(-1));
    if (page) {
      const {sessionId}=await send('Target.attachToTarget',{targetId:page.targetId,flatten:true});
      await send('Target.setAutoAttach',{autoAttach:true,waitForDebuggerOnStart:false,flatten:true},sessionId);
      save({event:'attached'});
      return;
    }
    await delay(50);
  }
}
if (fileURLToPath(import.meta.url)===process.argv[1]) await launch(process.argv.slice(2));
