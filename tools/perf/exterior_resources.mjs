// Node-only demand capture. Preserve normal ReadFile retries, the guest
// scheduler and music service. Log logical file ranges, never file data.
import {registerHooks} from 'node:module';
import {writeFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';

const output=process.env.REOBLIVION_RESOURCE_EVENTS;
if (output && process.argv[1]===fileURLToPath(new URL('../trace.mjs',import.meta.url))) {
  const host=new URL('../../web/host/runtime.mjs',import.meta.url);
  const walk=new URL('./walk_blocks.mjs',import.meta.url);
  const rows=[];
  let frame=-1;
  globalThis.resourceCapture={
    mark(n) { if (Number.isSafeInteger(n) && n>=0 && n<=44) frame=n; },
    watch(profile,w,imports,cpu,view) {
      const {mount}=profile;
      const read=Number(imports.find(r=>r.name==='ReadFile').stubVA);
      return {...profile,mount:{...mount,readAt(handle,offset,size) {
        const {path,bytes}=mount.info(handle);
        const count=cpu[8]===read?view.getUint32(cpu[4]+12,true):0;
        rows.push([frame,path,bytes,offset,size,count,w.last()>>>0]);
        return mount.readAt(handle,offset,size);
      }}};
    }
  };
  registerHooks({load(url,context,next) {
    const result=next(url,context);
    if (url!==host.href && url!==walk.href) return result;
    const [marker,code]=url===host.href
      ?['profile={...profile,saves};','profile=globalThis.resourceCapture.watch(profile,w,imports,cpu,view);']
      :['function present(offset,count,calls) {','globalThis.resourceCapture.mark(offset);'];
    const text=Buffer.from(result.source).toString();
    assert.equal(text.split(marker).length,2);
    return {...result,source:text.replace(marker,marker+code)};
  }});
  process.once('exit',code=>{
    if (!code && frame===44) writeFileSync(output,JSON.stringify(rows),{flag:'wx'});
  });
}
