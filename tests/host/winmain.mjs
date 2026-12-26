import {createRuntime} from '../../web/host/runtime.mjs';

// Reused unchanged by Node and the Chrome worker. Stop before the first
// window lookup even when later runtime versions supply a USER32 service.
export async function verifyWinMain(w,layout,imports,profile,digest) {
  function check(ok,why) { if (!ok) throw Error(why); }
  const services=[{dll:'user32.dll',words:n=>n==='FindWindowA'?2:undefined,
    call:()=>({pending:'window checkpoint'})}];
  const rt=createRuntime(w,{layout,imports,services,profile});
  const get=p=>rt.view.getUint32(p,true);
  let waits=0,stop,entry=false;
  // CRT calls WinMain at 0096433B. Preserve the real guest stack evidence.
  for (let i=0;i<2048;i++) {
    stop=rt.run({limit:2048,observe(event) {
      if (event.symbol==='kernel32.dll!GetPrivateProfileIntA' && event.site===0x40dc7e) {
        // Four profile arguments + return, four saved registers, 0x6a8 local bytes.
        const sp=event.esp+20+16+0x6a8;
        check(get(sp)===0x964340 && get(sp+4)===0x400000 && get(sp+8)===0 &&
              get(sp+16)===10,'WinMain caller and arguments');
        entry=event.handled && event.eax===1;
      }
    }});
    if (stop.reason==='io') {
      waits++;
      check(stop.symbol==='kernel32.dll!CopyFileA' && get(stop.esp)===0x40decf,'wrong file request');
      const stack=rt.guest.slice(stop.esp,stop.esp+16);
      await stop.ready;
      check(w.pc()===stop.pc && rt.registers[4]===stop.esp &&
        stack.every((n,j)=>n===rt.guest[stop.esp+j]),'pending stack changed');
      check(!rt.profileIni(),'early write before guest resume');
      continue;
    }
    if (!['budget','call-budget'].includes(stop.reason)) break;
    if (globalThis.scheduler?.yield) await scheduler.yield();
    else if (typeof setImmediate==='function') await new Promise(r=>setImmediate(r));
    else await new Promise(r=>setTimeout(r,0));
  }
  check(entry && stop.reason==='window checkpoint' && stop.site===0x40e035,'WinMain '+stop.reason);
  const name=get(stop.esp+4);
  check(get(stop.esp)===0x40e042 && get(stop.esp+8)===0 &&
        new TextDecoder().decode(rt.guest.subarray(name,name+9))==='Oblivion\0','window arguments');
  const ini=rt.profileIni();
  const sha=[...new Uint8Array(await crypto.subtle.digest('SHA-256',ini))]
    .map(v=>v.toString(16).padStart(2,'0')).join('');
  const calls=rt.stats().calls;
  check(sha===digest && waits===1 && calls['kernel32.dll!CopyFileA']===1,'profile contents');
  check(calls['kernel32.dll!DeleteFileA']===6 && calls['shell32.dll!SHGetFolderPathA']===2,'profile paths');
  return {entry:'0040DC50',stop:'FindWindowA',templateBytes:ini.length,waits,
    handled:Object.values(calls).reduce((n,v)=>n+v,0),distinct:Object.keys(calls).length};
}
