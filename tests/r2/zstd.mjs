import test from 'node:test';
import assert from 'node:assert/strict';
import { wasmDecoder, browserDecoder, nativeZstdSupported } from '../../web/r2/zstd.mjs';

test('bounded Zstd destination and copy isolation', () => {
  const heap = new Uint8Array(131080);
  const decode = wasmDecoder({
    HEAPU8:heap, _malloc:n => n === 131072 ? 8 : 0,
    _ZSTD_decompress(dst, limit, src, size) {
      assert.equal(limit, 8);
      heap.fill(heap[src], dst, dst + limit);
      return size === 1 ? 8 : -1;
    }
  });
  const opts = {maxOutputLength:8};
  const a = decode(Uint8Array.of(7), opts);
  decode(Uint8Array.of(9), opts);
  assert.deepEqual(a, new Uint8Array(8).fill(7));
  assert.throws(() => decode(Uint8Array.of(7,8), opts), /invalid/);
  assert.throws(() => decode(new Uint8Array(65537), opts), /bounds/);
  assert.throws(() => decode(Uint8Array.of(1), {maxOutputLength:65537}), /bounds/);
});

test('unsupported browsers fail explicitly without Wasm', async () => {
  if (!nativeZstdSupported()) await assert.rejects(browserDecoder(), /unsupported/);
  else assert.equal(typeof await browserDecoder(), 'function');
});

test('larger engine scratch pair uses explicit capacity and retains per-request bounds',()=>{
  const capacity=262144;
  const heap=new Uint8Array(capacity*2+8);
  const mod={HEAPU8:heap,_malloc:n=>n===capacity*2?8:0,
    _ZSTD_decompress(dst,limit,src,size) {
      assert.equal(dst-src,capacity);
      heap.copyWithin(dst,src,src+size);
      return size;
    }};
  const decode=wasmDecoder(mod,capacity);
  const payload=new Uint8Array(capacity).fill(11);
  assert.deepEqual(decode(payload,{maxOutputLength:capacity}),payload);
  assert.throws(()=>decode(payload,{maxOutputLength:capacity+1}),/bounds/);
  assert.throws(()=>wasmDecoder(mod,123456789),/block size/);
});
