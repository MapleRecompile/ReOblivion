import {createRuntime} from '../../web/host/runtime.mjs';
import {previewPlugins} from '../../web/vfs/plugins.mjs';

export const meshes='Data/Oblivion - Meshes.bsa';

// Stop on the successful header path, before constructing the directory array.
// This remains a stable checkpoint when later callbacks are translated.
export async function verifyArchive(w,layout,imports,mount,master=true) {
  function check(ok,why) { if (!ok) throw Error(why); }
  const pluginPlan=master?await previewPlugins(mount,['Oblivion.esm']):undefined;
  const rt=createRuntime(w,{layout,imports,profile:{mount,pluginPlan}});
  const get=p=>rt.view.getUint32(p,true);
  let pools=0,archive,waits=0;
  for (let i=0;i<2048;i++) {
    const stop=rt.run({limit:2048,observe(r) {
      if (r.site===0x402323 && r.symbol==='kernel32.dll!VirtualAlloc' && r.eax) pools++;
    }});
    if (stop.reason==='io') {
      waits++;
      const stack=rt.guest.slice(stop.esp,stop.esp+24);
      await stop.ready;
      check(w.pc()===stop.pc && rt.registers[4]===stop.esp &&
        stack.every((n,j)=>rt.guest[stop.esp+j]===n),'pending I/O changed stack');
      if (stop.symbol==='kernel32.dll!CopyFileA') continue;
      check(stop.symbol==='kernel32.dll!ReadFile' && stop.site===0x96f542 &&
        get(stop.esp+12)===262144,'unexpected archive read');
      const data=get(stop.esp+8), count=get(stop.esp+16);
      const result=rt.step();
      check(result.handled && result.eax===1 && get(count)===262144,'read completion');
      check(get(data)===0x415342 && get(data+4)===103 && get(data+16)===524,'mesh header');
      archive=data;
      break;
    }
    check(['budget','call-budget'].includes(stop.reason),'startup '+stop.reason);
    if (globalThis.scheduler?.yield) await scheduler.yield();
    else if (typeof setImmediate==='function') await new Promise(r=>setImmediate(r));
    else await new Promise(r=>setTimeout(r,0));
  }
  check(archive && pools===24 && waits===2,'startup coverage');
  for (let i=0;i<20000 && w.pc()!==0x42d211;i++) {
    const event=rt.step(1);
    check(event.handled || event.reason==='budget','header '+event.reason);
  }
  check(w.pc()===0x42d211 && rt.registers[3]===get(archive+16) && rt.registers[7]!==0,
        'guest folder count or allocation');
  const {calls,readFiles,registry}=rt.stats();
  check(calls['kernel32.dll!GetPrivateProfileIntA']===305 &&
        calls['kernel32.dll!GetPrivateProfileStringA']===277,'INI coverage');
  check(calls['advapi32.dll!RegOpenKeyExA']===1 && calls['advapi32.dll!RegCloseKey']===1 &&
        registry.handles===0,'registry lifetime');
  check(readFiles.opens===(master?2:1) && readFiles.read===262144+(master?14:0),'file coverage');
  return {stop:'0042D211',pools,waits,folders:get(archive+16),archiveBytes:262144,
    pluginListBytes:readFiles.read-262144};
}
