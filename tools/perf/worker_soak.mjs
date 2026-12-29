// Private child of tools.perf.worker_soak. Drain the trace before letting
// the acceptance runner close its second, disposable browser process.
import {spawn} from 'node:child_process';
import {writeFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {checkArgs} from './chrome_cpu.mjs';

// Collect only a fixed category, thread identity and span. Never retain
// event payloads, script names or unrelated user-timing labels.
export function engineKind(name) {
  if (/^(?:V8\.GC|V8\.MinorGC|V8\.MajorGC|MinorGC|MajorGC|V8\.CollectGarbage)/i.test(name)) return 'gc';
  if (/^(?:v8[.:])?wasm.*(?:compile|tier|optimiz)/i.test(name)) return 'wasm';
  if (/^v8[.:].*(?:deopt|compile|optimiz)/i.test(name)) return 'jit';
}
export function recorder(prefix,send,finish) {
  const engine=prefix.startsWith('worker-v8-');
  const marks=[],spans=[],begins=new Map();
  let complete=false,started=false;
  function close(result) {
    if (complete) return;
    complete=true;
    finish(result);
  }
  return {
    start() {
      send({id:1,method:'Tracing.start',params:{transferMode:'ReportEvents',
        traceConfig:{includedCategories:engine?['blink.user_timing','v8','disabled-by-default-v8.gc']:['blink.user_timing'],
          ...(engine?{traceBufferSizeInKb:131072}:{}),excludedCategories:['*']}}});
    },
    receive({id,error,method,params}) {
      if (complete) return;
      if (error) return close({error:error.message});
      if (id===1) started=true;
      if (method==='Tracing.dataCollected') {
        for (const {pid,tid,ts,tts,name,ph,dur,cat} of params.value) {
          if (name?.startsWith(prefix)) {
            marks.push([Number(name.slice(prefix.length)),pid,tid,ts,tts]);
          } else if (engine && cat?.includes('v8')) {
            const kind=engineKind(name);
            if (kind && ph==='X' && dur>0) spans.push([pid,tid,ts,ts+dur,kind]);
            if (ph==='B') {
              if (!begins.has(tid)) begins.set(tid,[]);
              begins.get(tid).push([pid,ts,kind]);
            } else if (ph==='E') {
              const begin=begins.get(tid)?.pop();
              if (begin?.[2] && begin[0]===pid && begin[1]<ts)
                spans.push([pid,tid,begin[1],ts,begin[2]]);
            }
          }
        }
      }
      if (method==='Tracing.tracingComplete')
        close(started && !params.dataLossOccurred?{marks,...(engine?{spans:spans.filter(
          ([pid,tid])=>pid===marks[0]?.[1] && tid===marks[0]?.[2])}:{})}:{error:'incomplete trace'});
    },
    stop() {send({id:2,method:'Tracing.end'});}
  };
}

function launch([chrome,output,prefix,...args]) {
  checkArgs(args);
  if (!/^worker-(?:v8-)?[0-9a-f]{32}-$/.test(prefix)) throw Error('missing trial nonce');
  const child=spawn(chrome,[...args.slice(0,-1),'--remote-debugging-pipe',args.at(-1)],
    {stdio:['ignore','ignore','ignore','pipe','pipe']});
  let chunks=[],ended=false,stopping=false;
  function finish(result) {
    if (ended) return;
    ended=true;
    writeFileSync(output,JSON.stringify(result),{flag:'wx'});
    if (stopping) child.kill();
  }
  const trace=recorder(prefix,data=>child.stdio[3].write(JSON.stringify(data)+'\0'),finish);
  child.stdio[3].on('error',()=>finish({error:'trace command pipe closed'}));
  child.stdio[4].on('error',()=>finish({error:'trace response pipe closed'}));
  child.stdio[4].setEncoding('utf8').on('data',chunk=>{
    const parts=chunk.split('\0');
    for (let i=0;i<parts.length-1;i++) {
      chunks.push(parts[i]);
      const message=JSON.parse(chunks.join(''));
      trace.receive(message);
      if (prefix.startsWith('worker-v8-') && message.id===1 && !message.error)
        writeFileSync(output+'.armed','ready',{flag:'wx'});
      chunks=[];
    }
    chunks.push(parts.at(-1));
  });
  process.once('exit',()=>child.kill());
  function stop() {
    if (stopping) return;
    stopping=true;
    if (ended) child.kill();
    else trace.stop();
    setTimeout(()=>finish({error:'trace drain timed out'}),7500).unref();
    setTimeout(()=>child.kill('SIGKILL'),9000).unref();
  }
  process.on('SIGTERM',stop);
  process.on('SIGINT',stop);
  if (prefix.startsWith('worker-v8-')) process.once('SIGUSR2',()=>trace.start());
  else trace.start();
}

if (fileURLToPath(import.meta.url)===process.argv[1]) launch(process.argv.slice(2));
