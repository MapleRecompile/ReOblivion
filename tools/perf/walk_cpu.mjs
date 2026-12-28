// Attach a local inspector only while the real paced driver walks outside.
// Keep only exclusive leaf counts. No trace records, stacks or local URLs.
import {Session} from 'node:inspector';
import {registerHooks} from 'node:module';
import {fileURLToPath} from 'node:url';

export function leaf({functionName:name,url}) {
  if (/^wasm:\/\/wasm\/oblivion\.wasm-/.test(url)) {
    const label=name.split('(')[0];
    const match=/^(unit|zone|fn)_([0-9a-f]{8})$/.exec(label);
    if (match) return [match[1],match[2]];
    if (['run','dispatch','region'].includes(label)) return ['router',label];
    return ['wasm',/^[a-zA-Z0-9_:<> ]{1,80}$/.test(label)?label:'other'];
  }
  if (name==='(idle)') return ['idle','idle'];
  if (name==='(garbage collector)') return ['gc','gc'];
  if (url.startsWith('wasm:')) return ['otherWasm','otherWasm'];
  if (!url.startsWith('file:')) return ['engine','engine'];
  const mod=url.split('/').at(-1);
  return ['js',/^[\w.-]+\.m?js$/.test(mod)?mod:'other'];
}

export function summarize(profile) {
  const {samples,nodes,timeDeltas}=profile;
  if (!samples.length || samples.length!==timeDeltas.length) throw Error('missing CPU samples');
  const ids=new Map(nodes.map(n=>[n.id,leaf(n.callFrame)]));
  const rows=new Map();
  let gaps=0;
  for (let i=0;i<samples.length;i++) {
    const [kind,name]=ids.get(samples[i]);
    const key=kind+'/'+name;
    const row=rows.get(key)??[kind,name,0,0];
    row[i<samples.length/2?2:3]++;
    rows.set(key,row);
    if (timeDeltas[i]>1000) gaps++;
  }
  return {samples:samples.length,gaps,rows:[...rows.values()].sort((a,b)=>b[2]+b[3]-a[2]-a[3])};
}

export function windowProbe(interval,save) {
  if (!Number.isSafeInteger(interval) || (interval!==0 && interval<50) || interval>1000) throw Error('bad sampling interval');
  let session,before,start,offset=4;
  return n=>{
    if (!(n>=4 && n<=44)) return;
    if (n!==offset++) throw Error('nonconsecutive Present');
    if (n===4) {
      if (interval) {
        session=new Session();
        session.connect();
        session.post('Profiler.enable');
        session.post('Profiler.setSamplingInterval',{interval});
        session.post('Profiler.start');
      }
      before=process.threadCpuUsage();
      start=performance.now();
    }
    if (n!==44) return;
    const elapsedUs=Math.round(1000*(performance.now()-start));
    const {user,system}=process.threadCpuUsage(before);
    const meta={node:process.version,interval,elapsedUs,cpuUs:user+system};
    if (!interval) return save(meta);
    let data;
    session.post('Profiler.stop',(err,result)=>{
      if (!err) data=result.profile;
    });
    session.disconnect();
    if (!data) throw Error('missing synchronous CPU profile');
    save({...meta,...summarize(data)});
  };
}

export function instrument(code) {
  const mark='player.present(runtime,index);';
  if(code.split(mark).length!==2) throw Error('unexpected trace present');
  return "import {windowProbe} from './perf/walk_cpu.mjs';\n"+
    "import {writeFileSync as saveProfile} from 'node:fs';\n"+
    "const cpuPresent=windowProbe(Number(process.env.REOBLIVION_CPU_INTERVAL),r=>"+
    "saveProfile(process.env.REOBLIVION_CPU_SUMMARY,JSON.stringify(r),{flag:'wx'}));\n"+
    code.replace(mark,mark+'cpuPresent(index-player.quest.controlsAt-build.escape?.exterior?.down);');
}
const trace=new URL('../trace.mjs',import.meta.url);
if(process.argv[1]===fileURLToPath(trace)) {
  registerHooks({load(url,context,next) {
    const result=next(url,context);
    if(url!==trace.href) return result;
    return {...result,source:instrument(Buffer.from(result.source).toString('utf8'))};
  }});
}
