// Isolated stream staging. An optional commit hook must succeed before
// close can publish the candidate. Never consult an asset mount.
import {saveLeaf} from './profile.mjs';

export function saveVolume({maxBytes=64*1024*1024,clock=Date.now,initial=[],commit}={}) {
  if (!Number.isSafeInteger(maxBytes) || maxBytes<1 || maxBytes>0x7fffffff)
    throw RangeError('invalid save quota');
  const files=new Map(),active=new Set(),empty=new Map();
  let used=0;
  const keyOf=path=>saveLeaf(path)?.toLowerCase();
  const lookup=path=>empty.get(keyOf(path))??files.get(keyOf(path));
  for (const row of initial) {
    const key=keyOf(row.path);
    if (!key || files.has(key) || !Number.isSafeInteger(row.modifiedMs) ||
        !(row.bytes instanceof Uint8Array) || !row.bytes.length || used+row.bytes.length>maxBytes)
      throw Error('invalid restored save');
    files.set(key,{leaf:saveLeaf(row.path),bytes:new Uint8Array(row.bytes),modifiedMs:row.modifiedMs});
    used+=row.bytes.length;
  }
  function create(path) {
    const leaf=saveLeaf(path);
    if (!leaf) throw Error('invalid save path');
    const key=leaf.toLowerCase();
    if (active.has(key)) return;
    active.add(key);
    let buffer=new Uint8Array(0),size=0,failed=false,closed=false;
    let prepared;
    function finish() {
      if (closed) throw Error('closed save');
      active.delete(key);
      used-=buffer.length;
      closed=true;
    }
    return {
      exists:files.has(key) || empty.has(key),
      write(at,bytes) {
        if (closed || !Number.isSafeInteger(at) || at<0 || !(bytes instanceof Uint8Array))
          throw Error('invalid save write');
        if (prepared) throw Error('save commit in progress');
        if (failed) return false;
        if (!bytes.length) return true;
        const end=at+bytes.length;
        if (end>buffer.length) {
          const available=maxBytes-used+buffer.length;
          if (end>available) {failed=true;return false;}
          const capacity=Math.min(available,Math.max(end,Math.min(131072,maxBytes),buffer.length*2));
          const larger=new Uint8Array(capacity);
          larger.set(buffer);
          used+=capacity-buffer.length;
          buffer=larger;
        }
        buffer.set(bytes,at);
        size=Math.max(size,end);
        return true;
      },
      read(at,n) {
        if (closed) throw Error('closed save');
        return buffer.slice(at,Math.min(size,at+n));
      },
      prepare() {
        if (closed || prepared) throw Error('invalid save prepare');
        if (!commit || !size || failed) return;
        prepared={leaf,bytes:buffer.slice(0,size),modifiedMs:clock()};
        return Promise.resolve().then(()=>commit({...prepared,bytes:prepared.bytes.slice()}))
          .then(()=>{prepared.done=true;});
      },
      close() {
        if (commit && size && !failed && !prepared?.done) throw Error('uncommitted save');
        finish();
        if (failed) {empty.delete(key);return false;}
        // The guest CRT creates, closes, and reopens the empty file in
        // update mode. Keep that handle-visible state out of the save list.
        if (!size) {
          empty.set(key,{leaf,bytes:new Uint8Array(),modifiedMs:clock()});
          return true;
        }
        empty.delete(key);
        const previous=files.get(key);
        used+=size-(previous?.bytes.length??0);
        files.set(key,prepared??{leaf,bytes:buffer.slice(0,size),modifiedMs:clock()});
        return true;
      },
      abort() {finish();empty.delete(key);}
    };
  }
  function metadata(row) {
    if (row) return {path:row.leaf,bytes:row.bytes.length,modifiedMs:row.modifiedMs,directory:false};
  }
  return {
    create,
    stat:path=>metadata(lookup(path)),
    read:path=>files.get(keyOf(path))?.bytes.slice(),
    reader(path) {
      const row=lookup(path);
      // Each reader pins its original close generation without a full
      // private copy. Only the requested range crosses the API.
      if (row) return (offset,n)=>row.bytes.slice(offset,offset+n);
    },
    list:()=>[...files.values()].filter(r=>/\.ess$/i.test(r.leaf)).map(metadata),
    stats:()=>({used,files:files.size,writers:active.size})
  };
}
