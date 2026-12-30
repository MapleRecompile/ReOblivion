import test from 'node:test';
import assert from 'node:assert/strict';
import {decodeRice} from '../../web/r2/sound_rice.mjs';

// Independent reference encoder: take repeated differences on the entire
// history needed by each block, and write the code one bit at a time.
function encode(page, select) {
  const view = new DataView(page.buffer);
  const words = Array.from({length:(page.length - 1) >> 1}, (_, i) => view.getUint16(1 + i * 2, true));
  const bytes = [page[0]];
  if (!(page.length & 1)) bytes.push(page.at(-1));
  for (let start = 0; start < words.length; start += 256) {
    const [stride, order, k] = select(start / 256);
    bytes.push(((stride - 1) << 7) | (order << 4) | k);
    let offset = 0;
    function bit(value) {
      if (!offset) bytes.push(0);
      bytes[bytes.length - 1] |= (value & 1) << (7 - offset);
      offset = (offset + 1) % 8;
    }
    const history = Math.min(start, stride * order);
    const delta = words.slice(start - history, start + 256);
    for (let pass = 0; pass < order; pass++)
      for (let j = delta.length - 1; j >= stride; j--)
        delta[j] = (delta[j] - delta[j - stride]) & 65535;
    for (const value of delta.slice(history)) {
      const n = value < 32768 ? 2 * value : 2 * (65536 - value) - 1;
      for (let q = n >>> k; q; q--) bit(0);
      bit(1);
      for (let i = k - 1; i >= 0; i--) bit(n >>> i);
    }
  }
  return Uint8Array.from(bytes);
}

test('literal pages, MSB-first Rice codes, unaligned input and independent output', () => {
  for (const bytes of [[99], [99, 11]]) {
    const data = Uint8Array.from(bytes), page = decodeRice(data, bytes.length);
    data.fill(0);
    assert.deepEqual([...page], bytes);
  }
  // k=1 codes for 0, -1, 1, -2 are 10 11 010 011.
  const input = Uint8Array.of(0, 0xaa, 0xbb, 1, 0xb4, 0xc0, 0);
  const page = decodeRice(input.subarray(1, 6), 10);
  input.fill(0);
  assert.deepEqual([...page], [0xaa, 0, 0, 255, 255, 1, 0, 254, 255, 0xbb]);
});

test('changing predictors retain original words across blocks and page sizes', () => {
  for (const raw of [3, 4, 511, 513, 514, 515, 516, 65535, 65536]) {
    const page = Uint8Array.from({length:raw}, (_, i) => (i * i * 31 + i * 137 + 97) >>> 3);
    const data = encode(page, i => [2 - i % 2, (i + 4) % 5, 12 + i % 4]);
    assert.deepEqual(decodeRice(data, raw), page);
  }
});

test('all remainder widths, signed wrap and maximum unary quotient', () => {
  for (let k = 0; k < 16; k++) {
    const page = Uint8Array.of(7, 255, 255, 0, 0, 15, 0, 9, 0, 255, 255);
    assert.deepEqual(decodeRice(encode(page, () => [1, 1, k]), page.length), page);
  }
  const maximum = new Uint8Array(8194);
  maximum[8193] = 1;
  assert.deepEqual([...decodeRice(maximum, 3)], [0, 0, 128]);
});

test('16-bit lookahead leaves whole bytes for the next header at every bit alignment', () => {
  for (let extra = 0; extra < 8; extra++) {
    const page = new Uint8Array(521);
    const words = new DataView(page.buffer);
    // 256 single-bit codes plus the unary zeros in the first word.
    words.setInt16(1, extra & 1 ? -(extra + 1) / 2 : extra / 2, true);
    words.setUint16(513, 0x78ab, true);
    const data = encode(page, i => i ? [2, 4, 15] : [1, 0, 0]);
    assert.deepEqual(decodeRice(data, page.length), page);
    assert.throws(() => decodeRice(data.subarray(0, -1), page.length), /truncated/);
    assert.throws(() => decodeRice(Uint8Array.of(...data, 0), page.length), /trailing/);
  }
});

test('a unary terminator in bit 32 consumes the entire register', () => {
  const page = new Uint8Array(25);
  const words = new DataView(page.buffer);
  // Eight one-bit codes and an eight-bit code leave 16 bits before refill.
  // Use k=0 so a quotient of 31 ends exactly on the final register bit.
  words.setInt16(17, -4, true);
  words.setInt16(19, -16, true);
  words.setInt16(21, 2, true);
  assert.deepEqual(decodeRice(encode(page, () => [1, 0, 0]), page.length), page);
});

test('padding is checked before the next block header', () => {
  const page = new Uint8Array(515);
  page[1] = 1; // k=0 first block uses 258 bits, leaving six padding bits.
  const data = encode(page, () => [1, 0, 0]);
  assert.deepEqual(decodeRice(data, page.length), page);
  data[34] |= 1;
  assert.throws(() => decodeRice(data, page.length), /padding/);
});

test('invalid bounds, truncated fields, extra bytes, padding and quotient overflow fail closed', () => {
  for (const raw of [0, -1, 1.2, NaN, Infinity, '3', 65537])
    assert.throws(() => decodeRice(Uint8Array.of(0), raw), /bounds/);
  for (const data of [null, [], new Uint16Array(1)])
    assert.throws(() => decodeRice(data, 1), /bounds/);
  const valid = Uint8Array.of(0, 15, 128, 0);
  for (let i = 0; i < valid.length; i++)
    assert.throws(() => decodeRice(valid.subarray(0, i), 3), /truncated/);
  assert.throws(() => decodeRice(Uint8Array.of(1), 2), /truncated/);
  for (const header of [0x50, 0xef, 0xff])
    assert.throws(() => decodeRice(Uint8Array.of(1, header, 128), 3), /predictor/);
  assert.throws(() => decodeRice(Uint8Array.of(1, 0, 128, 0), 3), /trailing/);
  assert.throws(() => decodeRice(Uint8Array.of(1, 0, 129), 3), /padding/);
  assert.throws(() => decodeRice(Uint8Array.of(1, 15, 32, 0, 0), 3), /overflow/);
  assert.throws(() => decodeRice(new Uint8Array(8195), 3), /overflow/);
});
