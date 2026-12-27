// D3DX9 uses row vectors and row-major storage. Inputs and outputs are
// unaligned guest floats. Use a scratch view to reinterpret argument bits.
export const mathWords=new Map([['D3DXMatrixRotationYawPitchRoll',4],['D3DXMatrixTranspose',2],
  ['D3DXVec3TransformNormal',3],['D3DXVec3TransformCoord',3],['D3DXVec3Normalize',2]]);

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
    const coord=name==='D3DXVec3TransformCoord';
    if (coord || name==='D3DXVec3TransformNormal' || name==='D3DXVec3Normalize') {
      if (!writable(out,12,frame) || a<65536 || a+12>view.byteLength) return 0;
      const x=view.getFloat32(a,true),y=view.getFloat32(a+4,true),z=view.getFloat32(a+8,true);
      let u,v,w;
      if (coord || name==='D3DXVec3TransformNormal') {
        // Finish all reads before any aliased write.
        if (b<65536 || b+64>view.byteLength) return 0;
        u=x*view.getFloat32(b,true)+y*view.getFloat32(b+16,true)+z*view.getFloat32(b+32,true);
        v=x*view.getFloat32(b+4,true)+y*view.getFloat32(b+20,true)+z*view.getFloat32(b+36,true);
        w=x*view.getFloat32(b+8,true)+y*view.getFloat32(b+24,true)+z*view.getFloat32(b+40,true);
        // Positions have an implicit fourth component of one. Directions
        // skip both translation and the homogeneous divide.
        if (coord) {
          const h=x*view.getFloat32(b+12,true)+y*view.getFloat32(b+28,true)+
                  z*view.getFloat32(b+44,true)+view.getFloat32(b+60,true);
          u=(u+view.getFloat32(b+48,true))/h;
          v=(v+view.getFloat32(b+52,true))/h;
          w=(w+view.getFloat32(b+56,true))/h;
        }
      } else {
        const length=Math.sqrt(x*x+y*y+z*z);
        const scale=length===0?0:1/length;
        u=x*scale;
        v=y*scale;
        w=z*scale;
      }
      view.setFloat32(out,u,true);
      view.setFloat32(out+4,v,true);
      view.setFloat32(out+8,w,true);
      return out;
    }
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
