// Register before walk_blocks.mjs. Its Present hook records the interval
// before afterPresent changes the next interval's driver.
import {registerHooks} from 'node:module';
import {fileURLToPath} from 'node:url';

export function pairedDriver(core,pattern) {
  if (!['ABBA','BAAB'].includes(pattern) || !core.run_prefix) throw Error('bad pairing');
  let activeRun=core.run, launched=0;
  const w={...core,run(n){launched++;return activeRun(n)}};
  const kernels={A:core.run_prefix,B:core.run};
  const counts=[],warmup=4;
  function afterPresent(offset,sample) {
    if (!Number.isInteger(offset)||offset<0||offset>44) return;
    if (offset>0) counts.push(launched);
    launched=0;
    if (offset===44) {
      if (counts.length!==44||counts.some((c,i)=>!c||c!==sample.frames[i].entries))
        throw Error('unaccounted entry');
      sample.pattern=pattern;
      if (core.caller_count) sample.callerCounts=Array.from({length:4},(_,i)=>core.caller_count(i));
      activeRun=core.run;
    } else activeRun=offset<warmup?core.run:kernels[pattern[(offset-warmup)%pattern.length]];
  }
  return {w,afterPresent};
}

const trace=new URL('../trace.mjs',import.meta.url);
if (process.argv[1]===fileURLToPath(trace)) {
  registerHooks({load(url,context,next){
    const result=next(url,context);
    if (url!==trace.href) return result;
    const start='const {instance:{exports:w}}=await WebAssembly.instantiate(binary,{});';
    const patch=`const {instance:{exports:core}}=await WebAssembly.instantiate(binary,{});
const {w,afterPresent}=pairedDriver(core,process.env.REOBLIVION_WALK_PAIR);`;
    const mark='player.present(runtime,index);';
    let code=Buffer.from(result.source).toString();
    if (code.split(start).length!==2||code.split(mark).length!==2) throw Error('unexpected trace');
    code=code.replace(start,patch).replace(mark,mark+'afterPresent(index-player.quest.controlsAt-build.escape?.exterior?.down,build.walkBlocks);');
    return {...result,source:"import {pairedDriver} from './perf/paired_walk.mjs';\n"+code};
  }});
}
