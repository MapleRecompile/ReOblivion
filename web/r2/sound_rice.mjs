// The first byte and any unmatched final byte are literal. Each block
// resets the bit reader, but predicts from the original words of this page.
export function decodeRice(data, raw) {
  if (!(data instanceof Uint8Array) || !Number.isInteger(raw) || raw < 1 || raw > 65536)
    throw new RangeError('invalid Rice page bounds');
  const end = raw & 1 ? raw : raw - 1;
  let pos = raw & 1 ? 1 : 2;
  if (data.length < pos) throw new Error('truncated Rice literals');
  const output = new Uint8Array(raw);
  const words = new DataView(output.buffer);
  output[0] = data[0];
  if (end !== raw) output[end] = data[1];

  const input = new DataView(data.buffer, data.byteOffset, data.byteLength);
  for (let at = 1; at < end;) {
    if (pos === data.length) throw new Error('truncated Rice header');
    const header = data[pos++];
    const step = 2 + 2 * (header >>> 7), order = (header >>> 4) & 7, k = header & 15;
    if (order > 4) throw new Error('invalid Rice predictor');
    const block = at, limit = Math.min(end, at + 512), maxQ = 65535 >>> k, mask = (1 << k) - 1;
    // Left-align the unread bits. Refill in 16-bit chunks so a typical
    // unary prefix and remainder fit together in the same register.
    let bits = 0, left = 0;
    for (; at < limit; at += 2) {
      if (left <= 16 && pos + 2 <= data.length) {
        bits |= input.getUint16(pos) << (16 - left);
        left += 16;
        pos += 2;
      }
      let q = 0;
      while (!bits) {
        q += left;
        if (q > maxQ) throw new Error('Rice quotient overflow');
        if (pos === data.length) throw new Error('truncated Rice quotient');
        bits = data[pos++] << 24;
        left = 8;
      }
      const zeros = Math.clz32(bits);
      q += zeros;
      if (q > maxQ) throw new Error('Rice quotient overflow');
      left -= zeros + 1;
      // Separate shifts because JavaScript masks a shift by 32 to zero.
      bits = (bits << zeros) << 1;
      while (left < k) {
        if (pos === data.length) throw new Error('truncated Rice remainder');
        bits |= data[pos++] << (24 - left);
        left += 8;
      }
      const n = (q << k) | ((bits >>> (32 - k)) & mask);
      left -= k;
      bits <<= k;
      words.setUint16(at, (n >>> 1) ^ -(n & 1), true);
    }
    if (order) {
      // Restore each lane separately. Seed the predictor from the already
      // decoded page, even when the preceding block used a different stride.
      for (let start = block; start < limit && start < block + step; start += 2) {
        let a = start > step ? words.getUint16(start - step, true) : 0;
        let b = start > 2 * step ? words.getUint16(start - 2 * step, true) : 0;
        let c = start > 3 * step ? words.getUint16(start - 3 * step, true) : 0;
        let d = start > 4 * step ? words.getUint16(start - 4 * step, true) : 0;
        for (let i = start; i < limit; i += step) {
          const pred = order === 1 ? a : order === 2 ? 2 * a - b :
            order === 3 ? 3 * (a - b) + c : 4 * (a + c) - 6 * b - d;
          d = c; c = b; b = a;
          a = (pred + words.getUint16(i, true)) & 65535;
          words.setUint16(i, a, true);
        }
      }
    }
    // Whole prefetched bytes belong to the following block. Only the
    // partial byte immediately following the last code must be zero.
    pos -= left >>> 3;
    if ((left & 7) && (bits >>> (32 - (left & 7)))) throw new Error('nonzero Rice padding');
  }
  if (pos !== data.length) throw new Error('trailing Rice bytes');
  return output;
}
