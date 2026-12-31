import {inCode} from '../../web/host/indirect.mjs';

// Diagnostic-only driver. A successful one-block budget gives us the
// executed block and its actual successor, including register calls and
// tail jumps. Never pair PCs across host calls, scheduler turns or misses.
export function traceIndirect(w,audit,wasmSha256,{limit=65536,supplement}={}) {
  if (!wasmSha256 || wasmSha256!==audit.imports.wasmSha256) throw Error('wrong indirect audit build');
  const sites=new Map(audit.indirect.map(row=>[Number(row.block),Number(row.site)]));
  const pairs=new Map(),sample={edges:[],overflow:false};
  function record(block,target) {
    const site=sites.get(block);
    if (!site || !inCode(target)) return;
    const key=site*0x1000000+target;
    const edge=pairs.get(key);
    if (edge) {edge.hits++;return;}
    if (pairs.size>=limit) {sample.overflow=true;return;}
    const row={block,site,target,hits:1};
    pairs.set(key,row);
    sample.edges.push(row);
  }
  function run(budget) {
    while (budget-->0) {
      const result=w.run(1);
      if (result && !(result===3 && supplement?.(w.regs(),w.guest()))) return result;
      record(w.last()>>>0,w.pc()>>>0);
    }
    return 0;
  }
  return {driver:{...w,run,run_watched:undefined},sample};
}
