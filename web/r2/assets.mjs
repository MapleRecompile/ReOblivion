import { createSession } from './transport.mjs';

const PAGE = 65536, PAGES = 256, ROW = 82;
const GROUPS = ['shared','menu','esm','meshes','textures','sounds','voices','video','misc'];
const hex = bytes => Array.from(bytes, b => b.toString(16).padStart(2, '0')).join('');
const digest = s => typeof s === 'string' && /^[0-9a-f]{64}$/.test(s);

async function check(bytes, size, hash, kind) {
  if (!(bytes instanceof Uint8Array) || bytes.length !== size ||
      hex(new Uint8Array(await crypto.subtle.digest('SHA-256', bytes))) !== hash)
    throw new Error(kind + ' digest or length mismatch');
  return bytes;
}

function descriptor(index, row, expected) {
  const bytes = index.subarray(row * ROW, (row + 1) * ROW);
  const view = new DataView(bytes.buffer, bytes.byteOffset, ROW);
  const [total, offset, stored, raw] = [64,68,72,76].map(i => view.getUint32(i, true));
  const group = GROUPS[bytes[80]], codec = bytes[81];
  if (!group || codec > 1 || raw !== expected || !stored || stored > raw ||
      (!codec && stored !== raw) || offset + stored > total || total > 16 * 1024 * 1024)
    throw new Error('invalid page descriptor');
  const hash = hex(bytes.subarray(0,32));
  return { key: hash + ':' + raw, hash, total, offset, stored, raw, codec,
    path: 'assets/' + group + '/' + hex(bytes.subarray(32,64)) + '.pack' };
}

export async function openAssets({
  base, catalog, catalogBytes, session, transportOptions, decodeZstd, cacheBytes = 64 * 1024 * 1024
}) {
  if (!digest(catalog) || !Number.isSafeInteger(catalogBytes) || catalogBytes < 1 ||
      catalogBytes > PAGE || !Number.isSafeInteger(cacheBytes) || cacheBytes < 0)
    throw new RangeError('invalid catalog or cache budget');
  const root = String(base).replace(/\/$/, '') + '/';
  const { manifests, transport } = session ?? createSession(transportOptions);
  const cache = new Map(), flights = new Map();
  let used = 0;
  function cached(key) {
    const data = cache.get(key);
    if (data) {
      cache.delete(key);
      cache.set(key, data);
    }
    return data ?? flights.get(key);
  }
  function track(key, promise) {
    const pending = promise.then(data => {
      if (data.length <= cacheBytes) {
        while (used + data.length > cacheBytes) {
          const oldest = cache.keys().next().value;
          used -= cache.get(oldest).length;
          cache.delete(oldest);
        }
        cache.set(key, data);
        used += data.length;
      }
      return data;
    }).finally(() => flights.delete(key));
    flights.set(key, pending);
    return pending;
  }

  const url = root + 'catalog/' + catalog + '.json';
  manifests.set(url, catalogBytes);
  const bytes = await check(await transport.readManifest(url), catalogBytes, catalog, 'catalog');
  const meta = JSON.parse(new TextDecoder('utf-8', {fatal:true}).decode(bytes));
  if (meta.schema !== 1 || meta.pageBytes !== PAGE || meta.indexPages !== PAGES ||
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

  function indexFor(file, shard) {
    const hash = file.indexes[shard];
    const size = ROW * Math.min(PAGES, Math.ceil(file.bytes / PAGE) - shard * PAGES);
    const path = root + 'index/' + hash + '.bin';
    if (manifests.has(path) && manifests.get(path) !== size) throw new Error('index length conflict');
    manifests.set(path, size);
    return cached(path) ?? track(path, transport.readManifest(path).then(data =>
      check(data, size, hash, 'index')));
  }

  async function unpack(page, data) {
    if (page.codec) {
      if (!decodeZstd) throw new Error('Zstd decoder required');
      data = await decodeZstd(data, {maxOutputLength:page.raw});
    }
    await check(data, page.raw, page.hash, 'page');
    // Own exactly one page, without retaining a merged range or decoder slab.
    return new Uint8Array(data);
  }

  function resolvePages(pages) {
    const result = [];
    for (let i = 0; i < pages.length;) {
      const first = pages[i], hit = cached(first.key);
      if (hit) {
        result.push(hit);
        i++;
        continue;
      }
      let end = first.offset;
      const run = new Map();
      for (; i < pages.length; i++) {
        const p = pages[i];
        if (p.path !== first.path || p.total !== first.total || p.offset !== end ||
            end + p.stored - first.offset > 128 * 1024 || run.has(p.key) ||
            cache.has(p.key) || flights.has(p.key)) break;
        run.set(p.key, p);
        end += p.stored;
      }
      const range = transport.readRange(root + first.path, first.offset, end, first.total);
      for (const page of run.values()) {
        const start = page.offset - first.offset;
        result.push(track(page.key, range.then(data =>
          unpack(page, data.subarray(start, start + page.stored)))));
      }
    }
    return Promise.all(result);
  }

  return {
    files: Object.freeze([...files.values()].map(({path,bytes,sha256,fatTime}) => Object.freeze({path,bytes,sha256,fatTime}))),
    stats: () => ({cachedBytes:used, inFlight:flights.size}),
    async readAt(name, start, length) {
      const file = files.get(name.toLowerCase());
      if (!file) throw new Error('unknown asset');
      if (!Number.isSafeInteger(start) || !Number.isSafeInteger(length) ||
          start < 0 || length < 0 || length > file.bytes - start) throw new RangeError('out of bounds');
      const result = new Uint8Array(length);
      const end = start + length;
      while (start < end) {
        const shard = Math.floor(start / (PAGE * PAGES));
        const index = await indexFor(file, shard);
        const pages = [];
        for (let n = Math.floor(start / PAGE); n * PAGE < end && n < (shard + 1) * PAGES; n++)
          pages.push(descriptor(index, n % PAGES, Math.min(PAGE, file.bytes - n * PAGE)));
        for (const page of await resolvePages(pages)) {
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
