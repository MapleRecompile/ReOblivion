import {verifyWinMain} from './winmain.mjs';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';

try {
  const [{layout,imports,file},{instance}] = await Promise.all([
    fetch('/profile').then(r=>r.json()),WebAssembly.instantiateStreaming(fetch('/probe.wasm'),{})
  ]);
  const source={
    files:[file],
    async readAt(name,offset,size) {
      if (name!==file.path || offset!==0 || size!==file.bytes) throw Error('unexpected request');
      const r=await fetch('/template');
      if (!r.ok) throw Error('failed template read');
      return new Uint8Array(await r.arrayBuffer());
    }
  };
  const mount=mountReadOnly([{id:'base',source}],1);
  postMessage(await verifyWinMain(instance.exports,layout,imports,{mount},file.sha256));
} catch (e) { postMessage({error:String(e).slice(0,500)}); }
