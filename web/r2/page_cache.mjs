// OPFS is an optional wire cache, not a source of file or Mod identity.
// The caller resolves the current catalog first and checks the decoded hash.
const MiB=1024*1024;
const nameOf=p=>[p.hash,p.raw,p.stored,p.codec].join('.');
const pattern=/^[a-f0-9]{64}\.([1-9]\d{0,4})\.([1-9]\d{0,4})\.[0-3]$/;

export async function openPageCache(storage=globalThis.navigator?.storage,{outdoor=false}={}) {
  // Keep the original diagnostic budget by default. The player also needs
  // space for the exterior working set and the corresponding index shards.
  const diskLimit=(outdoor?320:160)*MiB,slots=outdoor?5120:4096;
  if (!storage?.getDirectory) return null;
  try {
    const root=await storage.getDirectory();
    const dir=await root.getDirectoryHandle('reoblivion-pages-v1',{create:true});
    const files=new Map(),pending=new Map(),reading=new Set();
    // Index previous releases during the existing directory scan. A change
    // in Zstd block layout can change length without changing the predictor.
    // Only consider entries seen at mount and still present at lookup.
    const soundLengths=new Map();
    let used=0,queued=0,written=0,dropped=0,droppedBytes=0;
    function drop(bytes) { dropped++; droppedBytes+=bytes.length; }
    for await (const [name,entry] of dir.entries()) {
      const match=pattern.exec(name);
      if (!match || entry.kind!=='file' || +match[1]>65536 || +match[2]>+match[1]) continue;
      files.set(name,+match[2]);
      const codec=name.at(-1);
      if ((codec==='2' || codec==='3') && +match[2]<+match[1]) {
        const id=name.slice(0,64)+'.'+match[1]+'.'+codec;
        // Keep a second candidate in case the shortest entry is corrupt.
        const lengths=soundLengths.get(id);
        if (!lengths) soundLengths.set(id,[+match[2]]);
        else {
          lengths.push(+match[2]);
          lengths.sort((a,b)=>a-b);
          if (lengths.length>2) lengths.pop();
        }
      }
      used+=+match[2];
    }
    const {quota,usage}=await storage.estimate();
    let allowance=Math.max(0,(quota-usage-32*MiB)/4);
    let tail=Promise.resolve();
    const deferred=new Map();
    const room=size=>queued+size<=4*MiB && pending.size<128;

    function enqueue(name,bytes) {
      // Keep exactly one immutable page, never a whole merged response.
      const owned=new Uint8Array(bytes); // Buffer.slice() can retain the merged transport buffer.
      pending.set(name,owned);
      queued+=owned.length;
      tail=tail.then(()=>store(name,owned));
    }

    // A deferred entry has no owned bytes. Only retry from the verified
    // memory cache while the original wire representation is still there.
    function refill() {
      for (const [name,{length,lookup}] of deferred) {
        if (!room(length)) break;
        deferred.delete(name);
        let bytes;
        try { bytes=lookup(); } catch { /* Optional cache lookup failed. */ }
        if (allowance>=length && bytes instanceof Uint8Array && bytes.length===length) enqueue(name,bytes);
        else { dropped++; droppedBytes+=length; }
      }
    }

    // Start with existing files as eviction candidates. Reads and successful
    // writes move entries to the end. Never evict a busy page in this session.
    async function store(name,bytes) {
      let stream;
      try {
        if (!(allowance>=bytes.length)) { drop(bytes); return; }
        const old=files.get(name)??0;
        if (!old) {
          for (const [candidate,size] of files) {
            if (used+bytes.length<=diskLimit && files.size<slots) break;
            if (reading.has(candidate) || pending.has(candidate)) continue;
            try { await dir.removeEntry(candidate); }
            catch (error) {
              // Another tab can evict the same file after our directory
              // scan. Only an already absent file counts as removed.
              if (error?.name!=='NotFoundError') throw error;
            }
            used-=size;
            files.delete(candidate);
          }
          if (used+bytes.length>diskLimit || files.size>=slots) { drop(bytes); return; }
        }
        const file=await dir.getFileHandle(name,{create:true});
        stream=await file.createWritable();
        await stream.write(bytes);
        await stream.close();
        files.delete(name);
        files.set(name,bytes.length);
        used+=bytes.length-old;
        allowance-=bytes.length;
        written++;
      } catch {
        allowance=0;
        drop(bytes);
        await stream?.abort().catch(()=>{});
      } finally {
        pending.delete(name);
        queued-=bytes.length;
        refill();
      }
    }

    return {
      soundLength(page,skip) {
        if (page.codec!==2 && page.codec!==3) return;
        const lengths=soundLengths.get(page.hash+'.'+page.raw+'.'+page.codec);
        if (!lengths) return;
        for (const stored of lengths) {
          if (stored!==page.stored && stored!==skip && files.has(nameOf({...page,stored}))) return stored;
        }
      },
      has(page) {
        const name=nameOf(page);
        return files.has(name) || pending.has(name);
      },
      async read(page) {
        const name=nameOf(page);
        const waiting=pending.get(name);
        if (waiting) return waiting.slice(); // Keep queued storage immutable until commit.
        if (!files.has(name)) return null;
        reading.add(name);
        try {
          const file=await (await dir.getFileHandle(name)).getFile();
          if (file.size!==page.stored) return null;
          const bytes=new Uint8Array(await file.arrayBuffer());
          files.delete(name);
          files.set(name,page.stored);
          return bytes;
        } catch { return null; }
        finally { reading.delete(name); }
      },
      write(page,bytes,lookup) {
        const name=nameOf(page);
        if (pending.has(name) || deferred.has(name)) return;
        if (!(allowance>=bytes.length)) return drop(bytes);
        if (room(bytes.length)) return enqueue(name,bytes);
        if (typeof lookup!=='function' || bytes.length>65536 || deferred.size>=128) return drop(bytes);
        deferred.set(name,{length:bytes.length,lookup});
      },
      async flush() {
        let current;
        do { current=tail; await current; } while (current!==tail);
      },
      stats:()=>({written,dropped,droppedBytes,queued,used})
    };
  } catch { return null; }
}
