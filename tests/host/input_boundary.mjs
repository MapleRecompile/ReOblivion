import {createRuntime} from '../../web/host/runtime.mjs';
import {previewPlugins} from '../../web/vfs/plugins.mjs';

export async function verifyInput(w,layout,imports,mount,master=true,throughAudio=false) {
  const check=(v,msg)=>{if (!v) throw Error(msg);};
  const pluginPlan=master?await previewPlugins(mount,['Oblivion.esm']):undefined;
  const services=throughAudio?[{dll:'ole32.dll',words:n=>n==='CoInitialize'?1:undefined,
    call:()=>({pending:'listener checkpoint'})}]:[{dll:'dsound.dll',words:n=>n==='#11'?3:undefined,
    call:()=>({pending:'sound checkpoint'})}];
  const rt=createRuntime(w,{layout,imports,services,profile:{mount,pluginPlan}});
  const get=p=>rt.view.getUint32(p,true);
  const types=[],results=[],audio=[];
  let stop,pointer;
  for (let i=0;i<2048;i++) {
    stop=rt.run({limit:2048,observe(r) {
      if (r.symbol==='dinput8.dll!DirectInput8Create') {
        check(r.handled && r.eax===0,'DirectInput8Create failed');
        pointer=get(r.esp+16);
      }
      if (!r.symbol?.startsWith('@com!')) return;
      if (r.symbol.startsWith('@com!IDirectSound')) {
        const expected=r.site===0x694ace?0x80070057:0;
        check(r.handled && r.eax===expected,'sound result '+r.symbol);
        if (expected) check(get(get(r.esp+8))===0,'invalid caps length not observed');
        audio.push(r.symbol.split('.')[1]);
        return;
      }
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
  if (throughAudio) {
    const {sound,calls}=rt.stats();
    const dev=sound[0];
    check(stop.reason==='listener checkpoint' && get(stop.esp)===0x694bc5 &&
      get(stop.esp+4)===0 && calls['dsound.dll!#11']===1,'unexpected stop '+stop.reason);
    check(audio.join(',')==='SetCooperativeLevel,GetCaps,GetCaps,CreateSoundBuffer,QueryInterface,'+
      'SetPosition,SetRolloffFactor','audio sequence '+audio);
    check(dev.level===2 && dev.flags===0x91 && dev.primary===get(rt.registers[6]+4) &&
      dev.listener.Position.every(x=>x===Math.fround(3.4028234663852886e38)) &&
      dev.listener.RolloffFactor[0]===4,'listener state');
  } else check(stop.reason==='sound checkpoint' && stop.symbol==='dsound.dll!#11' &&
    stop.site===0x6a1e36 && get(stop.esp)===0x694a3a && get(stop.esp+4)===0 &&
    get(stop.esp+8)>=0x9000000 && get(stop.esp+12)===0,'unexpected stop '+stop.reason+' '+stop.symbol);
  const {com,input,windows,callbackDepth}=rt.stats();
  check(types.join(',')==='530,1043' && !callbackDepth,'device callback sequence');
  check(results.join(',')==='EnumDevices,CreateDevice,SetCooperativeLevel,SetDataFormat,SetProperty,'+
    'CreateDevice,GetCapabilities,SetCooperativeLevel,SetDataFormat','input call order '+results);
  const [kb,mouse]=input;
  check(com.length===(throughAudio?6:3) && com.slice(0,3).every(o=>o.refs===1) && get(pointer)===com[0].ptr &&
    get(pointer+0x24)===kb.ptr && get(pointer+0x28)===mouse.ptr,'guest device fields');
  check(kb.kind==='keyboard' && kb.format===256 && kb.capacity===32 && kb.flags===21 &&
    mouse.kind==='mouse' && mouse.format===20 && mouse.flags===5 &&
    input.every(o=>o.hwnd===windows[0].hwnd && !o.active),'input configuration');
  return {stop:stop.symbol,...throughAudio?{audioMethods:audio.length}:{},callbacks:types.length,methods:results.length,
    keyboardBytes:kb.format,keyboardBuffer:kb.capacity,mouseBytes:mouse.format};
}
