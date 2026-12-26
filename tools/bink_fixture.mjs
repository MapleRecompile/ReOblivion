// Opt-in diagnostic only. No successful sound backend, movie handle, frame,
// audio output or video read. Do not bind this provider in the player.
import {relative} from '../web/vfs/readonly.mjs';

export function unavailableBink(w,imports) {
  const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
  const dll='binkw32.dll',events=[];
  const callback=imports.find(i=>i.dll===dll && i.name==='_BinkOpenDirectSound@4');
  const address=Number(callback?.stubVA);
  if (!address || callback.stackWords!==1) throw Error('missing Bink sound callback');
  const words=n=>n==='_BinkSetSoundSystem@8' || n==='_BinkOpen@8'?2:undefined;
  function call(name,[ptr,arg],thread) {
    if (events.length>=64) return {pending:'Bink diagnostic event limit'};
    if (name==='_BinkSetSoundSystem@8') {
      if (ptr!==address || arg) return {pending:'unknown Bink audio callback'};
      events.push({thread,sound:'unavailable'});
    } else if (name==='_BinkOpen@8') {
      if (ptr<65536 || ptr>=guest.length) return {pending:'invalid Bink name'};
      const data=guest.subarray(ptr,ptr+260),n=data.indexOf(0);
      if (n<1 || data.subarray(0,n).some(b=>b>127)) return {pending:'invalid Bink name'};
      let path;
      try { path=relative(new TextDecoder().decode(data.subarray(0,n))); }
      catch { return {pending:'invalid Bink name'}; }
      if (!/^data\/video\/[^/]+\.bik$/i.test(path)) return {pending:'outside diagnostic movie root'};
      events.push({thread,path,flags:arg,decoder:'unavailable'});
    } else throw Error('unexpected Bink method');
    return {eax:0};
  }
  return {provider:{dll,words,call},events};
}
