// Isolated stream staging. An optional commit hook must succeed before
// close can publish the candidate. Never consult an asset mount.
import {saveLeaf} from './profile.mjs';

export function saveVolume({maxBytes=64*1024*1024,clock=Date.now,initial=[],commit}={}) {
  if (!Number.isSafeInteger(maxBytes) || maxBytes<1 || maxBytes>0x7fffffff)
    throw RangeError('invalid save quota');
  const files=new Map(),active=new Set(),empty=new Map();
  const rotations=new Map();
  let used=0,overwrite;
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
  // TES4 rotates a completed ESS before creating the next candidate.
  // Expose the new name to the CRT immediately, but keep the durable ESS
  // intact until the replacement and backup can commit as one generation.
  function rotate(source,target) {
    const key=keyOf(source),dest=keyOf(target);
    if (!key?.endsWith('.ess') || dest!==key.slice(0,-4)+'.bak') return;
    if (overwrite || active.has(key) || active.has(dest) || empty.has(key)) return 32;
    const old=files.get(key);
    if (!old) return 2;
    if (lookup(target)) return 183;
    rotations.set(key,{old,dest});
    files.delete(key);
    files.set(dest,{...old,leaf:saveLeaf(target)});
    return 0;
  }
  function removeBackup(path) {
    const dest=keyOf(path);
    if (!dest?.endsWith('.bak')) return;
    const key=dest.slice(0,-4)+'.ess';
    if (overwrite || active.has(dest) || active.has(key) || rotations.has(key)) return 32;
    if (!files.has(dest)) return 2;
    if (!files.has(key)) return 5;
    used-=files.get(dest).bytes.length;
    files.delete(dest);
    return 0;
  }
  function rollback(key) {
    const rotation=rotations.get(key);
    if (!rotation) return;
    files.set(key,rotation.old);
    files.delete(rotation.dest);
    rotations.delete(key);
  }
  // A manual overwrite changes the filename (location and play time).
  // Keep the selected slot pinned until the same thread closes a complete
  // replacement. The CRT may close and reopen a zero-length file first.
  function beginOverwrite(path,thread) {
    const key=keyOf(path);
    if (!key?.endsWith('.ess')) return;
    if (active.size || rotations.size || empty.size || overwrite) return 32;
    if (!files.has(key)) return 2;
    overwrite={key,thread};
    return 0;
  }
  // Both opens normally follow DeleteFileA before the next Present.
  // Discard an abandoned request before a later unrelated manual save.
  function endFrame() {
    if (!overwrite || active.size) return;
    empty.delete(overwrite.target);
    overwrite=undefined;
  }
  function create(path,thread) {
    const leaf=saveLeaf(path);
    if (!leaf) throw Error('invalid save path');
    const key=leaf.toLowerCase();
    if (active.has(key) || (key.endsWith('.bak') && (commit || rotations.has(key.slice(0,-4)+'.ess')))) return;
    if (overwrite) {
      if (thread!==overwrite.thread || (overwrite.target && overwrite.target!==key)) return;
      if (key!==overwrite.key && !/^save [0-9]+ - .+\.ess$/.test(key)) {
        // An unrelated quicksave must never consume an abandoned request.
        overwrite=undefined;
      } else {
        if (key!==overwrite.key && files.has(key)) return;
        overwrite.target=key;
      }
    }
    const replaceKey=overwrite?.key;
    active.add(key);
    let buffer=new Uint8Array(0),size=0,failed=false,closed=false;
    let prepared;
    function finish() {
      if (closed) throw Error('closed save');
      active.delete(key);
      used-=buffer.length;
      if (replaceKey && (failed || size)) overwrite=undefined;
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
        const rotation=rotations.get(key);
        if (rotation) prepared.backupLeaf=files.get(rotation.dest).leaf;
        return Promise.resolve().then(()=>commit({...prepared,replaceKey,bytes:prepared.bytes.slice()}))
          .then(()=>{prepared.done=true;});
      },
      close() {
        if (commit && size && !failed && !prepared?.done) throw Error('uncommitted save');
        finish();
        if (failed) {empty.delete(key);rollback(key);return false;}
        // The guest CRT creates, closes, and reopens the empty file in
        // update mode. Keep that handle-visible state out of the save list.
        if (!size) {
          empty.set(key,{leaf,bytes:new Uint8Array(),modifiedMs:clock()});
          return true;
        }
        empty.delete(key);
        rotations.delete(key);
        if (replaceKey) {
          const bak=replaceKey.slice(0,-4)+'.bak';
          used-=files.get(replaceKey).bytes.length+(files.get(bak)?.bytes.length??0);
          files.delete(replaceKey);
          files.delete(bak);
        }
        const previous=files.get(key);
        used+=size-(previous?.bytes.length??0);
        files.set(key,prepared??{leaf,bytes:buffer.slice(0,size),modifiedMs:clock()});
        return true;
      },
      abort() {failed=true;finish();empty.delete(key);rollback(key);}
    };
  }
  // Called only while the player is paused. Keep existing readers pinned
  // and publish the slot change only after the database commits.
  function planSlotChange(key,size,adding=false) {
    if (overwrite || active.size || rotations.has(key) || empty.has(key) || files.has(key)===adding)
      throw Error('A save is in progress. Try again in a moment.');
    const bak=key.slice(0,-4)+'.bak';
    const total=used-(files.get(key)?.bytes.length??0)-(files.get(bak)?.bytes.length??0)+size;
    if (total>maxBytes) throw Error('This save exceeds the storage limit.');
    return keep=>{
      files.delete(bak);
      if (keep) files.set(key,keep);
      else files.delete(key);
      used=total;
    };
  }
  function metadata(row) {
    if (row) return {path:row.leaf,bytes:row.bytes.length,modifiedMs:row.modifiedMs,directory:false};
  }
  return {
    create,rotate,removeBackup,beginOverwrite,endFrame,planSlotChange,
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
