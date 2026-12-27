// Isolated, in-memory stream staging. A successful close publishes a
// candidate, not a durable save. No host or game mount is consulted.
import {saveLeaf} from './profile.mjs';

export function saveVolume({maxBytes=64*1024*1024,clock=Date.now}={}) {
  if (!Number.isSafeInteger(maxBytes) || maxBytes<1 || maxBytes>0x7fffffff)
    throw RangeError('invalid save quota');
  const files=new Map(),active=new Set();
  let used=0;
  const lookup=path=>files.get(saveLeaf(path)?.toLowerCase());
  function create(path) {
    const leaf=saveLeaf(path);
    if (!leaf) throw Error('invalid save path');
    const key=leaf.toLowerCase();
    if (active.has(key)) return;
    active.add(key);
    let buffer=new Uint8Array(0),size=0,failed=false,closed=false;
    function finish() {
      if (closed) throw Error('closed save');
      active.delete(key);
      used-=buffer.length;
      closed=true;
    }
    return {
      exists:files.has(key),
      write(at,bytes) {
        if (closed || !Number.isSafeInteger(at) || at<0 || !(bytes instanceof Uint8Array))
          throw Error('invalid save write');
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
      close() {
        finish();
        if (failed || !size) return false;
        const previous=files.get(key);
        used+=size-(previous?.bytes.length??0);
        files.set(key,{leaf,bytes:buffer.slice(0,size),modifiedMs:clock()});
        return true;
      },
      abort:finish
    };
  }
  function metadata(row) {
    if (row) return {path:row.leaf,bytes:row.bytes.length,modifiedMs:row.modifiedMs,directory:false};
  }
  return {
    create,
    stat:path=>metadata(lookup(path)),
    read:path=>lookup(path)?.bytes.slice(),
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
