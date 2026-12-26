// The release pins catalog, catalogBytes, wasmSha256 and wasmBytes. Only
// verified bytes enter the compiler. Do not instantiate until the final digest.
const key = s => typeof s === 'string' && /^[0-9a-f]{64}$/.test(s);
async function checked(bytes, length, sha) {
  if (!(bytes instanceof Uint8Array) || bytes.length !== length) throw Error('engine length');
  const hash = new Uint8Array(await crypto.subtle.digest('SHA-256',bytes));
  if (Array.from(hash,b=>b.toString(16).padStart(2,'0')).join('') !== sha)
    throw Error('engine digest mismatch');
  return bytes;
}

export async function compileEngine({ session, base, release, decodeZstd, createHash, signal, readAhead = 2 }) {
  if (!Number.isInteger(readAhead) || readAhead<0 || readAhead>2) throw RangeError('readAhead');
  const {catalog, catalogBytes, wasmSha256, wasmBytes} = release;
  if (!key(catalog) || !key(wasmSha256) || !Number.isSafeInteger(wasmBytes) || wasmBytes<8 ||
      !Number.isSafeInteger(catalogBytes) || catalogBytes<1 || catalogBytes>65536)
    throw Error('invalid release');
  const {transport,manifests}=session;
  const root=String(base).replace(/\/$/,'')+'/';
  const url=root+'catalog/'+catalog+'.json';
  if (manifests.has(url) && manifests.get(url)!==catalogBytes) throw Error('conflicting catalog sizes');
  manifests.set(url,catalogBytes);
  const data=await transport.readManifest(url,{signal,priority:'blocking'});
  const meta=JSON.parse(new TextDecoder().decode(await checked(data,catalogBytes,catalog)));
  if (meta.schema!==1 || meta.bytes!==wasmBytes || meta.sha256!==wasmSha256 ||
      ![262144,1048576].includes(meta.blockBytes) || !Array.isArray(meta.objects))
    throw Error('engine metadata');
  let position=0;
  const jobs=[];
  for (const [id,total,rows] of meta.objects) {
    if (!key(id) || !Number.isSafeInteger(total) || total<1 || total>16*1024*1024 ||
        !Array.isArray(rows) || !rows.length) throw Error('invalid engine object');
    let offset=0;
    for (const [size,codec,encoded,raw] of rows) {
      const length=Math.min(wasmBytes-position,meta.blockBytes);
      if (!Number.isSafeInteger(size) || size<1 || size>length || offset+size>total ||
          ![0,1].includes(codec) || (!codec && size!==length) || !key(encoded) || !key(raw))
        throw Error('invalid engine chunk');
      jobs.push({url:root+'engine/'+id+'.pack',offset,size,total,codec,encoded,length,raw});
      offset+=size;
      position+=length;
    }
    if (offset!==total) throw Error('engine object gap');
  }
  if (position!==wasmBytes) throw Error('incomplete engine');
  const hash=createHash();
  const controller=new AbortController();
  const combined=signal ? AbortSignal.any([signal,controller.signal]) : controller.signal;
  // Keep at most two encoded blocks ahead of the current pull. All ranges
  // share the same pacer as assets. Only the stream consumer starts work.
  const pending=[];
  let pos=0, verified=false;
  async function fetchBlock(job) {
    try {
      const stored=await transport.readRange(job.url,job.offset,job.offset+job.size,job.total,
        {signal:combined,priority:'blocking'});
      return await checked(stored,job.size,job.encoded);
    } catch (error) {
      // A later block can fail before the head resolves. Cancel siblings and
      // expose the first failure to pull without an unhandled rejection.
      controller.abort(error);
    }
  }
  const stream=new ReadableStream({
    async pull(dst) {
      combined.throwIfAborted();
      if (pos===jobs.length) {
        if (await hash.digest('hex')!==wasmSha256) throw Error('whole module digest mismatch');
        verified=true;
        dst.close();
        return;
      }
      while (pending.length<=readAhead && pos+pending.length<jobs.length)
        pending.push(fetchBlock(jobs[pos+pending.length]));
      const job=jobs[pos++];
      const stored=await pending.shift();
      combined.throwIfAborted();
      const bytes=job.codec ? await decodeZstd(stored,{maxOutputLength:job.length}) : stored;
      await checked(bytes,job.length,job.raw);
      combined.throwIfAborted();
      hash.update(bytes);
      dst.enqueue(bytes);
    },
    cancel(reason) { controller.abort(reason); }
  },{highWaterMark:1});
  try {
    const response=new Response(stream,{headers:{'Content-Type':'application/wasm'}});
    const module=await WebAssembly.compileStreaming(response);
    if (!verified) throw Error('unverified module');
    return module;
  } finally {
    controller.abort();
  }
}
