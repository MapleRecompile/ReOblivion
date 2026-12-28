// Private child of tools.perf.worker_soak. Drain the trace before letting
// the acceptance runner close its second, disposable browser process.
import {spawn} from 'node:child_process';
import {writeFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {checkArgs} from './chrome_cpu.mjs';

export function recorder(prefix,send,finish) {
  const marks=[];
  let complete=false,started=false;
  function close(result) {
    if (complete) return;
    complete=true;
    finish(result);
  }
  return {
    start() {
      send({id:1,method:'Tracing.start',params:{transferMode:'ReportEvents',
        traceConfig:{includedCategories:['blink.user_timing'],excludedCategories:['*']}}});
    },
    receive({id,error,method,params}) {
      if (complete) return;
      if (error) return close({error:error.message});
      if (id===1) started=true;
      if (method==='Tracing.dataCollected') {
        for (const {pid,tid,ts,tts,name} of params.value) {
          if (!name?.startsWith(prefix)) continue;
          marks.push([Number(name.slice(prefix.length)),pid,tid,ts,tts]);
        }
      }
      if (method==='Tracing.tracingComplete')
        close(started && !params.dataLossOccurred?{marks}:{error:'incomplete trace'});
    },
    stop() {send({id:2,method:'Tracing.end'});}
  };
}

function launch([chrome,output,prefix,...args]) {
  checkArgs(args);
  if (!/^worker-[0-9a-f]{32}-$/.test(prefix)) throw Error('missing trial nonce');
  const child=spawn(chrome,[...args.slice(0,-1),'--remote-debugging-pipe',args.at(-1)],
    {stdio:['ignore','ignore','ignore','pipe','pipe']});
  let buffer='',ended=false,stopping=false;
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
    const parts=(buffer+chunk).split('\0');
    buffer=parts.pop();
    for (const line of parts) trace.receive(JSON.parse(line));
  });
  process.once('exit',()=>child.kill());
  function stop() {
    if (stopping) return;
    stopping=true;
    if (ended) child.kill();
    else trace.stop();
    setTimeout(()=>finish({error:'trace drain timed out'}),4000).unref();
    setTimeout(()=>child.kill('SIGKILL'),7500).unref();
  }
  process.on('SIGTERM',stop);
  process.on('SIGINT',stop);
  trace.start();
}

if (fileURLToPath(import.meta.url)===process.argv[1]) launch(process.argv.slice(2));
