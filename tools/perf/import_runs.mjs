// Node-only scheduler probe. Aggregate online, never persist guest arguments
// or the ordered stream. The normal runtime does not import this file.
import {registerHooks} from 'node:module';
import {fileURLToPath} from 'node:url';
import {writeFileSync} from 'node:fs';

const tiers=['refs','thread','errors','tls','critical'];
const groups=[
  ['InterlockedIncrement','InterlockedDecrement'],['GetCurrentThreadId'],
  ['GetLastError','SetLastError'],['TlsGetValue'],['EnterCriticalSection','LeaveCriticalSection']
];
const symbols=new Map(groups.flatMap((row,t)=>row.map(name=>['kernel32.dll!'+name,t])));
export function importRuns() {
  const frames=[];
  let active=false,boundary,pending=false;
  let entries=0,counts={},lengths=tiers.map(()=>0);
  const empty=()=>tiers.map(()=>({bins:{},ends:{}}));
  let first,hist=empty();
  let thread;
  function finish(i,reason) {
    const n=lengths[i];
    if (!n) return;
    const {bins,ends}=hist[i];
    bins[n]=(bins[n]??0)+1;
    ends[reason]=(ends[reason]??0)+1;
    lengths[i]=0;
  }
  function cut(reason) {
    if (active) for (let i=0;i<tiers.length;i++) finish(i,reason);
  }
  function before() {
    if (active) {
      if (pending) throw Error('unmatched driver entry');
      pending=true;
    }
  }
  function mark(offset) {
    if (boundary!==undefined || offset!==frames.length+Number(active)) throw Error('bad walk interval');
    boundary=offset;
  }
  function after(result) {
    if (active && pending) {
      entries++;
      if (thread!==undefined && thread!==result.thread) cut('thread');
      thread=result.thread;
      const tier=result.handled && result.reason===undefined?symbols.get(result.symbol):undefined;
      if (tier===undefined) cut('unsupported');
      else {
        counts[result.symbol]=(counts[result.symbol]??0)+1;
        for (let i=0;i<tiers.length;i++) {
          if (tier>i) finish(i,'unsupported');
          else lengths[i]++;
        }
      }
      pending=false;
    } else if (active) cut('idle');
    if (boundary!==undefined) {
      if (active) {
        cut('present');
        frames.push({entries,counts});
        if (frames.length===1) {first=hist;hist=empty();}
        entries=0;
        counts={};
      }
      active=boundary<44;
      boundary=undefined;
    }
  }
  function take() {
    if (active || pending || frames.length!==44) throw Error('incomplete walk probe');
    const named=rows=>Object.fromEntries(tiers.map((key,i)=>[key,rows[i]]));
    return {frames,first:named(first),steady:named(hist)};
  }
  return {before,after,cut,mark,take};
}

export function instrument(code,which) {
  const patches={
    scheduler:[['turns=0;\n  }',"turns=0; globalThis.importRuns.cut('select');\n  }"]],
    runtime:[
      ['const reason=w.run(budget);','globalThis.importRuns.before(); const reason=w.run(budget);'],
      ['const result=turn(blockBudget,',"if (!i) globalThis.importRuns.cut('caller'); const result=turn(blockBudget,"],
      ['observe?.(result);','globalThis.importRuns.after(result); observe?.(result);']
    ],
    walk:[['previous=clock?.();','previous=clock?.(); globalThis.importRuns.mark(offset);'],
          ['const now=clock();','const now=clock(); globalThis.importRuns.mark(offset);']]
  };
  for (const [old,next] of patches[which]) {
    if (code.split(old).length!==2) throw Error('unexpected '+which+' hook at '+old);
    code=code.replace(old,next);
  }
  return code;
}

const output=process.env.REOBLIVION_IMPORT_RUNS;
if (output && process.argv[1]===fileURLToPath(new URL('../trace.mjs',import.meta.url))) {
  const probe=importRuns();
  globalThis.importRuns=probe;
  const watched=new Map([['../../web/host/runtime.mjs','runtime'],['../../web/host/scheduler.mjs','scheduler'],
    ['./walk_blocks.mjs','walk']].map(([path,name])=>[new URL(path,import.meta.url).href,name]));
  registerHooks({load(url,context,next){
    const result=next(url,context);
    const which=watched.get(url);
    if (!which) return result;
    return {...result,source:instrument(Buffer.from(result.source).toString('utf8'),which)};
  }});
  process.on('exit',code=>{
    if (!code) writeFileSync(output,JSON.stringify(probe.take()),{flag:'wx'});
  });
}

export function summarize(rows,record) {
  if (rows.frames.length!==44 || record.sample.frames.length!==44 ||
      rows.frames.some((f,i)=>f.entries!==record.sample.frames[i].entries) ||
      record.movement.polls!==24) throw Error('walk coverage mismatch');
  const total=(values)=>values.reduce((a,b)=>a+b,0);
  const sum=(frames,key)=>total(frames.map(f=>f.counts[key]??0));
  for (const {name,count} of record.sample.calls.top) {
    if (symbols.has(name) && sum(rows.frames,name)!==count) throw Error('host count mismatch: '+name);
  }
  function phase(frames,hist) {
    const entries=total(frames.map(f=>f.entries));
    const counts=Object.fromEntries([...symbols.keys()].map(key=>[key,sum(frames,key)]));
    let supported=0;
    const results={};
    for (const [i,name] of tiers.entries()) {
      for (const [key,level] of symbols) if (level===i) supported+=counts[key];
      const {bins,ends}=hist[name];
      const runs=total(Object.values(bins));
      if (total(Object.values(ends))!==runs ||
          total(Object.entries(bins).map(([n,t])=>n*t))!==supported || supported>entries)
        throw Error('batch count mismatch: '+name);
      // At most one more entry can be folded into each batch: an immediate
      // unsupported stop, when both scheduler and outer limits still allow it.
      results[name]={supported,runs,bins,ends,mean:runs?+(supported/runs).toFixed(4):0,
        internal:supported-runs,includingNext:supported-runs+(ends.unsupported??0)};
    }
    return {intervals:frames.length,entries,counts,results};
  }
  return {mode:'Node simulated display, completed calls only; no timing',wasm:record.wasm,
    first:phase(rows.frames.slice(0,1),rows.first),steady:phase(rows.frames.slice(1),rows.steady)};
}

if (process.argv[1]===fileURLToPath(import.meta.url)) {
  const {readFileSync}=await import('node:fs');
  const [rows,record]=process.argv.slice(2).map(path=>JSON.parse(readFileSync(path,'utf8')));
  console.log(JSON.stringify(summarize(rows,record),null,2));
}
