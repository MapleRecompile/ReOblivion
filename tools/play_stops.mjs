import {inCode,inTable} from '../web/host/indirect.mjs';
import {mkdir,writeFile} from 'node:fs/promises';
import {join} from 'node:path';

const address=n=>Number.isInteger(n) && n>=0 && n<=0xffffffff;
const hex=n=>'0x'+n.toString(16).padStart(8,'0');

// No request-derived paths, registers, heap bytes, or free-form error strings.
// These are observations for aot_gaps, never inputs to the translator.
export function playStops(directory,{profile,wasm}) {
  const wasmSha256=wasm.sha256;
  if (profile!=='tes4-1.0.228-cb6aa2fb' || !/^[0-9a-f]{64}$/.test(wasmSha256))
    throw Error('invalid player build');
  const seen=new Set();
  return async event=>{
    if (event?.reason!=='unmapped' || event.wasmSha256!==wasmSha256 ||
        !address(event.pc) || !address(event.site)) return 400;
    const pc=hex(event.pc);
    const stop={reason:'unmapped',pc,site:hex(event.site)};
    let key=pc;
    if (event.returnPC!==undefined) {
      if (!inCode(event.returnPC)) return 400;
      stop.returnPC=hex(event.returnPC);
      key+='-'+stop.returnPC;
    }
    if (event.candidates!==undefined) {
      if (!Array.isArray(event.candidates) || event.candidates.length>4) return 400;
      stop.candidates=[];
      for (const c of event.candidates) {
        if (!inTable(c?.base,c?.offset)) return 400;
        stop.candidates.push({base:hex(c.base),offset:c.offset});
        key+='-'+hex(c.base)+'_'+c.offset;
      }
    }
    if (seen.has(key)) return 204;
    if (seen.size>=256) return 429;
    seen.add(key);
    try {
      const trace={profile,wasmSha256,stop};
      await mkdir(directory,{recursive:true,mode:0o700});
      await writeFile(join(directory,wasmSha256+'-'+key+'.json'),JSON.stringify(trace,null,2)+'\n',
        {flag:'wx',mode:0o600});
      return 201;
    } catch (e) {
      if (e.code==='EEXIST' && e.syscall==='open') return 204;
      seen.delete(key);
      throw e;
    }
  };
}
