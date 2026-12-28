// Providers expose files and readAt(path, start, length). The mount captures
// their identities once. A changed profile gets a new mount, never a mutation.
const reserved=/^(?:con|aux|nul|prn|com[1-9¹²³]|lpt[1-9¹²³])(?:\.|$)/i;
export function relative(path) {
  if (typeof path !== 'string' || !path.length || path.length>1024) throw Error('invalid path');
  const parts=path.replaceAll('\\','/').split('/');
  for (const p of parts)
    if (!p || p.length>255 || /[. ]$|[\x00-\x1f:*?"<>|]/.test(p) || reserved.test(p))
      throw Error('unsafe path '+path);
  return parts.join('/');
}

function match(name,mask) {
  // Iterative glob matching with a single star backtrack point.
  let i=0,j=0,star=-1,back=0;
  while (i<name.length) {
    if (mask[j]==='?' || mask[j]===name[i]) { i++; j++; }
    else if (mask[j]==='*') { star=j++; back=i; }
    else if (star>=0) { i=++back; j=star+1; }
    else return false;
  }
  while (mask[j]==='*') j++;
  return j===mask.length;
}

export function mountReadOnly(layers, generation) {
  if (!layers.length || !Number.isSafeInteger(generation) || generation<0) throw Error('invalid mount');
  const files=new Map(), dirs=new Map([['','']]), ids=new Set(), handles=new Map();
  let next=1;
  for (const [index,layer] of layers.entries()) {
    const {id,source}=layer;
    if (typeof id!=='string' || !id || ids.has(id)) throw Error('duplicate layer');
    ids.add(id);
    const seen=new Set(), read=source.readAt.bind(source),cached=source.readCachedAt?.bind(source);
    for (const row of source.files) {
      const path=relative(row.path), key=path.toLowerCase();
      if (seen.has(key) || dirs.has(key)) throw Error('path collision '+path);
      seen.add(key);
      if (!Number.isSafeInteger(row.bytes) || row.bytes<0) throw Error('bad file size');
      if (!(key.startsWith('data/') || (!index && key==='oblivion_default.ini')) ||
          /\.(exe|dll|asi|com|bat|cmd|ps1|vbs|js|msi|ess|lnk|scr)$/i.test(key) ||
          row.symlink || row.link || row.directory) throw Error('disallowed file '+path);
      if (index && (key==='data/oblivion.esm' || files.get(key)?.baseArchive))
        throw Error('protected base content '+path);
      const parts=path.split('/');
      for (let j=1;j<parts.length;j++) {
        const dir=parts.slice(0,j).join('/'), k=dir.toLowerCase();
        if (files.has(k)) throw Error('path collision '+dir);
        if (!dirs.has(k)) dirs.set(k,dir);
      }
      const providers=Object.freeze([...(files.get(key)?.meta.providers ?? []),id]);
      const meta=Object.freeze({path,bytes:row.bytes,sha256:row.sha256,fatTime:row.fatTime,
        generation,provider:id,providers,directory:false});
      files.set(key,{read,cached,meta,baseArchive:!index && key.endsWith('.bsa')});
    }
  }
  function entry(path) {
    const f=files.get(relative(path).toLowerCase());
    if (!f) throw Error('file not found '+path);
    return f;
  }
  function stat(path) {
    const dir=dirs.get(relative(path).toLowerCase());
    return dir ? Object.freeze({path:dir,directory:true,generation}) : entry(path).meta;
  }
  function list(path='',pattern='*') {
    const key=path ? relative(path).toLowerCase() : '';
    if (!dirs.has(key)) throw Error('unknown directory');
    if (/[\\/]/.test(pattern) || pattern.length>255) throw Error('invalid pattern');
    const prefix=key ? key+'/' : '', mask=pattern==='*.*' ? '*' : pattern.toLowerCase();
    const result=[];
    for (const name of [...files.keys(),...dirs.keys()]) {
      if (!name.startsWith(prefix)) continue;
      const leaf=name.slice(prefix.length);
      if (leaf && !leaf.includes('/') && match(leaf,mask)) result.push(name);
    }
    return result.sort().map(stat);
  }
  function object(h) {
    const f=handles.get(h);
    if (!f) throw Error('closed handle');
    return f;
  }
  function attach(f) { handles.set(next,f); return next++; }
  async function at(f,pos,size) {
    if (![pos,size].every(n=>Number.isSafeInteger(n) && n>=0)) throw RangeError('invalid read');
    const n=Math.max(0,Math.min(size,f.meta.bytes-pos));
    if (!n) return new Uint8Array();
    const data=await f.read(f.meta.path,pos,n);
    if (!(data instanceof Uint8Array) || data.length!==n) throw Error('short read '+f.meta.path);
    return data;
  }
  function queue(h,action) {
    const f=object(h);
    const task=f.ready.then(()=>action(f));
    f.ready=task.catch(()=>{});
    return task;
  }
  return Object.freeze({
    stat,list,generation,
    has(path) {
      const key=relative(path).toLowerCase();
      return files.has(key) || dirs.has(key);
    },
    open(path,mode='r') {
      if (mode!=='r') throw Error('read only');
      return attach({...entry(path),cursor:0,ready:Promise.resolve()});
    },
    duplicate(h) { return attach(object(h)); },
    close(h) { object(h); handles.delete(h); },
    info(h) { return object(h).meta; },
    readAt(h,pos,size) { return at(object(h),pos,size); },
    readCachedAt(h,pos,size) {
      const f=object(h);
      if (![pos,size].every(n=>Number.isSafeInteger(n) && n>=0)) throw RangeError('invalid read');
      const n=Math.max(0,Math.min(size,f.meta.bytes-pos));
      if (!n) return new Uint8Array();
      const data=f.cached?.(f.meta.path,pos,n);
      if (data!==undefined && (!(data instanceof Uint8Array) || data.length!==n))
        throw Error('invalid cached read '+f.meta.path);
      return data;
    },
    read(h,size) { return queue(h,async f=>{
      const data=await at(f,f.cursor,size);
      f.cursor+=data.length;
      return data;
    }); },
    seek(h,delta,whence=0) { return queue(h,f=>{
      const start=[0,f.cursor,f.meta.bytes][whence];
      const pos=start+delta;
      if (!Number.isSafeInteger(delta) || !Number.isSafeInteger(pos) || pos<0) throw RangeError('seek');
      return f.cursor=pos;
    }); }
  });
}
