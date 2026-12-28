import {relative} from './readonly.mjs';

const page=65536;
const key=path=>relative(path).toLowerCase();
const guard=(ok,message)=>{if (!ok) throw Error(message);};
const decoder=new TextDecoder('ascii');
const ascii=bytes=>{
  guard(!bytes.some(b=>b<32 || b>126),'unsupported BSA name');
  return decoder.decode(bytes);
};

// Explicitly selected BSA 103 archives only. Read the three name/record
// tables but never a member payload. Keep matches, not an archive path map.
async function scan(mount,path,targets,remaining,signal) {
  const meta=mount.stat(path);
  guard(!meta.directory && meta.bytes>=36,'short BSA header');
  const h=mount.open(path);
  try {
    signal?.throwIfAborted();
    const header=await mount.readAt(h,0,36);
    const head=new DataView(header.buffer,header.byteOffset,header.length);
    const u=i=>head.getUint32(i,true);
    const flags=u(12),folders=u(16),count=u(20),nameBytes=u(28);
    guard(u(0)===0x415342 && u(4)===103 && u(8)===36 && (flags&3)===3,'expected named BSA 103');
    const dirsEnd=36+16*folders,namesStart=dirsEnd+folders+u(24)+16*count;
    const indexBytes=namesStart+nameBytes;
    guard(indexBytes<=meta.bytes && indexBytes<=remaining && folders<=65536 && count<=131072,
      'invalid or excessive BSA index');
    const bytes=new Uint8Array(indexBytes);
    bytes.set(header);
    for (let pos=36;pos<indexBytes;) {
      signal?.throwIfAborted();
      const size=Math.min(page-pos%page,indexBytes-pos);
      bytes.set(await mount.readAt(h,pos,size),pos);
      pos+=size;
    }
    signal?.throwIfAborted();
    const table=new DataView(bytes.buffer);
    const word=at=>table.getUint32(at,true);
    let block=dirsEnd,cursor=namesStart,seen=0;
    const matches=new Map();
    for (let i=0;i<folders;i++) {
      const folder=36+16*i,entries=word(folder+8);
      // 103 offsets include the length of the trailing filenames.
      guard(word(folder+12)===block+nameBytes && seen+entries<=count && block<namesStart,
        'invalid BSA folder record');
      const n=bytes[block++];
      guard(n && block+n+16*entries<=namesStart && !bytes[block+n-1],'invalid BSA folder name');
      const dir=ascii(bytes.subarray(block,block+n-1));
      if (dir) relative(dir);
      block+=n;
      for (let j=0;j<entries;j++,block+=16,seen++) {
        const raw=word(block+8),offset=word(block+12),length=raw&0x3fffffff;
        guard(!(raw&0x80000000) && offset>=indexBytes && offset+length<=meta.bytes,'invalid BSA member extent');
        const end=bytes.subarray(cursor,cursor+256).indexOf(0);
        guard(end>0,'invalid BSA filename');
        const leaf=ascii(bytes.subarray(cursor,cursor+end));
        guard(!/[\\/]/.test(leaf),'invalid BSA leaf');
        const member=key('Data/'+(dir?dir+'/':'')+leaf);
        cursor+=end+1;
        if (!targets.has(member)) continue;
        guard(!matches.has(member),'duplicate BSA member '+member);
        matches.set(member,{offset,bytes:length,compressed:!!(flags&4)!==!!(raw&0x40000000)});
      }
    }
    guard(seen===count && block===namesStart && cursor===indexBytes,'inconsistent BSA tables');
    return {archive:meta.path,provider:meta.provider,fatTime:meta.fatTime,indexBytes,folders,count,matches};
  } finally {mount.close(h);}
}

// Account for completed readAt calls. An over-read can include neighbouring
// assets. Neither overlap nor an exact read proves which bytes were rendered.
function counter(offset,bytes) {
  let reads=0,exact=0,overlapBytes=0;
  return {
    add(start,length) {
      const overlap=Math.min(start+length,offset+bytes)-Math.max(start,offset);
      if (overlap<=0) return;
      reads++;
      overlapBytes+=overlap;
      if (offset===start && bytes===length) exact++;
    },
    stats:()=>({reads,exact,overlapBytes})
  };
}

export async function auditModResources(mount,{paths,archives=[],signal}={}) {
  guard(Array.isArray(paths) && paths.length && paths.length<=2048 &&
    Array.isArray(archives) && archives.length<=32,'invalid audit selection');
  signal?.throwIfAborted();
  const targets=new Map(),watch=new Map(),indexes=[];
  function observe(path,counter) {
    if (!watch.has(path)) watch.set(path,[]);
    watch.get(path).push(counter);
  }
  for (const path of paths) {
    const k=key(path);
    guard(k.startsWith('data/') && !targets.has(k) && !k.endsWith('.bsa'),'invalid or duplicate resource');
    const meta=mount.has(k)?mount.stat(k):undefined;
    guard(!meta?.directory,'expected resource file');
    const loose=counter(0,meta?.bytes??0);
    observe(k,loose);
    targets.set(k,{meta,loose,checks:0,opens:0,listings:0,members:[]});
  }
  let remaining=16*1024*1024;
  for (const path of archives) {
    const k=key(path);
    guard(/^data\/[^/]+\.bsa$/.test(k) && !watch.has(k),'invalid or duplicate archive');
    const {matches,...info}=await scan(mount,k,targets,remaining,signal);
    indexes.push(info);
    remaining-=info.indexBytes;
    watch.set(k,[]);
    for (const [member,location] of matches) {
      const reads=counter(location.offset,location.bytes);
      observe(k,reads);
      targets.get(member).members.push({archive:info.archive,provider:info.provider,...location,reads});
    }
  }
  // Prepare the observer only after scanning so its own probes cannot count
  // as game requests. Runtime VFS consumers use positional reads.
  function checked(path) {
    const t=targets.get(key(path));
    if (t) t.checks++;
  }
  const monitored=Object.freeze({...mount,
    has(path) {checked(path);return mount.has(path);},
    stat(path) {checked(path);return mount.stat(path);},
    list(...args) {
      const rows=mount.list(...args);
      for (const row of rows) {
        const t=targets.get(row.path.toLowerCase());
        if (t) t.listings++;
      }
      return rows;
    },
    open(path,...args) {
      const h=mount.open(path,...args),t=targets.get(key(path));
      if (t) t.opens++;
      return h;
    },
    async readAt(h,pos,size) {
      const observers=watch.get(mount.info(h).path.toLowerCase());
      const data=await mount.readAt(h,pos,size);
      if (observers) for (const observer of observers) observer.add(pos,data.length);
      return data;
    }
  });
  function snapshot() {
    const resources=[];
    for (const [path,{meta,loose,checks,opens,listings,members}] of targets) {
      resources.push({path,checks,listings,opens,
        loose:meta?{provider:meta.provider,providers:meta.providers,bytes:meta.bytes,
          fatTime:meta.fatTime,sha256:meta.sha256,...loose.stats()}:null,
        members:members.map(({reads,...data})=>({...data,...reads.stats()}))});
    }
    return {generation:mount.generation,indexes:indexes.map(row=>({...row})),resources};
  }
  return {mount:monitored,snapshot};
}
