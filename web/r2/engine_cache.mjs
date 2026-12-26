// Dedicated OPFS directory for immutable compressed Wasm blocks. Neither a
// file name nor a successful write substitutes for the reader's digest check.
const MiB=1024*1024;
const blockName=({encoded,size})=>encoded+'.'+size;

export async function openEngineCache(jobs,storage=globalThis.navigator?.storage) {
  if (!storage?.getDirectory) return null;
  try {
    const root=await storage.getDirectory();
    const dir=await root.getDirectoryHandle('reoblivion-engine-v1',{create:true});
    const wanted=new Set(jobs.map(blockName));
    const present=new Set(),stale=[];
    let remaining=64*MiB;
    for await (const [key,handle] of dir.entries()) {
      if (handle.kind!=='file' || !/^[a-f0-9]{64}\.[1-9]\d{0,6}$/.test(key)) continue;
      const size=Number(key.slice(65));
      remaining-=size;
      if (wanted.has(key)) present.add(key);
      else stale.push([key,size]);
    }
    // Reclaim obsolete blocks only to make room, never user files or saves.
    let need=0;
    for (const key of wanted) if (!present.has(key)) need+=Number(key.slice(65));
    for (const [key,size] of stale) {
      if (remaining>=need) break;
      await dir.removeEntry(key);
      remaining+=size;
    }
    const {usage,quota}=await storage.estimate();
    let budget=Math.max(0,(quota-usage-32*MiB)/4);
    return {
      async read(job) {
        const key=blockName(job);
        if (!present.has(key)) return null;
        try {
          const file=await (await dir.getFileHandle(key)).getFile();
          if (file.size===job.size) return new Uint8Array(await file.arrayBuffer());
        } catch { /* Eviction or unavailable storage is a cache miss. */ }
        return null;
      },
      async write(job,bytes) {
        const key=blockName(job);
        const extra=present.has(key)?0:job.size;
        if (!(budget>=job.size) || extra>remaining) return;
        budget-=job.size;
        remaining-=extra;
        let stream;
        try {
          const file=await dir.getFileHandle(key,{create:true});
          stream=await file.createWritable();
          await stream.write(bytes);
          await stream.close();
          present.add(key);
        } catch {
          budget=0;
          await stream?.abort().catch(()=>{});
        }
      }
    };
  } catch {
    return null;
  }
}
