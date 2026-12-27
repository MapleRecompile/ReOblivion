import {saveLeaf} from '../web/vfs/profile.mjs';

// Observe completed calls only. The Win32 byte count, the file cursor and
// the allocator's capacity are different, especially on a header rewrite.
export function saveTrace(build,guest,word,roundTrips=0) {
  const handles=new Map(),signature=new TextEncoder().encode('TES4SAVEGAME');
  return ({symbol,esp,eax,handled})=>{
    if (!handled) return;
    if (symbol==='kernel32.dll!MoveFileA' || symbol==='kernel32.dll!DeleteFileA') {
      const leaf=p=>{
        const bytes=guest.subarray(p,p+260),end=bytes.indexOf(0);
        return end>0 && saveLeaf(String.fromCharCode(...bytes.subarray(0,end)))?.toLowerCase();
      };
      const source=leaf(word(esp+4));
      if (!source) return;
      const move=symbol==='kernel32.dll!MoveFileA';
      const events=build.saveRotation??=[];
      if (events.length<32+4*roundTrips) events.push({swap:build.sceneSwaps,op:move?'move':'delete',
        auto:source==='autosave.ess',quick:source==='quicksave.ess',
        backup:move && source.endsWith('.ess') && leaf(word(esp+8))===source.slice(0,-4)+'.bak',result:eax});
      return;
    }
    // Most observations are TLS and synchronization calls. In particular
    // a zero-argument import may have no addressable stack word after ESP.
    if (symbol!=='kernel32.dll!CreateFileA' && (!handles.size ||
        (symbol!=='kernel32.dll!SetFilePointer' && symbol!=='kernel32.dll!ReadFile' &&
         symbol!=='kernel32.dll!WriteFile' && symbol!=='kernel32.dll!CloseHandle'))) return;
    const h=word(esp+4);
    if (symbol==='kernel32.dll!CreateFileA') {
      const path=guest.subarray(h,h+260),n=path.indexOf(0);
      const leaf=n>0 && saveLeaf(String.fromCharCode(...path.subarray(0,n)));
      if (!leaf) return;
      const opens=build.saveOpens??=[];
      const quick=/^quicksave\.ess$/i.test(leaf);
      if (opens.length<32+6*roundTrips) opens.push({swap:build.sceneSwaps,extension:leaf.slice(-3),quick,auto:/^autosave\.ess$/i.test(leaf),
        access:word(esp+8),creation:word(esp+20),result:eax});
      if ((eax>>>0)!==0xffffffff) handles.set(eax,{pos:0,quick});
      return;
    }
    const file=handles.get(h);
    if (!file) return;
    const at=file.pos;
    const log=build.saveIO??={writes:0,accepted:0,events:[]};
    const event={handle:h,at,result:eax,quick:file.quick};
    switch (symbol) {
      case 'kernel32.dll!SetFilePointer':
        if ((eax>>>0)!==0xffffffff) file.pos=eax;
        break;
      case 'kernel32.dll!ReadFile':
      case 'kernel32.dll!WriteFile': {
        event.requested=word(esp+12);
        event.bytes=eax?word(word(esp+16)):0;
        if (symbol==='kernel32.dll!WriteFile') {
          log.writes++;
          log.accepted+=event.bytes;
          if (!at && event.bytes>=signature.length) {
            const p=word(esp+8);
            event.tes4Signature=signature.every((value,i)=>guest[p+i]===value);
          }
        }
        file.pos+=event.bytes;
        break;
      }
      case 'kernel32.dll!CloseHandle':
        if (eax) handles.delete(h);
        break;
      default: return;
    }
    if (log.events.length<128+32*roundTrips) log.events.push({...event,op:symbol.split('!')[1]});
  };
}
