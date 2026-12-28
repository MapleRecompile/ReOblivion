// Register *before* walk_blocks.mjs for a --count build. This diagnostic
// writes only to its two private counter rows. Discard its timing data.
import {registerHooks} from 'node:module';
import {fileURLToPath} from 'node:url';

export function instrumentStrings(code) {
  const mark='player.present(runtime,index);';
  if (code.split(mark).length!==2) throw Error('unexpected trace source');
  return code.replace(mark,mark+`
    {
      const offset=index-player.quest.controlsAt-build.escape?.exterior?.down;
      if (offset===0 || offset===1 || offset===44) {
        const counts=new Uint32Array(w.memory.buffer,w.prefix_counts(),36);
        (build.prefixHist??=[]).push([...counts]);
        counts.fill(0);
        if (offset===44) build.walkBlocks.prefixHist=build.prefixHist;
      }
    }
  `);
}

const trace=new URL('../trace.mjs',import.meta.url);
if (process.argv[1]===fileURLToPath(trace)) {
  registerHooks({load(url,context,next) {
    const result=next(url,context);
    if (url!==trace.href) return result;
    return {...result,source:instrumentStrings(Buffer.from(result.source).toString('utf8'))};
  }});
}
