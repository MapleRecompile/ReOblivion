const PAGE = 65536;

function validate(bytes, limit) {
  if (!(bytes instanceof Uint8Array) || !bytes.length || bytes.length > PAGE ||
      !Number.isInteger(limit) || limit < 1 || limit > PAGE)
    throw new RangeError('invalid Zstd page bounds');
}

export function nativeZstdSupported() {
  try { new DecompressionStream('zstd'); return true; }
  catch { return false; }
}

// N0 declares an exact decoded length. Never collect an unbounded response.
export async function decodeNative(bytes, {maxOutputLength: limit}) {
  validate(bytes, limit);
  const output = new Uint8Array(limit);
  const reader = new Blob([bytes]).stream().pipeThrough(new DecompressionStream('zstd')).getReader();
  let offset = 0;
  try {
    for (;;) {
      const {done, value} = await reader.read();
      if (done) break;
      if (value.length > limit - offset) throw new RangeError('Zstd output exceeds page');
      output.set(value, offset);
      offset += value.length;
    }
  } finally {
    await reader.cancel().catch(() => {});
    reader.releaseLock();
  }
  if (offset !== limit) throw new Error('Zstd length mismatch');
  return output;
}

// Allocate a single scratch pair per dedicated Emscripten instance. Calls
// are synchronous and return copies, so concurrent consumers cannot alias.
export function wasmDecoder(module) {
  const ptr = module._malloc(PAGE * 2);
  if (!ptr) throw new Error('Zstd allocation failed');
  return (bytes, {maxOutputLength: limit}) => {
    validate(bytes, limit);
    const dst = ptr + PAGE;
    module.HEAPU8.set(bytes, ptr);
    const n = module._ZSTD_decompress(dst, limit, ptr, bytes.length);
    if (n !== limit) throw new Error('invalid Zstd frame or output length');
    return module.HEAPU8.slice(dst, dst + n);
  };
}

export async function browserDecoder(loadWasm) {
  if (nativeZstdSupported()) return decodeNative;
  if (!loadWasm) throw new Error('Zstd unsupported, provide a Wasm decoder');
  return wasmDecoder(await loadWasm());
}
