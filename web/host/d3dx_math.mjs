// D3DX9 uses row vectors and row-major storage. Inputs and outputs are
// unaligned guest floats. Use a scratch view to reinterpret argument bits.
export const mathWords=new Map([['D3DXMatrixRotationYawPitchRoll',4],['D3DXMatrixTranspose',2]]);

export function mathImports(view) {
  const bits=new DataView(new ArrayBuffer(4));
  function angle(word) {
    bits.setUint32(0,word,true);
    return bits.getFloat32(0,true);
  }
  const scratch=new Uint32Array(16);
  function writable(p,n,frame) {
    return p>=65536 && p+n<=view.byteLength && (!frame || p+n<=frame.start || p>=frame.end);
  }
  return function call(name,[out,a,b,c],frame) {
    if (!writable(out,64,frame)) return 0;
    if (name==='D3DXMatrixTranspose') {
      if (a<65536 || a+64>view.byteLength) return 0;
      // 008958D3 uses the same pointer for both arguments. Preserve all
      // bit patterns, including signed zero and NaN payloads.
      for (let i=0;i<16;i++) scratch[i]=view.getUint32(a+i*4,true);
      for (let i=0;i<16;i++) view.setUint32(out+i*4,scratch[(i%4)*4+(i>>2)],true);
      return out;
    }
    if (name!=='D3DXMatrixRotationYawPitchRoll') throw Error('unknown D3DX math method');
    const y=angle(a),p=angle(b),r=angle(c);
    const cy=Math.cos(y),sy=Math.sin(y),cp=Math.cos(p),sp=Math.sin(p),cr=Math.cos(r),sr=Math.sin(r);
    // Rz(roll) * Rx(pitch) * Ry(yaw).
    const m=[cr*cy+sr*sp*sy, sr*cp, sr*sp*cy-cr*sy, 0,
             cr*sp*sy-sr*cy, cr*cp, cr*sp*cy+sr*sy, 0,
             cp*sy, -sp, cp*cy, 0,
             0, 0, 0, 1];
    for (let i=0;i<16;i++) view.setFloat32(out+4*i,m[i],true);
    return out;
  };
}
