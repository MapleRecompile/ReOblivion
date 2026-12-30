// D3DX9 uses row vectors and row-major storage. Inputs and outputs are
// unaligned guest floats. Use a scratch view to reinterpret argument bits.
export const mathWords=new Map([['D3DXMatrixRotationYawPitchRoll',4],['D3DXMatrixTranspose',2],
  ['D3DXVec4Transform',3],['D3DXMatrixMultiply',3],['D3DXMatrixInverse',3],
  ['D3DXVec3TransformNormal',3],['D3DXVec3TransformCoord',3],['D3DXVec3Normalize',2],['D3DXPlaneNormalize',2],['D3DXPlaneTransform',3]]);

export function matrixInverter(view) {
  const augmented=new Float64Array(32);
  function invert(out,det,p) {
    // Gauss-Jordan on [M | I] with partial pivoting. Delay publication
    // until all pivots succeeded, including when out and p are identical.
    for (let r=0;r<4;r++) for (let c=0;c<4;c++) {
      augmented[8*r+c]=view.getFloat32(p+16*r+4*c,true);
      augmented[8*r+4+c]=+(r===c);
    }
    let determinant=1;
    for (let i=0;i<4;i++) {
      const row=8*i;
      let pivot=row;
      for (let j=row+8;j<32;j+=8)
        if (Math.abs(augmented[j+i])>Math.abs(augmented[pivot+i])) pivot=j;
      const scale=augmented[pivot+i];
      if (scale===0) return 0;
      if (pivot!==row) {
        determinant=-determinant;
        for (let k=0;k<8;k++) {
          const value=augmented[row+k];
          augmented[row+k]=augmented[pivot+k];
          augmented[pivot+k]=value;
        }
      }
      determinant*=scale;
      for (let k=0;k<8;k++) augmented[row+k]/=scale;
      for (let j=0;j<32;j+=8) {
        if (j===row) continue;
        const factor=augmented[j+i];
        for (let k=0;k<8;k++) augmented[j+k]-=factor*augmented[row+k];
      }
    }
    if (det) view.setFloat32(det,determinant,true);
    for (let i=0;i<16;i++) view.setFloat32(out+4*i,augmented[8*(i>>2)+4+(i&3)],true);
    return out;
  }
  return invert;
}

export function mathImports(view) {
  const bits=new DataView(new ArrayBuffer(4));
  function angle(word) {
    bits.setUint32(0,word,true);
    return bits.getFloat32(0,true);
  }
  const scratch=new Uint32Array(16);
  const invert=matrixInverter(view);
  function writable(p,n,frame) {
    return p>=65536 && p+n<=view.byteLength && (!frame || p+n<=frame.start || p>=frame.end);
  }
  return function call(name,[out,a,b,c],frame) {
    const coord=name==='D3DXVec3TransformCoord';
    const plane=name==='D3DXPlaneNormalize';
    if (coord || name==='D3DXVec3TransformNormal' || name==='D3DXVec3Normalize' || plane) {
      const bytes=plane?16:12;
      if (!writable(out,bytes,frame) || a<65536 || a+bytes>view.byteLength) return 0;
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
        // Normalize the plane offset by the same normal length.
        if (plane) view.setFloat32(out+12,view.getFloat32(a+12,true)*scale,true);
      }
      view.setFloat32(out,u,true);
      view.setFloat32(out+4,v,true);
      view.setFloat32(out+8,w,true);
      return out;
    }
    const vector=name==='D3DXVec4Transform' || name==='D3DXPlaneTransform';
    const size=vector?16:64;
    if (!writable(out,size,frame)) return 0;
    if (vector || name==='D3DXMatrixMultiply') {
      if (a<65536 || a+size>view.byteLength || b<65536 || b+64>view.byteLength) return 0;
      // Load B before any write, including when the destination aliases it.
      const b00=view.getFloat32(b,true),b01=view.getFloat32(b+4,true);
      const b02=view.getFloat32(b+8,true),b03=view.getFloat32(b+12,true);
      const b10=view.getFloat32(b+16,true),b11=view.getFloat32(b+20,true);
      const b12=view.getFloat32(b+24,true),b13=view.getFloat32(b+28,true);
      const b20=view.getFloat32(b+32,true),b21=view.getFloat32(b+36,true);
      const b22=view.getFloat32(b+40,true),b23=view.getFloat32(b+44,true);
      const b30=view.getFloat32(b+48,true),b31=view.getFloat32(b+52,true);
      const b32=view.getFloat32(b+56,true),b33=view.getFloat32(b+60,true);
      // Copy A in overlap-safe row order. A homogeneous vector is one row.
      const backwards=out>a && out<a+size;
      const step=backwards?-16:16;
      for (let i=backwards?size-16:0;i>=0 && i<size;i+=step) {
        const row=a+i,dst=out+i;
        const x=view.getFloat32(row,true),y=view.getFloat32(row+4,true);
        const z=view.getFloat32(row+8,true),w=view.getFloat32(row+12,true);
        view.setFloat32(dst,x*b00+y*b10+z*b20+w*b30,true);
        view.setFloat32(dst+4,x*b01+y*b11+z*b21+w*b31,true);
        view.setFloat32(dst+8,x*b02+y*b12+z*b22+w*b32,true);
        view.setFloat32(dst+12,x*b03+y*b13+z*b23+w*b33,true);
      }
      return out;
    }
    if (name==='D3DXMatrixInverse') {
      if (b<65536 || b+64>view.byteLength ||
          (a && (!writable(a,4,frame) || (a<out+64 && out<a+4)))) return 0;
      return invert(out,a,b);
    }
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
