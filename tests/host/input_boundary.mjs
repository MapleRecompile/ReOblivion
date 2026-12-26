import {createRuntime} from '../../web/host/runtime.mjs';
import {previewPlugins} from '../../web/vfs/plugins.mjs';

export async function verifyInput(w,layout,imports,mount,master=true) {
  const check=(v,msg)=>{if (!v) throw Error(msg);};
  const pluginPlan=master?await previewPlugins(mount,['Oblivion.esm']):undefined;
  const services=[{dll:'dsound.dll',words:n=>n==null || n==='#11'?3:undefined,
    call:()=>({pending:'sound checkpoint'})}];
  const rt=createRuntime(w,{layout,imports,services,profile:{mount,pluginPlan}});
  const get=p=>rt.view.getUint32(p,true);
  const types=[],results=[];
  let stop,pointer;
  for (let i=0;i<2048;i++) {
    stop=rt.run({limit:2048,observe(r) {
      if (r.symbol==='dinput8.dll!DirectInput8Create') {
        check(r.handled && r.eax===0,'DirectInput8Create failed');
        pointer=get(r.esp+16);
      }
      if (!r.symbol?.startsWith('@com!')) return;
      if (r.callback) {
        check(r.next===0x403ad0 && r.depth===1 && get(r.args[0])===580,'invalid enumeration');
        types.push(get(r.args[0]+36));
      } else {
        check(r.handled && r.eax===0,'input call failed '+r.symbol+' '+r.eax);
        results.push(r.symbol.split('.')[1]);
      }
    }});
    if (stop.reason==='io') await stop.ready;
    else if (!['budget','call-budget'].includes(stop.reason)) break;
    if (globalThis.scheduler?.yield) await scheduler.yield();
    else if (typeof setImmediate==='function') await new Promise(r=>setImmediate(r));
    else await new Promise(r=>setTimeout(r,0));
  }
  check(stop.reason==='sound checkpoint' && stop.symbol==='dsound.dll!#11' &&
    stop.site===0x6a1e36 && get(stop.esp)===0x694a3a && get(stop.esp+4)===0 &&
    get(stop.esp+8)>=0x9000000 && get(stop.esp+12)===0,'unexpected stop '+stop.reason+' '+stop.symbol);
  const {com,input,windows,callbackDepth}=rt.stats();
  check(types.join(',')==='530,1043' && !callbackDepth,'device callback sequence');
  check(results.join(',')==='EnumDevices,CreateDevice,SetCooperativeLevel,SetDataFormat,SetProperty,'+
    'CreateDevice,GetCapabilities,SetCooperativeLevel,SetDataFormat','input call order '+results);
  const [kb,mouse]=input;
  check(com.length===3 && com.every(o=>o.refs===1) && get(pointer)===com[0].ptr &&
    get(pointer+0x24)===kb.ptr && get(pointer+0x28)===mouse.ptr,'guest device fields');
  check(kb.kind==='keyboard' && kb.format===256 && kb.capacity===32 && kb.flags===21 &&
    mouse.kind==='mouse' && mouse.format===20 && mouse.flags===5 &&
    input.every(o=>o.hwnd===windows[0].hwnd && !o.active),'input configuration');
  return {stop:'dsound.dll!#11',callbacks:types.length,methods:results.length,
    keyboardBytes:kb.format,keyboardBuffer:kb.capacity,mouseBytes:mouse.format};
}
