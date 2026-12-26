// All guest-visible paths and variables come from this deterministic profile.
// Never copy the host command line, environment, paths or native handles.
const contracts=new Map(Object.entries({
  GetSystemInfo:1,GlobalMemoryStatus:1,SetUnhandledExceptionFilter:1,IsProcessorFeaturePresent:1,GetStartupInfoA:1,GetStdHandle:1,GetFileType:1,SetHandleCount:1,GetCommandLineA:0,
  GetEnvironmentStringsW:0,GetEnvironmentStrings:0,
  FreeEnvironmentStringsW:1,FreeEnvironmentStringsA:1,
  GetModuleFileNameA:3,GetCurrentDirectoryA:2,GetFullPathNameA:4
}));
export const GAME_DIR='C:\\Games\\Oblivion';
const exe=GAME_DIR+'\\Oblivion.exe';
const environment=[
  'APPDATA=C:\\Documents and Settings\\Player\\Application Data',
  'PATH=C:\\WINDOWS\\system32;C:\\WINDOWS',
  'SystemRoot=C:\\WINDOWS',
  'TEMP=C:\\Temp',
  'USERPROFILE=C:\\Documents and Settings\\Player',
  'windir=C:\\WINDOWS','',''
].join('\0');

export function processInfo(guest,virtual,layout,heaps) {
  const allocations=new Map();
  const image=layout.regions['Oblivion.exe'];
  let command=0, exceptionFilter=0;
  function allocate(text,wide) {
    const size=text.length*(wide?2:1);
    const result=virtual.call('VirtualAlloc',[0,size,0x3000,4]);
    if (!result.eax) return result;
    for (let i=0;i<text.length;i++) guest[result.eax+i*(wide?2:1)]=text.charCodeAt(i);
    return result;
  }
  function call(name,[a,b,c,d],thread,frame) {
    function output(p,size) {
      if (frame && p<frame.end && p+size>frame.start) throw RangeError('overlapping call frame');
      if (!virtual.writable(p,size) && !(p>=Number(image.startVA) && p+size<=Number(image.endVA)))
        throw RangeError('invalid process output');
      return guest.subarray(p,p+size);
    }
    switch (name) {
      case 'GetSystemInfo': {
        // 32-bit x86, one virtual processor. Family/model match guest CPUID.
        const out=output(a,36);
        const view=new DataView(out.buffer,out.byteOffset,out.byteLength);
        [0,4096,65536,guest.length-1,1,1,586,65536,0x0a000006]
          .forEach((value,i)=>view.setUint32(i*4,value,true));
        return {eax:0};
      }
      case 'GlobalMemoryStatus': {
        // A private, no-swap machine. Count only guest allocation arenas as
        // usable. Reserved virtual pages are unavailable but not committed.
        const heap=layout.regions.heap;
        const total=guest.length;
        const heapFree=Number(heap.endVA)-Number(heap.startVA)-heaps.stats().used;
        const vm=virtual.stats();
        const physical=heapFree+vm.capacity-vm.committed;
        const available=heapFree+vm.free;
        const out=output(a,32);
        const view=new DataView(out.buffer,out.byteOffset,out.byteLength);
        [32,Math.floor((total-physical)*100/total),total,physical,total,physical,total,available]
          .forEach((value,i)=>view.setUint32(4*i,value,true));
        return {eax:0};
      }
      case 'SetUnhandledExceptionFilter': {
        if (a && (a<Number(image.startVA) || a>=Number(image.endVA)))
          return {pending:'unknown exception filter module'};
        const previous=exceptionFilter;
        exceptionFilter=a;
        return {eax:previous};
      }
      case 'IsProcessorFeaturePresent':
        // PF_FLOATING_POINT_PRECISION_ERRATA is absent in the guest CPU model.
        return a===0 ? {eax:0} : {pending:'unverified processor feature'};
      case 'GetStartupInfoA': {
        const info=output(a,68);
        info.fill(0);
        info[0]=68;
        return {eax:0};
      }
      case 'SetHandleCount': return {eax:a}; // Legacy CRT hint, no DOS handle limit.
      case 'GetFileType':
        return a===0 || a===0xffffffff ? {eax:0,error:6} : {pending:'unknown file handle'};
      case 'GetStdHandle':
        // GUI process without an attached console or inherited streams.
        return [-10,-11,-12].includes(a|0) ? {eax:0} : {eax:0xffffffff,error:6};
      case 'GetCommandLineA': {
        if (command) return {eax:command};
        const result=allocate(exe+'\0',false);
        command=result.eax;
        return result;
      }
      case 'GetEnvironmentStringsW': case 'GetEnvironmentStrings': {
        const wide=name.endsWith('W');
        const result=allocate(environment,wide);
        if (result.eax) allocations.set(result.eax,wide);
        return result;
      }
      case 'FreeEnvironmentStringsW': case 'FreeEnvironmentStringsA': {
        if (allocations.get(a)!==name.endsWith('W')) return {eax:0,error:87};
        const result=virtual.call('VirtualFree',[a,0,0x8000]);
        if (result.eax) allocations.delete(a);
        return result;
      }
      case 'GetModuleFileNameA': {
        if (a && a!==Number(image.startVA)) return {pending:'unknown module path'};
        if (!c) return {eax:0,error:0};
        const n=Math.min(c,exe.length+1);
        output(b,n).set(new TextEncoder().encode((exe+'\0').slice(0,n)));
        return c<=exe.length?{eax:c,error:0}:{eax:exe.length};
      }
      case 'GetFullPathNameA': {
        // Lexical Win32 resolution only. Existence and access remain subject
        // to the virtual mount, including misses on BSA-only assets.
        if (a<65536 || a>=guest.length) return {eax:0,error:87};
        const input=guest.subarray(a,a+260),end=input.indexOf(0);
        if (end<0) return {eax:0,error:206};
        if (!end) return {eax:0,error:123};
        let path=String.fromCharCode(...input.subarray(0,end)).replaceAll('/','\\');
        if (path.startsWith('\\\\') || /[^ -~]/.test(path) || /^[^cC]:/.test(path))
          return {pending:'unverified full path'};
        path=path.replace(/^[cC]:/,'');
        if (/[:<>"|]/.test(path)) return {eax:0,error:123};
        const parts=path.startsWith('\\')?[]:GAME_DIR.slice(3).split('\\');
        for (const part of path.split('\\')) {
          if (!part || part==='.') continue;
          if (part==='..') parts.pop();
          else if (/[. ]$/.test(part)) return {pending:'unverified path suffix'};
          else parts.push(part);
        }
        const full='C:\\'+parts.join('\\')+(parts.length && path.endsWith('\\')?'\\':'');
        const size=full.length+1;
        if (b<size) return {eax:size};
        const bytes=output(c,size);
        if (d) {
          output(d,4);
          if (d<c+size && c<d+4) throw RangeError('overlapping path outputs');
        }
        bytes.set(new TextEncoder().encode(full+'\0'));
        if (d) new DataView(guest.buffer,guest.byteOffset+d,4).setUint32(0,
          full.endsWith('\\')?0:c+full.lastIndexOf('\\')+1,true);
        return {eax:full.length};
      }
      case 'GetCurrentDirectoryA':
        if (a<=GAME_DIR.length) return {eax:GAME_DIR.length+1};
        output(b,GAME_DIR.length+1).set(new TextEncoder().encode(GAME_DIR+'\0'));
        return {eax:GAME_DIR.length};
      default: throw Error('unexpected process service');
    }
  }
  return {words:name=>contracts.get(name),call,filter:()=>exceptionFilter,dynamic:['IsProcessorFeaturePresent']};
}
