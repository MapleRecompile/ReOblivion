import {mountReadOnly,relative} from './readonly.mjs';

// Reports are safe to display. File capabilities remain private to this realm.
const selections=new WeakMap(),verified=new WeakSet();
const page=65536;
const plugin=/^Data\/[^/]+\.es[mp]$/i;
const baseArchives=/^data\/oblivion - (?:meshes|misc|sounds|textures - compressed|voices[12])\.bsa$/;
const assets=[
  /^Data\/textures\/.+\.dds$/i,
  /^Data\/meshes\/.+\.(?:nif|kf|kfm|egm|tri)$/i,
  /^Data\/menus\/.+\.xml$/i,
  /^Data\/fonts\/.+\.(?:fnt|tex)$/i,
  /^Data\/(?:music|sound)\/.+\.(?:wav|mp3|lip)$/i,
  /^Data\/[^/]+\.bsa$/i
];
const native=/\.(?:exe|dll|asi|com|bat|cmd|ps1|vbs|js|msi|lnk|scr|sys|jar|py|sh|wasm|omod|fomod)$/i;
const reserved=/^(?:base|vanilla)$/;

function fatStamp(ms) {
  // XP diagnostics run in UTC. Keep the original timestamp in the lock.
  const d=new Date(Math.max(Date.UTC(1980,0,1),Math.min(Date.UTC(2108,0,1)-1,ms)));
  return ((d.getUTCFullYear()-1980)<<25 | (d.getUTCMonth()+1)<<21 | d.getUTCDate()<<16 |
    d.getUTCHours()<<11 | d.getUTCMinutes()<<5 | d.getUTCSeconds()>>1)>>>0;
}

// One selection from an input with webkitdirectory. Its first component is
// the selected directory. Never guess away an arbitrary installer subtree.
export function scanModDirectory(id,files,{maxFiles=65536,maxBytes=8*2**30}={}) {
  if (typeof id!=='string' || !/^[a-z0-9][a-z0-9_-]{0,63}$/.test(id) || reserved.test(id))
    throw Error('invalid mod id');
  if (![maxFiles,maxBytes].every(n=>Number.isSafeInteger(n) && n>0)) throw RangeError('invalid mod limits');
  const rows=[],issues=[],ignored=[],selected=new Map();
  let root,bytes=0,count=0;
  function issue(path,reason) { issues.push(Object.freeze({path,reason})); }
  for (const file of files) {
    if (++count>maxFiles) throw RangeError('too many mod files');
    if (!(file instanceof File) || !Number.isSafeInteger(file.size) || file.size<0 ||
        !Number.isSafeInteger(file.lastModified)) throw TypeError('expected browser File');
    bytes+=file.size;
    if (bytes>maxBytes) throw RangeError('mod exceeds byte limit');
    const original=file.webkitRelativePath;
    if (typeof original!=='string' || !original.includes('/') || original.includes('\\') ||
        file.link || file.symlink || file.directory) {
      issue(file.name,'invalid directory entry');
      continue;
    }
    try { relative(original); } catch { issue(original,'unsafe path');continue; }
    const [folder,...parts]=original.split('/');
    root??=folder;
    if (root!==folder || parts.at(-1)!==file.name) {
      issue(original,'inconsistent directory selection');
      continue;
    }
    if (/^(?:obse|fomod|omod conversion data)$/i.test(folder) || native.test(original) || parts.some(p=>/^(?:obse|fomod|omod conversion data)$/i.test(p))) {
      issue(original,'native code or installer unsupported');
      continue;
    }
    if (parts.length===1 && /^(?:readme|licen[cs]e|changelog)(?:[ ._-].*)?\.(?:txt|md)$/i.test(file.name)) {
      ignored.push(original);
      continue;
    }
    rows.push({file,original,parts});
  }
  const wrapped=root?.toLowerCase()!=='data' && rows.some(r=>r.parts[0].toLowerCase()==='data');
  const entries=[];
  for (const {file,original,parts} of rows) {
    if (wrapped && parts.shift().toLowerCase()!=='data') {
      issue(original,'mixed Data and package roots');
      continue;
    }
    const path='Data/'+parts.join('/'),key=path.toLowerCase();
    if (key==='data/oblivion.esm' || baseArchives.test(key)) issue(original,'protected base content');
    else if (file.size>0xffffffff) issue(original,'unsupported XP file size');
    else if (path.length>=260 || !/^[ -~]+$/.test(path)) issue(original,'unsupported XP path');
    else if (!(plugin.test(path) && !/^[#; ]/.test(file.name)) && !assets.some(pattern=>pattern.test(path)))
      issue(original,'unsupported game data');
    else if (selected.has(key)) issue(original,'duplicate path');
    else {
      entries.push(Object.freeze({original,path,key,bytes:file.size,modifiedMs:file.lastModified,
        fatTime:fatStamp(file.lastModified)}));
      selected.set(key,file);
    }
  }
  entries.sort((a,b)=>a.key<b.key?-1:a.key>b.key?1:0);
  if (!entries.length) issue(root??id,'no supported files');
  if (!issues.length) {
    // Also check case-insensitive file vs. parent-directory collisions.
    try { mountReadOnly([{id,source:{files:entries,readAt(){}}}],0); }
    catch (error) { issue(root,error.message); }
  }
  const plugins=entries.filter(e=>plugin.test(e.path)).map(e=>e.path.slice(5));
  const report=Object.freeze({id,bytes,files:Object.freeze(entries),plugins:Object.freeze(plugins),
    issues:Object.freeze(issues),ignored:Object.freeze(ignored.sort()),ready:!issues.length});
  if (report.ready) selections.set(report,selected);
  return report;
}

export function verifiedMod(layer) {return verified.has(layer);}

// createHash follows web/r2/engine.mjs's incremental SHA-256 contract.
// Read only the selected immutable File snapshots, never a host pathname.
export async function verifyModDirectory(report,{createHash,signal}={}) {
  const selected=selections.get(report);
  if (!selected) throw Error('unapproved or blocked directory');
  if (typeof createHash!=='function') throw TypeError('missing SHA-256 adapter');
  const files=[];
  async function slice(file,start,size) {
    const bytes=new Uint8Array(await file.slice(start,start+size).arrayBuffer());
    if (bytes.length!==size) throw Error('short mod read '+file.name);
    return bytes;
  }
  for (const entry of report.files) {
    signal?.throwIfAborted();
    const hash=createHash(),file=selected.get(entry.key);
    for (let start=0;start<entry.bytes;start+=page) {
      signal?.throwIfAborted();
      hash.update(await slice(file,start,Math.min(page,entry.bytes-start)));
    }
    const sha256=await hash.digest('hex');
    signal?.throwIfAborted();
    if (typeof sha256!=='string' || !/^[\da-f]{64}$/.test(sha256)) throw Error('invalid mod digest');
    files.push(Object.freeze({...entry,sha256}));
  }
  const source=Object.freeze({files:Object.freeze(files),async readAt(path,start,size) {
    const file=selected.get(relative(path).toLowerCase());
    if (!file || ![start,size].every(n=>Number.isSafeInteger(n) && n>=0) ||
        size>1024*1024 || size>file.size-start) throw RangeError('invalid mod range');
    if (size<=page) return slice(file,start,size);
    const out=new Uint8Array(size);
    for (let i=0;i<size;i+=page)
      out.set(await slice(file,start+i,Math.min(page,size-i)),i);
    return out;
  }});
  const layer=Object.freeze({id:report.id,source});
  verified.add(layer);
  return layer;
}
