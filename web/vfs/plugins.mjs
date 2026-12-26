import {relative} from './readonly.mjs';

function pluginKey(name) {
  const file=relative(name);
  if (file.includes('/') || !/\.(esm|esp)$/i.test(file)) throw Error('invalid plugin name '+file);
  return file.toLowerCase();
}
const base='oblivion.esm';
const maxHeader=1024*1024;
const text = new TextDecoder('windows-1252');

export async function readHeader(vfs,name) {
  const key=pluginKey(name);
  const h=vfs.open('Data/'+key);
  try {
    const file=vfs.info(h);
    function fail(message) { throw Error(file.path+': '+message); }
    const head=await vfs.readAt(h,0,20);
    if (head.length!==20 || text.decode(head.subarray(0,4))!=='TES4') fail('missing TES4');
    const view=new DataView(head.buffer,head.byteOffset,20);
    const n=view.getUint32(4,true), flags=view.getUint32(8,true);
    if (n<18 || n>maxHeader || n>file.bytes-20) fail('invalid header size');
    if (flags & 0x40000) fail('compressed header unsupported');
    const master=Boolean(flags & 1);
    if (master!==key.endsWith('.esm')) fail('master flag and extension disagree');
    const data=await vfs.readAt(h,20,n), dv=new DataView(data.buffer,data.byteOffset,n);
    const masters=[], seen=new Set();
    let pending,version;
    for (let p=0;p<n;) {
      if (p+6>n) fail('short subrecord at '+(20+p));
      const tag=text.decode(data.subarray(p,p+4)), len=dv.getUint16(p+4,true);
      p+=6;
      if (p+len>n || tag==='XXXX') fail('unsupported or truncated '+tag);
      if (pending && tag!=='DATA') fail('missing DATA for '+pending);
      if (tag==='HEDR') {
        if (version!==undefined || len!==12 || p!==6) fail('invalid HEDR');
        version=dv.getFloat32(p,true);
        if (version!==Math.fround(0.8) && version!==1) fail('unsupported HEDR version '+version);
      } else if (tag==='MAST') {
        if (len<=1 || data[p+len-1]!==0) fail('invalid MAST');
        const dependency=text.decode(data.subarray(p,p+len-1));
        pending=pluginKey(dependency);
        if (seen.has(pending)) fail('duplicate MAST '+dependency);
        seen.add(pending);
        masters.push(dependency);
      } else if (tag==='DATA') {
        if (!pending || len!==8) fail('unpaired DATA');
        pending=undefined;
      }
      p+=len;
    }
    if (pending || version===undefined) fail('missing DATA or HEDR');
    return Object.freeze({name:file.path.split('/').at(-1),key,master,flags,version,
      provider:file.provider,masters:Object.freeze(masters)});
  } finally { vfs.close(h); }
}

// Model a load order without changing a plugin, its MAST order, or a save.
export async function previewPlugins(vfs,enabled) {
  const requested=enabled.map(pluginKey);
  if (!requested.includes(base) || requested.length>255 || new Set(requested).size!==requested.length)
    throw Error('expected Oblivion.esm and at most 255 unique plugins');
  const entries=new Map();
  for (const key of requested) entries.set(key,await readHeader(vfs,key));
  const done=new Set(), trail=[];
  function visit(key) {
    if (done.has(key)) return;
    if (trail.includes(key)) throw Error('dependency cycle '+[...trail,key].join(' -> '));
    const row=entries.get(key);
    if (!row) throw Error('missing or disabled '+[...trail,key].join(' -> '));
    trail.push(key);
    for (const name of row.masters) {
      const dep=pluginKey(name);
      visit(dep);
      if (row.master && !entries.get(dep).master) throw Error('master depends on regular plugin '+dep);
    }
    trail.pop();
    done.add(key);
  }
  for (const key of requested) visit(key);
  if (entries.get(base).masters.length) throw Error('unexpected base dependency');
  const ordered=[], ready=new Set();
  const candidates=[base,...requested.filter(k=>k!==base && entries.get(k).master),
                    ...requested.filter(k=>!entries.get(k).master)];
  while (ordered.length<candidates.length) {
    const key=candidates.find(k=>!ready.has(k) && entries.get(k).masters.every(name=>ready.has(pluginKey(name))));
    if (!key) throw Error('unsatisfiable plugin order');
    ready.add(key);
    ordered.push(Object.freeze({...entries.get(key),requestedIndex:requested.indexOf(key),
       modifiedMs:Date.UTC(2006,0,1)+ordered.length*120000}));
  }
  return Object.freeze({generation:vfs.generation,ordered:Object.freeze(ordered)});
}
