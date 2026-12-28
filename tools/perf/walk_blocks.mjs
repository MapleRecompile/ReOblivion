// Load only for a dedicated Node trace. Keep the normal menu watch driver
// and all real stop budgets, splitting runs only between the two Presents.
import {registerHooks} from 'node:module';
import {fileURLToPath} from 'node:url';
import {sceneBlocks} from './scene_blocks.mjs';
import {hostCalls} from './host_calls.mjs';

export function walkBlocks(driver,period=128,clock,skip=0) {
  if (![0,1].includes(skip)) throw RangeError('invalid warmup');
  const counts=new Map(),intervals=[];
  let frameEntries=0,samples=0;
  const sampler=clock?null:sceneBlocks(driver,period,true,pc=>{
    if (!counts.has(pc)) counts.set(pc,new Uint32Array(44-skip));
    counts.get(pc)[frames]++;
    samples++;
  });
  let previous,before,entries=0,draws=0,frames=0,done=false;
  const run=n=>{
    if (!before || done) return driver.run(n);
    entries++;
    frameEntries++;
    return sampler?sampler.run(n):driver.run(n);
  };
  function present(offset,count,calls) {
    if (!Number.isFinite(offset) || done) return;
    if (!before && skip && offset===0) return;
    offset-=skip;
    if (!before) {
      if (offset!==0) throw Error('missing walk start');
      before=calls();
      previous=clock?.();
      return;
    }
    if (offset!==++frames) throw Error('non-consecutive walk frame');
    draws+=count;
    const row={entries:frameEntries,draws:count};
    if (clock) {
      const now=clock();
      row.elapsedUs=Math.round((now-previous)*1000);
      previous=now;
    } else row.samples=samples;
    intervals.push(row);
    frameEntries=samples=0;
    if (frames===44-skip) {
      done=true;
      const result={frames:intervals,entries,draws,intervals:frames,calls:hostCalls(before,calls())};
      if (!sampler) return result;
      const snapshot=sampler.snapshot();
      const distribution=snapshot.blocks.slice(0,8).map(({pc})=>({pc,hits:[...counts.get(Number(pc))]}));
      return {...snapshot,distribution,...result};
    }
  }
  return {driver:{...driver,run},present};
}

export function instrument(code,timed=false,steady=false) {
  if (timed && steady) throw Error('select timing or steady-state sampling');
  const edits=[
    ['const runtime=createRuntime(driver,',`const walkProbe=walkBlocks(driver${timed?',128,()=>performance.now()':steady?',128,undefined,1':''});
const runtime=createRuntime(walkProbe.driver,`],
    ['player.present(runtime,index);',`player.present(runtime,index);
          build.walkBlocks??=walkProbe.present(index-player.quest.controlsAt-build.escape?.exterior?.down,
            draws,()=>runtime.stats().calls);`]
  ];
  for (const [old,replacement] of edits) {
    if (code.split(old).length!==2) throw Error('unexpected trace source: '+old);
    code=code.replace(old,replacement);
  }
  return "import {walkBlocks} from './perf/walk_blocks.mjs';\n"+code;
}

const trace=new URL('../trace.mjs',import.meta.url);
if (process.argv[1]===fileURLToPath(trace)) {
  const timing=process.env.REOBLIVION_WALK_TIMING;
  const steady=process.env.REOBLIVION_WALK_STEADY;
  if (timing || steady) process.argv[2]=timing || steady;
  registerHooks({load(url,context,next) {
    const result=next(url,context);
    if (url!==trace.href) return result;
    return {...result,source:instrument(Buffer.from(result.source).toString('utf8'),!!timing,!!steady)};
  }});
}
