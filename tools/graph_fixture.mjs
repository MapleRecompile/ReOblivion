// Opt in only for the menu trace. Model one missing COM class, never a
// successful activation. Keep every other CLSID or interface diagnostic.
import {guestCom} from '../web/host/com.mjs';

export function unavailableGraph(guest,layout) {
  const {guid,span,put}=guestCom(guest,layout);
  const events=[];
  const provider={dll:'ole32.dll',words:n=>n==='CoCreateInstance'?5:undefined,
    call(name,[cls,outer,context,iid,out],thread,frame) {
      if (name!=='CoCreateInstance' || outer!==0 || context!==1 ||
          guid(cls)!=='b3eb36e44f52ce119f530020af0ba770' ||
          guid(iid)!=='a968a856d40ace11b03a0020af0ba770')
        return {pending:'unknown COM activation'};
      if (!span(out,4,frame) || [cls,iid].some(p=>out<p+16 && p<out+4))
        return {pending:'invalid COM activation output'};
      if (events.length>=32) return {pending:'COM activation limit'};
      put(out,0);
      events.push({thread,clsid:'e436ebb3-524f-11ce-9f53-0020af0ba770',
        iid:'56a868a9-0ad4-11ce-b03a-0020af0ba770',context});
      return {eax:0x80040154}; // REGDB_E_CLASSNOTREG
    }};
  return {provider,events};
}
