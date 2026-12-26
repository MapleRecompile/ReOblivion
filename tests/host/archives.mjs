import {createRuntime} from '../../web/host/runtime.mjs';
import {previewPlugins} from '../../web/vfs/plugins.mjs';

// Amounts requested by the shipped executable at the default settings.
// Index extents and counts are independently cross-checked against S1.
export const archives=[
  ['Meshes',0xc0000,524,20182],['Textures - Compressed',0xc0000,1090,18041],
  ['Sounds',0x40000,376,1533],['Voices1',0x1b9000,6,33198],
  ['Voices2',0x24d000,6,44582],['Misc',0x40000,10,115]
].map(([name,bytes,folders,files])=>({path:'Data/Oblivion - '+name+'.bsa',bytes,folders,files}));

export async function verifyArchives(w,layout,imports,mount,master=true,throughWindow=false) {
  const check=(ok,why)=>{if (!ok) throw Error(why);};
  const positions=new Map(), seen=[];
  const measured={...mount,async readAt(h,pos,n) {
    const {path}=mount.info(h);
    const archive=archives.find(a=>a.path===path);
    if (!archive) return mount.readAt(h,pos,n);
    check(pos===(positions.get(path)??0) && pos+n<=archive.bytes && n<=131072,
      'nonsequential or excess read '+path+' '+pos+' '+n+' after '+positions.get(path));
    const bytes=await mount.readAt(h,pos,n);
    if (!pos) {
      const d=new DataView(bytes.buffer,bytes.byteOffset,bytes.length);
      const u=i=>d.getUint32(i,true);
      check(u(0)===0x415342 && u(4)===103 && u(8)===36 && u(16)===archive.folders &&
        u(20)===archive.files && path===archives[seen.length].path,'header '+path);
      seen.push(path);
    }
    positions.set(path,pos+n);
    return bytes;
  }};
  const pluginPlan=master?await previewPlugins(measured,['Oblivion.esm']):undefined;
  const messages=[];
  const services=throughWindow?[{words:n=>n==='DuplicateHandle'?7:undefined,
    call:()=>({pending:'window created'})}]:[{dll:'user32.dll',words:n=>n==='LoadIconA'?2:undefined,
    call:()=>({pending:'icon checkpoint'})}];
  const rt=createRuntime(w,{layout,imports,profile:{mount:measured,pluginPlan},services});
  let stop, waits=0;
  for (let i=0;i<2048;i++) {
    stop=rt.run({limit:2048,observe:throughWindow?r=>{
      if (r.callback) {
        check(r.symbol==='user32.dll!CreateWindowExA' && r.next===0x405b00 && r.depth===1,
          'unexpected guest callback');
        messages.push(r.args[1]);
      }
    }:undefined});
    if (stop.reason==='io') {
      waits++;
      const stack=rt.guest.slice(stop.esp,stop.esp+24);
      await stop.ready;
      check(w.pc()===stop.pc && rt.registers[4]===stop.esp &&
        stack.every((b,i)=>b===rt.guest[stop.esp+i]),'call changed while suspended');
    } else if (!['call-budget','budget'].includes(stop.reason)) break;
    if (globalThis.scheduler?.yield) await scheduler.yield();
    else if (typeof setImmediate==='function') await new Promise(r=>setImmediate(r));
    else await new Promise(r=>setTimeout(r,0));
  }
  const get=p=>rt.view.getUint32(p,true);
  if (throughWindow) {
    const {windows,callbackDepth,calls}=rt.stats();
    const win=windows[0];
    check(stop.reason==='window created' && stop.site===0x404bd0 && get(stop.esp)===0x404bdd &&
      windows.length===1 && win.visible && win.title==='Oblivion' && win.className==='Oblivion' &&
      win.clientWidth===320 && win.clientHeight===240 && win.thread===1 &&
      get(get(stop.esp+16)-12)===win.hwnd,'window registration or guest handle');
    check(callbackDepth===0 && messages.join(',')==='36,129,131,1,24,5,3' &&
      calls['user32.dll!DefWindowProcA']===messages.length &&
      calls['user32.dll!CreateWindowExA']===1,'window callback coverage');
  } else check(stop.reason==='icon checkpoint' && stop.site===0x40e33d && get(stop.esp)===0x40e369 &&
    get(stop.esp+4)===0x400000 && get(stop.esp+8)===101,'LoadIconA '+stop.reason);
  check(archives.every(a=>positions.get(a.path)===a.bytes),'archive coverage');
  const {calls,readFiles,searchHandles}=rt.stats();
  for (const name of ['FindFirstFileA','FindClose','FileTimeToLocalFileTime','FileTimeToSystemTime'])
    check(calls['kernel32.dll!'+name]===6,'wrong count '+name);
  const archiveBytes=archives.reduce((n,a)=>n+a.bytes,0);
  check(!searchHandles && readFiles.read===archiveBytes+(master?14:0),'leaked search or wrong transfer');
  return {stop:throughWindow?'DuplicateHandle':'LoadIconA',
    ...throughWindow?{callbacks:messages.length,client:[320,240]}:{},archives:seen.length,archiveBytes,waits,pluginListBytes:readFiles.read-archiveBytes};
}
