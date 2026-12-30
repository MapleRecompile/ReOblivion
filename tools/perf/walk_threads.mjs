// Node-only probe. Split wall time at successful scheduler switches, explicit
// waits, event-loop yields and Presents. Never sample the clock on each import.
import {registerHooks} from 'node:module';
import {fileURLToPath} from 'node:url';
import {readFileSync,writeFileSync} from 'node:fs';

import {threadClock} from './thread_timeline.mjs';

export function timeline(clock) {
  const {select,pause,resume,start,take}=threadClock(clock);
  const frames=[];
  let recording=false;
  function present(offset,at) {
    if (!Number.isFinite(offset) || offset<0 || frames.length===44) return;
    if (offset!==frames.length+Number(recording)) throw Error('bad walk sequence');
    if (!recording) {
      start(at);
      recording=true;
    } else {
      frames.push(take(at,offset===44));
      if (offset===44) return frames;
    }
  }
  return {select,pause,resume,present};
}

export function captureSource(source,which) {
  const patches={
    scheduler:[['current=task;', 'current=task; globalThis.walkTime.select(task.id);'],
      ['const {main,tasks,active}=threads;', 'const {main,tasks,active}=threads; globalThis.walkTime.names=locals.names;']],
    walk:[['previous=clock?.();','previous=clock?.(); globalThis.walkTime.mark(offset,previous);'],
          ['const now=clock();','const now=clock(); globalThis.walkTime.mark(offset,now);']],
    trace:[
      ['await stop.ready;', "globalThis.walkTime.pause('io'); await stop.ready; globalThis.walkTime.resume();"],
      ['await new Promise(resolve=>setImmediate(resolve));',
       "globalThis.walkTime.pause('yield'); await new Promise(resolve=>setImmediate(resolve)); globalThis.walkTime.resume();"]
    ]
  };
  for (const [from,to] of patches[which]) {
    if (source.split(from).length!==2) throw Error('unexpected '+which+' source at '+from);
    source=source.replace(from,to);
  }
  return source;
}

const trace=new URL('../trace.mjs',import.meta.url);
const output=process.env.REOBLIVION_WALK_THREADS;
if (output && process.argv[1]===fileURLToPath(trace)) {
  const scheduler=new URL('../../web/host/scheduler.mjs',import.meta.url);
  const walk=new URL('./walk_blocks.mjs',import.meta.url);
  const watch=timeline();
  let result;
  globalThis.walkTime={...watch,mark(offset,at) {
    const frames=watch.present(offset,at);
    if (frames) result={names:this.names(),frames};
  }};
  registerHooks({load(url,context,next) {
    const data=next(url,context);
    if (url!==trace.href && url!==scheduler.href && url!==walk.href) return data;
    return {...data,source:captureSource(Buffer.from(data.source).toString(),url===trace.href?'trace':url===walk.href?'walk':'scheduler')};
  }});
  process.once('exit',code=>{
    if (!code && result) writeFileSync(output,JSON.stringify(result),{flag:'wx'});
  });
}

export function summarize({names,frames},{wasm,sample,movement}) {
  if (!names[1] || frames.length!==44 || sample.frames.length!==44)
    throw Error('incomplete timeline');
  const sum=list=>list.reduce((a,b)=>a+b,0);
  const round=x=>Math.round(x*1000)/1000;
  const rows=frames.map(({ms,switches,io,yield:y},i)=>{
    const elapsed=sum(Object.values(ms));
    const main=ms[1]??0,wait=ms.io??0,parked=ms.yield??0;
    const others=Object.entries(ms).filter(([id])=>id!=='1' && id!=='yield' && id!=='io');
    if (!Object.values(ms).every(n=>Number.isFinite(n) && n>=0) ||
        !(Math.abs(elapsed-sample.frames[i].elapsedUs/1000)<.001) ||
        ![switches,io,y].every(n=>Number.isSafeInteger(n) && n>=0))
      throw Error('unmatched walk interval '+i);
    const guest=sum(others.map(([,duration])=>duration));
    return {elapsed,main,guest,wait,parked,switches,waits:io,yields:y};
  });
  function totals(list) {
    const values=Object.keys(list[0]).map(key=>[key,round(sum(list.map(r=>r[key])))]);
    return {intervals:list.length,...Object.fromEntries(values),
      switchedIntervals:list.filter(r=>r.switches).length,
      mainOverBudget:list.filter(r=>r.main>1000/60).length};
  }
  return {mode:'Node simulated display, ms between Presents, one guest CPU',wasm,names,movement,
    walk:totals(rows),afterFirst:totals(rows.slice(1)),frames:frames.map(({ms,...rest})=>({
      ...rest,ms:Object.fromEntries(Object.entries(ms).map(([k,v])=>[k,round(v)]))
    }))};
}

if (process.argv[1]===fileURLToPath(import.meta.url)) {
  const [events,walk]=process.argv.slice(2).map(p=>JSON.parse(readFileSync(p,'utf8')));
  console.log(JSON.stringify(summarize(events,walk),null,2));
}
