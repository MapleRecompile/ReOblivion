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
    if (seen.has(pc)) return 204;
    if (seen.size>=256) return 429;
    seen.add(pc);
    try {
      const trace={profile,wasmSha256,stop:{reason:'unmapped',pc,site:hex(event.site)}};
      await mkdir(directory,{recursive:true,mode:0o700});
      await writeFile(join(directory,wasmSha256+'-'+pc+'.json'),JSON.stringify(trace,null,2)+'\n',
        {flag:'wx',mode:0o600});
      return 201;
    } catch (e) {
      if (e.code==='EEXIST' && e.syscall==='open') return 204;
      seen.delete(pc);
      throw e;
    }
  };
}
