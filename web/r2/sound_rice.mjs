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

  for (let at = 1; at < end;) {
    if (pos === data.length) throw new Error('truncated Rice header');
    const header = data[pos++];
    const step = 2 + 2 * (header >>> 7), order = (header >>> 4) & 7, k = header & 15;
    if (order > 4) throw new Error('invalid Rice predictor');
    const limit = Math.min(end, at + 512), maxQ = 65535 >>> k;
    // The unread bits occupy the low end of the accumulator, MSB first.
    // At most 7 bits survive a word, so refilling for k needs at most 22.
    let bits = 0, left = 0;
    for (; at < limit; at += 2) {
      let q = 0;
      while (!bits) {
        q += left;
        if (q > maxQ) throw new Error('Rice quotient overflow');
        if (pos === data.length) throw new Error('truncated Rice quotient');
        bits = data[pos++];
        left = 8;
      }
      const zeros = Math.clz32(bits) + left - 32;
      q += zeros;
      if (q > maxQ) throw new Error('Rice quotient overflow');
      left -= zeros + 1;
      bits ^= 1 << left;
      while (left < k) {
        if (pos === data.length) throw new Error('truncated Rice remainder');
        bits = (bits << 8) | data[pos++];
        left += 8;
      }
      left -= k;
      const n = (q << k) | (bits >>> left);
      bits &= (1 << left) - 1;
      let value = (n >>> 1) ^ -(n & 1);
      // Invert (1 - delay)^order modulo 2^16. All word offsets are odd,
      // so history before the page contributes zero, never a literal byte.
      if (order) {
        const a = at > step ? words.getUint16(at - step, true) : 0;
        if (order === 1) value += a;
        else {
          const b = at > 2 * step ? words.getUint16(at - 2 * step, true) : 0;
          if (order === 2) value += 2 * a - b;
          else {
            const c = at > 3 * step ? words.getUint16(at - 3 * step, true) : 0;
            if (order === 3) value += 3 * (a - b) + c;
            else {
              const d = at > 4 * step ? words.getUint16(at - 4 * step, true) : 0;
              value += 4 * (a + c) - 6 * b - d;
            }
          }
        }
      }
      words.setUint16(at, value, true);
    }
    if (bits) throw new Error('nonzero Rice padding');
  }
  if (pos !== data.length) throw new Error('trailing Rice bytes');
  return output;
}
