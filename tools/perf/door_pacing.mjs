// Offline service-time model. No browser requests, guest delay or cache eviction.
// A cold set of unique, encoded pages becomes due together at the door.
import {createPacer} from '../../web/r2/pacing.mjs';
import {pathToFileURL} from 'node:url';
import {readFileSync} from 'node:fs';

export function simulate(demand,hints,{profile='balanced',rtt=80,lead=3000}={}) {
  if (!(rtt>0 && rtt<1000 && lead>=0 && lead<4000)) throw RangeError('invalid timing');
  let now=0,opened=false,ready=0,late=0,issued=0,wasted=0,peak=0,window=0;
  const pacer=createPacer({profile,clock:()=>now});
  const needed=new Map(demand),done=new Set(),active=new Map(),starts=[];
  if (!needed.size || needed.size!==demand.length) throw Error('expected unique demand');
  for (const [key,bytes] of hints)
    if (!pacer.enqueue(key,bytes,{priority:'prefetch',expires:4000})) break;
  let remaining=needed.size;
  while (remaining) {
    for (const [id,finish] of active) {
      if (finish>now) continue;
      active.delete(id);
      done.add(id);
      pacer.finish(id,true);
      if (needed.has(id)) remaining--;
    }
    if (!opened && now>=lead) {
      opened=true;
      for (const [id,bytes] of demand) {
        if (done.has(id)) {
          ready+=bytes;
          pacer.consume(id);
        } else {
          if (active.has(id)) late+=bytes;
          if (!pacer.enqueue(id,bytes,{priority:'blocking'})) throw Error('miss lost');
        }
      }
      // Promote late hits before dropping wrong guesses. Charge all bytes
      // for issued work even if a cancellation could save part of a page.
      pacer.clearHints();
    }
    if (!remaining) break;
    const {id,bytes,wakeAt}=pacer.poll();
    if (id) {
      active.set(id,now+rtt);
      if (!opened) {
        issued+=bytes;
        if (!needed.has(id)) wasted+=bytes;
      }
      while (starts.length && starts[0].time<=now-1000) window-=starts.shift().bytes;
      starts.push({time:now,bytes});
      window+=bytes;
      peak=Math.max(peak,window);
      continue;
    }
    const next=Math.min(opened?Infinity:lead,wakeAt??Infinity,...active.values());
    if (!Number.isFinite(next) || next<=now) throw Error('stalled door pacing');
    now=next;
  }
  // The full working set may already be available before the key press.
  if (!opened) ready=issued-wasted;
  return {serviceMs:Math.max(0,Math.round(now-lead)),prefetchBytes:issued,readyBytes:ready,
    lateBytes:late,unusedBytes:wasted,peakIssuedBytes1s:peak};
}

if (process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href) {
  const {demand,previous,adjacent,geometry,soundMesh}=JSON.parse(readFileSync(0,'utf8'));
  console.log(JSON.stringify([['economy',150],['balanced',80],['fast',30]].map(([profile,rtt])=>{
    const run=hints=>simulate(demand,hints,{profile,rtt});
    return {profile,rttMs:rtt,leadMs:3000,none:run([]),adjacent:run(adjacent),previous:run(previous),geometry:run(geometry),
      ...(soundMesh?{soundMesh:run(soundMesh)}:{})};
  })));
}
