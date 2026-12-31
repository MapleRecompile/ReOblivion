import {localData,documents,saveLeaf} from './profile.mjs';
import {guestLogs} from './logs.mjs';
import {relative} from './readonly.mjs';

export const listPath=localData+'\\Oblivion\\Plugins.txt';
// Bound the aggregate uncommitted buffers as well as each physical transfer.
// The second voice archive alone requests 0x18c000 bytes in a single CRT read.
const stagingBytes=16*1024*1024;
export const rendererPath=documents+'\\My Games\\Oblivion\\RendererInfo.txt';
// The CRT reopens this same virtual list with a literal "."
// component after enumerating the Data directory. Match only these two names.
const listKey=listPath.replaceAll('\\','/').toLowerCase();
const listAlias=listKey.replace('/plugins.txt','/./plugins.txt');
const reportKey=rendererPath.replaceAll('\\','/').toLowerCase();
const first=0x62000000,limit=0x63000000,invalid=0xffffffff;
const words=new Map(Object.entries({CreateFileA:7,GetFileType:1,ReadFile:5,SetFilePointer:4,
  GetFileSize:2,CloseHandle:1,WriteFile:5,MoveFileA:2,DeleteFileA:1}));

function encode({pluginPlan,mount}) {
  if (!pluginPlan) return null;
  if (!mount || pluginPlan.generation!==mount.generation || !pluginPlan.ordered.length ||
      pluginPlan.ordered.length>255) throw Error('plugin generation mismatch');
  const seen=new Set();
  const names=pluginPlan.ordered.map(row=>{
    const name=relative(row.name);
    if (name.includes('/') || /^[#; ]/.test(name) || !/^[ -~]+\.(esm|esp)$/i.test(name) ||
        row.key!==name.toLowerCase() || seen.has(row.key) ||
        !row.masters.every(m=>seen.has(m.toLowerCase())) ||
        mount.stat('Data/'+name).provider!==row.provider) throw Error('invalid plugin record');
    seen.add(row.key);
    return name;
  });
  if (names[0].toLowerCase()!=='oblivion.esm') throw Error('missing primary master');
  return new TextEncoder().encode(names.join('\r\n')+'\r\n');
}

export function readFiles(guest,profile={},process,sync) {
  const data=encode(profile), handles=new Map(), {mount}=profile;
  const view=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const logs=guestLogs(guest);
  let renderer;
  let next=first,opens=0,read=0,staged=0;
  const get=p=>view.getUint32(p,true), put=(p,n)=>view.setUint32(p,n,true);
  async function fetchBytes(file,n) {
    const limit=128*1024;
    if (n<=limit) return mount.readAt(file.source,file.pos,n);
    const bytes=new Uint8Array(n);
    // Let the page Worker fill its existing three-page window without
    // revisiting the last page of each unaligned 128 KiB sound range.
    // Only one window is outstanding. A failed read stops the sequence.
    const page=65536;
    for (let start=0;start<n;) {
      const pos=file.pos+start;
      const size=Math.min(n-start,file.soundWindow?3*page-pos%page:limit);
      bytes.set(await mount.readAt(file.source,pos,size),start);
      start+=size;
    }
    return bytes;
  }
  function call(name,args,thread,frame) {
    const [h,b,c,d,e,f,g]=args;
    function check(p,n) {
      if (p<65536 || p+n>guest.length || (frame && p<frame.end && p+n>frame.start))
        throw RangeError('invalid guest file buffer');
    }
    if (name==='MoveFileA' || name==='DeleteFileA') {
      const path=p=>{
        check(p,1);
        const text=guest.subarray(p,p+260),n=text.indexOf(0);
        if (n<1) return;
        check(p,n+1);
        const value=String.fromCharCode(...text.subarray(0,n));
        return saveLeaf(value)?value:undefined;
      };
      const source=path(h),target=name==='MoveFileA'?path(b):undefined;
      if (name==='DeleteFileA' && !source) return logs.call(name,args);
      if (!source || !profile.saves || (!target && name==='MoveFileA'))
        return {pending:'outside save rotation'};
      const names=[source,target].filter(Boolean).map(p=>saveLeaf(p).toLowerCase());
      for (const file of handles.values()) if (file.save && names.includes(file.leaf)) return {eax:0,error:32};
      // TES4's overwrite path calls 0x453fa0 from 0x45c215. The other
      // callers are explicit menu deletions, not replacement requests.
      const overwrite=!target && names[0].endsWith('.ess') && frame &&
        frame.start+24<=guest.length && get(frame.start)===0x453fcc && get(frame.start+20)===0x45c21a;
      const error=overwrite?profile.saves.beginOverwrite(source,thread):
        target?profile.saves.rotate(source,target):profile.saves.removeBackup(source);
      if (error===undefined) return {pending:'unsupported save rotation'};
      return error?{eax:0,error}:{eax:1};
    }
    if (name==='CreateFileA') {
      check(h,1);
      const text=guest.subarray(h,h+260), n=text.indexOf(0);
      if (n<0) return {pending:'unterminated file path'};
      check(h,n+1);
      const path=String.fromCharCode(...text.subarray(0,n)).replaceAll('\\','/');
      const list=path.toLowerCase()===listKey || path.toLowerCase()===listAlias;
      if (profile.saves && saveLeaf(path)) {
        const readable=b===0x80000000 || b===0xc0000000;
        const writable=b===0x40000000 || b===0xc0000000;
        if ((!readable && !writable) || c!==3 || ![2,3,4].includes(e) || (!writable && e!==3) || f!==128 || g)
          return {pending:'unsupported save file mode'};
        if (d) {
          check(d,12);
          if (get(d)!==12 || get(d+4)) return {pending:'custom file security'};
        }
        const prior=profile.saves.stat(path);
        if (e===3 && !prior) return {eax:invalid,error:2};
        if (next>=limit) return {eax:invalid,error:8};
        const writer=writable?profile.saves.create(path,thread):null;
        if (writable && !writer) return {eax:invalid,error:32};
        const previous=e!==2 && prior?profile.saves.reader(path):null;
        if (writer && previous && !writer.write(0,previous(0,prior.bytes))) {
          writer.abort();
          return {eax:invalid,error:112};
        }
        const handle=next;
        handles.set(handle,{pos:0,size:previous?prior.bytes:0,save:true,leaf:saveLeaf(path).toLowerCase(),writer,readable,
          dirty:!previous || prior.bytes===0,input:writer?null:previous});
        next+=4;
        opens++;
        return {eax:handle,error:e!==3 && prior?183:0};
      }
      // Process-private renderer output never reaches an asset provider.
      if (path.toLowerCase()===reportKey) {
        if (b!==0x40000000 || c!==3 || e!==2 || f!==128 || g)
          return {pending:'unsupported renderer log mode'};
        if (d) {
          check(d,12);
          if (get(d)!==12 || get(d+4)) return {pending:'custom file security'};
        }
        if (renderer && handles.has(renderer.handle)) return {pending:'renderer log already open'};
        if (next>=limit) return {eax:invalid,error:8};
        const error=renderer?183:0;
        renderer={handle:next,pos:0,size:0,output:new Uint8Array(65536)};
        handles.set(next,renderer);
        next+=4;
        opens++;
        return {eax:renderer.handle,error};
      }
      const packageFile=/^Data\/Shaders\/shaderpackage[0-9]{3}\.sdp$/i.test(path);
      // Oblivion decides whether the loose resource wins over the archive.
      // Validate each path component before consulting the virtual mount.
      const loose=/^Data\/(?:Menus\/.+\.xml|Textures\/.+\.dds)$/i.test(path) && /^[ -~]+$/.test(path);
      if (loose) {
        try { relative(path); } catch { return {pending:'unmounted file'}; }
      }
      if (!list && (!mount || (!packageFile && !loose && !/^Data\/[^/]+\.(bsa|esm|esp)$/i.test(path))))
        return {pending:'unmounted file'};
      if (b!==0x80000000 || c!==3 || e!==3 || f!==128 || g)
        return {pending:'unsupported file mode'};
      if (d) {
        check(d,12);
        if (get(d)!==12 || get(d+4)) return {pending:'custom file security'};
      }
      if (list?!data:!mount.has(path)||mount.stat(path).directory) return {eax:invalid,error:2};
      const meta=list?null:mount.stat(path);
      const size=list?data.length:meta.bytes;
      if (size>=invalid) return {pending:'large file'};
      if (next>=limit) return {eax:invalid,error:8};
      const handle=next;
      const soundWindow=profile.soundWindow===true && meta?.provider==='base' &&
        path.toLowerCase()==='data/oblivion - sounds.bsa';
      handles.set(handle,{pos:0,size,source:list?undefined:mount.open(path),soundWindow});
      next+=4;
      opens++;
      return {eax:handle};
    }
    if (h<first || h>=limit) {
      if (name==='GetFileType') return process.call(name,args,thread,frame);
      if (name==='CloseHandle') return sync.call(name,args,thread,frame);
      return {pending:'unclassified file handle'};
    }
    const file=handles.get(h);
    if (!file) return {eax:name==='GetFileSize'||name==='SetFilePointer'?invalid:0,error:6};
    if (file.saving) {
      const task=file.saving;
      if (name!=='CloseHandle' || task.thread!==thread || task.sp!==frame?.start) return {eax:0,error:32};
      if (!task.done) return {pending:'io',ready:task.ready};
      if (task.error) {
        handles.delete(h);
        file.writer.abort();
        return {eax:0,error:task.error};
      }
    }
    if (file.io && name!=='ReadFile') return {pending:'file busy'};
    switch (name) {
      case 'GetFileType': return {eax:1};
      case 'GetFileSize':
        if (b) { check(b,4); put(b,0); }
        return {eax:file.size};
      case 'WriteFile': {
        if (e) return {pending:'overlapped write'};
        check(d,4);
        if (!file.output && !file.writer) return {eax:0,error:5};
        if (c) {
          check(b,c);
          if (b<d+4 && d<b+c) throw RangeError('overlapping write count');
          if (file.writer) {
            file.dirty=true;
            if (!file.writer.write(file.pos,guest.subarray(b,b+c))) {put(d,0);return {eax:0,error:112};}
          } else {
            if (file.pos+c>file.output.length) {put(d,0);return {eax:0,error:112};}
            file.output.set(guest.subarray(b,b+c),file.pos);
          }
          file.pos+=c;
          file.size=Math.max(file.pos,file.size);
        }
        put(d,c);
        return {eax:1};
      }
      case 'ReadFile': {
        if (file.output || (file.save && !file.readable)) return {eax:0,error:5};
        if (e) return {pending:'overlapped read'};
        check(d,4);
        const n=Math.max(0,Math.min(c,file.size-file.pos));

        if (file.io && (file.io.thread!==thread || file.io.key!==args.join(',')))
          return {pending:'file busy'};
        if (n) {
          check(b,n);
          if (b<d+4 && d<b+n) throw RangeError('overlapping file outputs');
          if (file.save) guest.set(file.writer?file.writer.read(file.pos,n):
            file.input(file.pos,n),b);
          else if (file.source===undefined) guest.set(data.subarray(file.pos,file.pos+n),b);
          else {
            // Keep the guest call, outputs and cursor intact until its exact retry.
            if (!file.io && n>stagingBytes-staged) return {pending:'file staging budget'};
            const resident=!file.io && profile.cachedReads && n<=131072
              ? mount.readCachedAt?.(file.source,file.pos,n) : undefined;
            if (resident!==undefined) {
              if (!(resident instanceof Uint8Array) || resident.length!==n) throw Error('invalid resident read');
              guest.set(resident,b);
            } else {
              if (!file.io) {
                staged+=n;
                const io={thread,key:args.join(',')};
                io.ready=fetchBytes(file,n).then(bytes=>{io.bytes=bytes;},
                  err=>{staged-=n; file.io=undefined; throw err;});
                file.io=io;
              }
              if (!file.io.bytes) return {pending:'io',ready:file.io.ready};
              guest.set(file.io.bytes,b);
              staged-=n;
              file.io=undefined;
            }
          }
        }
        put(d,n);
        file.pos+=n;
        read+=n;
        return {eax:1};
      }
      case 'SetFilePointer': {
        if (d>2) return {eax:invalid,error:87};
        if (c) check(c,4);
        const delta=c?BigInt.asIntN(64,(BigInt(get(c))<<32n)|BigInt(b)):BigInt(b|0);
        const pos=BigInt([0,file.pos,file.size][d])+delta;
        if (pos<0n) return {eax:invalid,error:131};
        if (pos>=0xffffffffn) return {pending:'large file seek'};
        if (c) put(c,0);
        file.pos=Number(pos);
        return {eax:file.pos};
      }
      case 'CloseHandle':
        if (file.writer && file.dirty && !file.saving) {
          const pending=file.writer.prepare();
          if (pending) {
            const task=file.saving={thread,sp:frame?.start};
            task.ready=pending.then(()=>{task.done=true;},e=>{
              task.error=e?.name==='QuotaExceededError'?112:e?.name==='SaveConflict'?32:5;
              task.done=true;
            });
            return {pending:'io',ready:task.ready};
          }
        }
        if (file.source!==undefined) mount.close(file.source);
        handles.delete(h);
        if (file.writer) {
          if (!file.dirty) file.writer.abort();
          else if (!file.writer.close()) return {eax:0,error:112};
        }
        return {eax:1};
    }
  }
  function rendererInfo() {
    if (renderer && !handles.has(renderer.handle)) return renderer.output.slice(0,renderer.size);
  }
  return {call,rendererInfo,words:name=>words.get(name),stats:()=>({opens,read,handles:handles.size})};
}
