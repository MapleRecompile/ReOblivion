import { createSession } from './transport.mjs';

const PAGE = 65536, PAGES = 256, ROW = 82;
const GROUPS = ['shared','menu','esm','meshes','textures','sounds','voices','video','misc'];
// Each page resolves two 32-byte keys and verifies one digest. Avoid a
// callback, temporary string and array slot per byte on this path.
const nativeHex = Uint8Array.prototype.toHex;
const pairs = nativeHex ? null : Array.from({length:256}, (_, n) => n.toString(16).padStart(2, '0'));
function hex(bytes) {
  if (nativeHex) return nativeHex.call(bytes);
  let value = '';
  for (let i=0; i<bytes.length; i++) value += pairs[bytes[i]];
  return value;
}
const digest = s => typeof s === 'string' && /^[0-9a-f]{64}$/.test(s);

async function check(bytes, size, hash, kind) {
  if (!(bytes instanceof Uint8Array) || bytes.length !== size ||
      hex(new Uint8Array(await crypto.subtle.digest('SHA-256', bytes))) !== hash)
    throw new Error(kind + ' digest or length mismatch');
  return bytes;
}

// Catalog 2 keeps each 64 KiB page independently decodable. Start at
// byte 1, preserving byte 0 and any unpaired tail. The original digest
// covers the reconstructed bytes, including headers and non-audio data.
function undoDelta(planes, stride) {
  const raw = new Uint8Array(planes.length);
  const words = (planes.length - 1) >>> 1;
  raw[0] = planes[0];
  if (!(planes.length & 1)) raw[raw.length - 1] = planes[raw.length - 1];
  // Keep both predictors local. A stereo page can have one last word
  // in the first lane, even when the byte length is even.
  const out = new DataView(raw.buffer);
  let i = 1, left = 0, right = 0;
  if (stride === 2) {
    for (; i < words; i += 2) {
      left = (left + (planes[i] | (planes[words + i] << 8))) & 65535;
      right = (right + (planes[i+1] | (planes[words + i+1] << 8))) & 65535;
      out.setUint32(2*i - 1, left | (right << 16), true);
    }
  }
  for (; i <= words; i++) {
    left = (left + (planes[i] | (planes[words + i] << 8))) & 65535;
    out.setUint16(2*i - 1, left, true);
  }
  return raw;
}

function descriptor(index, row, expected, schema) {
  const bytes = index.subarray(row * ROW, (row + 1) * ROW);
  const view = new DataView(bytes.buffer, bytes.byteOffset, ROW);
  const total = view.getUint32(64, true), offset = view.getUint32(68, true);
  const stored = view.getUint32(72, true), raw = view.getUint32(76, true);
  const group = GROUPS[bytes[80]], codec = bytes[81];
  const maxCodec = group !== 'sounds' || schema === 1 ? 1 : schema === 2 ? 3 : 4;
  if (!group || codec > maxCodec || raw !== expected || !stored || stored > raw ||
      (codec ? stored >= raw : stored !== raw) || offset + stored > total || total > 16 * 1024 * 1024)
    throw new Error('invalid page descriptor');
  const hash = hex(bytes.subarray(0,32));
  return { key: hash + ':' + raw, hash, total, offset, stored, raw, codec,
    path: 'assets/' + group + '/' + hex(bytes.subarray(32,64)) + '.pack' };
}

export async function openAssets({
  base, catalog, catalogBytes, session, transportOptions, decodeZstd, pageCache, cacheCatalog = false, cacheBytes = 64 * 1024 * 1024
}) {
  if (!digest(catalog) || !Number.isSafeInteger(catalogBytes) || catalogBytes < 1 ||
      catalogBytes > PAGE || !Number.isSafeInteger(cacheBytes) || cacheBytes < 0)
    throw new RangeError('invalid catalog or cache budget');
  const root = String(base).replace(/\/$/, '') + '/';
  const { manifests, transport } = session ?? createSession(transportOptions);
  // Keep verified wire pages and indexes under one byte limit. Decoded
  // copies use spare space only and are the first to go under pressure.
  const cache = new Map(), hot = new Map(), flights = new Map();
  let stored = 0, decoded = 0, restores = 0;
  function touch(map, key) {
    const entry = map.get(key);
    if (entry) {
      map.delete(key);
      map.set(key, entry);
    }
    return entry;
  }
  function trimDecoded(extra) {
    while (hot.size && stored + decoded + extra > cacheBytes) {
      const key = hot.keys().next().value;
      decoded -= hot.get(key).length;
      hot.delete(key);
    }
  }
  function remember(key, data) {
    if (stored + data.length <= cacheBytes && cache.has(key)) {
      trimDecoded(data.length);
      hot.set(key, data);
      decoded += data.length;
    }
    return data;
  }
  function track(key, promise) {
    const pending = promise.finally(() => flights.delete(key));
    flights.set(key, pending);
    return pending;
  }
  function cached(key) {
    const entry = touch(cache, key);
    if (!entry) return flights.get(key);
    if (!entry.page) return entry.bytes;
    const hit = touch(hot, key) ?? flights.get(key);
    if (hit) return hit;
    restores++;
    return track(key, unpack(entry.page, entry.bytes).then(data => remember(key, data)));
  }
  function insert(key, bytes, page) {
    if (bytes.length > cacheBytes) return false;
    trimDecoded(bytes.length);
    while (stored + bytes.length > cacheBytes) {
      const oldest = cache.keys().next().value;
      stored -= cache.get(oldest).bytes.length;
      cache.delete(oldest);
    }
    cache.set(key, {bytes, page});
    stored += bytes.length;
    return true;
  }

  const url = root + 'catalog/' + catalog + '.json';
  manifests.set(url, catalogBytes);
  // Only the current, pinned asset catalog is eligible. Never reuse a
  // mutable release document or bypass validation of the mounted files.
  let restoredCatalogBytes=0,restoredIndexes=0,restoredIndexBytes=0;
  const bytes = await metadata(url,catalog,catalogBytes,'catalog',cacheCatalog && pageCache);
  const meta = JSON.parse(new TextDecoder('utf-8', {fatal:true}).decode(bytes));
  if (![1, 2, 3].includes(meta.schema) || meta.pageBytes !== PAGE || meta.indexPages !== PAGES ||
      JSON.stringify(meta.groups) !== JSON.stringify(GROUPS) || !Array.isArray(meta.files))
    throw new Error('unsupported catalog');
  const files = new Map();
  for (const file of meta.files) {
    const name = file.path.toLowerCase();
    if (!name || files.has(name) || !Number.isSafeInteger(file.bytes) || file.bytes < 0 ||
        !Array.isArray(file.indexes) || file.indexes.length !== Math.ceil(file.bytes / (PAGE * PAGES)) ||
        !file.indexes.every(digest)) throw new Error('invalid catalog file');
    files.set(name, file);
  }

  // Build these closures outside the request scope. They retain a key,
  // never the decoded response or its merged transport buffer.
  const resident=(key,codec=0)=>()=>{
    const entry=cache.get(key);
    return (entry?.page?.codec??0)===codec?entry?.bytes:undefined;
  };
  async function metadata(path,hash,size,kind,storage,options) {
    // Both metadata types are uncompressed and fit in one cache slot.
    const page={hash,raw:size,stored:size,codec:0};
    let data=storage && storage.has(page) ? await storage.read(page) : null;
    if (data) {
      try {
        await check(data,size,hash,kind);
        if (kind==='catalog') restoredCatalogBytes=size;
        else {
          restoredIndexes++;
          restoredIndexBytes+=size;
        }
      } catch { data=null; }
    }
    if (!data) {
      data=await check(await transport.readManifest(path,options),size,hash,kind);
      if (storage) storage.write(page,data,kind==='index'?resident(path):undefined);
    }
    if (kind==='index') insert(path,data);
    return data;
  }

  function indexFor(file, shard, options) {
    const hash = file.indexes[shard];
    const size = ROW * Math.min(PAGES, Math.ceil(file.bytes / PAGE) - shard * PAGES);
    const path = root + 'index/' + hash + '.bin';
    if (manifests.has(path) && manifests.get(path) !== size) throw new Error('index length conflict');
    manifests.set(path, size);
    return cached(path) ?? track(path,metadata(path,hash,size,'index',pageCache,options));
  }

  let decodeRice;
  async function unpack(page, data) {
    if (page.codec === 4) {
      // Existing mounts need neither the Rice module nor an extra request.
      decodeRice ??= (await import('./sound_rice.mjs')).decodeRice;
      data = decodeRice(data, page.raw);
    } else if (page.codec) {
      if (!decodeZstd) throw new Error('Zstd decoder required');
      // A synchronous decoder can lend the same slab on its next call.
      // Own its output before yielding, including during digest verification.
      const decoded = decodeZstd(data, {maxOutputLength:page.raw});
      data = decoded instanceof Uint8Array ? decoded : await decoded;
      if (page.codec > 1) {
        if (!(data instanceof Uint8Array) || data.length !== page.raw)
          throw new Error('sound delta length mismatch');
        data = undoDelta(data, page.codec - 1);
      }
    }
    // Rice and delta reconstruction allocate private pages. Bound other
    // outputs before copying, and verify exactly the bytes that enter cache.
    if (page.codec <= 1) {
      if (!(data instanceof Uint8Array) || data.length !== page.raw)
        throw new Error('page digest or length mismatch');
      data = new Uint8Array(data);
    }
    return check(data, page.raw, page.hash, 'page');
  }

  let restoredPages=0, restoredBytes=0;
  async function accept(page,bytes,local=false) {
    const raw=await unpack(page,bytes);
    if (!page.codec) insert(page.key,raw);
    else if (insert(page.key,new Uint8Array(bytes),page)) remember(page.key,raw);
    if (local) {
      restoredPages++;
      restoredBytes+=page.stored;
    } else pageCache?.write(page,bytes,resident(page.key,page.codec));
    return raw;
  }

  function localCopy(page) {
    if (pageCache?.has(page)) return page;
    return alternateSound(page);
  }
  function alternateSound(page,skip) {
    if (!pageCache?.soundLength) return;
    // Only Rice can borrow a different predictor. Two encodings can have
    // the same length, so exclude a failed candidate by codec and size.
    if (page.codec===4) {
      if (!decodeZstd) return;
      const {hash,raw}=page;
      let best;
      for (const codec of [3,2]) {
        const failed=skip?.codec===codec ? skip.stored : undefined;
        const stored=pageCache.soundLength({hash,raw,codec},failed);
        if (Number.isInteger(stored) && stored>0 && stored<raw && stored!==failed &&
            (!best || stored<best.stored)) best={...page,codec,stored};
      }
      return best;
    }
    if (page.codec!==2 && page.codec!==3) return;
    const stored=pageCache.soundLength(page,skip?.stored);
    if (Number.isInteger(stored) && stored>0 && stored<page.raw && stored!==page.stored && stored!==skip?.stored)
      return {...page,stored};
  }
  async function restore(page,local,options) {
    // A prior release can supply the same decoded sound page. Verify its
    // decoded hash as usual and count actual disk bytes. Any repair must
    // use the current catalog's range and length.
    // Try at most two local encodings, even with many old releases.
    for (let attempt=0;local && attempt<2;attempt++) {
      const bytes=await pageCache.read(local);
      if (bytes?.length===local.stored) {
        try { return await accept(local,bytes,true); }
        catch { /* Reject a bad digest or decoder failure. */ }
      }
      if (!attempt) local=alternateSound(page,local);
    }
    const data=await transport.readRange(root+page.path,page.offset,page.offset+page.stored,page.total,options);
    return accept(page,data);
  }

  // The page worker requests one page at a time. Avoid building a
  // coalescing run or wrapping hits and joined reads in Promise.all.
  function resolveOne(page,options) {
    const hit = cached(page.key);
    if (hit) return hit;
    const local = localCopy(page);
    if (local) return track(page.key,restore(page,local,options));
    const range = transport.readRange(root + page.path, page.offset, page.offset + page.stored, page.total, options);
    return track(page.key,range.then(data => accept(page,data)));
  }

  function resolvePages(pages,options) {
    const result = [];
    for (let i = 0; i < pages.length;) {
      const first = pages[i], hit = cached(first.key);
      if (hit) {
        result.push(hit);
        i++;
        continue;
      }
      const local = localCopy(first);
      if (local) {
        result.push(track(first.key,restore(first,local,options)));
        i++;
        continue;
      }
      let end = first.offset;
      const run = new Map();
      for (; i < pages.length; i++) {
        const p = pages[i];
        if (p.path !== first.path || p.total !== first.total || p.offset !== end ||
            end + p.stored - first.offset > 128 * 1024 || run.has(p.key) ||
            cache.has(p.key) || flights.has(p.key) || localCopy(p)) break;
        run.set(p.key, p);
        end += p.stored;
      }
      const range = transport.readRange(root + first.path, first.offset, end, first.total, options);
      for (const page of run.values()) {
        const start = page.offset - first.offset;
        result.push(track(page.key,range.then(data=>
          accept(page,data.subarray(start,start+page.stored)))));
      }
    }
    return Promise.all(result);
  }

  return {
    files: Object.freeze([...files.values()].map(({path,bytes,sha256,fatTime}) => Object.freeze({path,bytes,sha256,fatTime}))),
    flush: async () => pageCache?.flush(),
    stats: () => ({...(pageCache?{disk:{...pageCache.stats(),restoredCatalogBytes,restoredPages,restoredBytes,restoredIndexes,restoredIndexBytes}}:{}),
                  cachedBytes:stored + decoded, storedBytes:stored, decodedBytes:decoded,
                  restores, inFlight:flights.size}),
    async readAt(name, start, length, {priority}={}) {
      const file = files.get(name.toLowerCase());
      if (!file) throw new Error('unknown asset');
      if (!Number.isSafeInteger(start) || !Number.isSafeInteger(length) ||
          start < 0 || length < 0 || length > file.bytes - start) throw new RangeError('out of bounds');
      const options = {priority};
      const skip = start % PAGE;
      if (length && length <= PAGE - skip) {
        const n = Math.floor(start / PAGE), shard = Math.floor(n / PAGES);
        const index = indexFor(file, shard, options);
        const row = index instanceof Uint8Array ? index : await index;
        const page = descriptor(row, n % PAGES, Math.min(PAGE, file.bytes - n * PAGE), meta.schema);
        const payload = priority === 'blocking' ? {priority, pageGroup:file.indexes[shard]} : options;
        const hit = resolveOne(page,payload);
        const data = hit instanceof Uint8Array ? hit : await hit;
        // A worker may transfer the result. Never detach a cached or
        // shared in-flight page, even for full pages or Node Buffers.
        return new Uint8Array(skip || length !== data.length ? data.subarray(skip, skip + length) : data);
      }
      const result = new Uint8Array(length);
      const end = start + length;
      while (start < end) {
        const shard = Math.floor(start / (PAGE * PAGES));
        const index = await indexFor(file, shard, options);
        const pages = [];
        for (let n = Math.floor(start / PAGE); n * PAGE < end && n < (shard + 1) * PAGES; n++)
          pages.push(descriptor(index, n % PAGES, Math.min(PAGE, file.bytes - n * PAGE), meta.schema));
        // Use the index digest to group payloads without exposing the file record.
        const payload = priority === 'blocking' ? {priority, pageGroup:file.indexes[shard]} : options;
        for (const page of await resolvePages(pages, payload)) {
          const skip = start % PAGE;
          const part = page.subarray(skip, skip + end - start);
          result.set(part, length - (end - start));
          start += part.length;
        }
      }
      return result;
    }
  };
}
