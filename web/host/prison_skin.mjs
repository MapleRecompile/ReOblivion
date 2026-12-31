import {matrixInverter} from './d3dx_math.mjs';
import {compose,skinTransform} from './prison_bounds.mjs';

// 0x6ca3a8 builds a 3x4 world matrix for each bone. 0x6e8110 uploads
// them in partition order starting at c42. The camera origin changes
// between an actor's shadow map and the main view.
export function prisonSkin({get,valid,mem,w}) {
  const f=new Float32Array(mem.buffer,mem.byteOffset,mem.length);
  const words=new Uint16Array(mem.buffer,mem.byteOffset,mem.length*2);
  const matrix=new Float32Array(13),fallback=new Float32Array(18*12);
  let scratch;
  function fill(row,verify,second=false) {
    const skin=row.skin,flags=get(row.data+44);
    if (!valid(skin,44) || get(skin)!==0xa2499c || get(skin+36)!==3 ||
        !valid(row.data,48) || get(row.data)!==0xa3f038 || (row.dynamic && (row.pass===8 || row.faceReady) ?
          flags!==0x80000001 && flags!==0x80010001 : flags!==0x40000001)) return false;
    const data=get(skin+8),parts=get(skin+12),bones=get(skin+20),count=get(skin+28);
    if (!valid(data,72) || !valid(parts,16) || get(parts)!==0xa417e8 || get(parts+8)!==(count>18?2:1) ||
        !count || (count>18 && count!==36) || (second && count<=18) || get(data+64)!==count || !valid(bones,count*4)) return false;
    const records=get(data+68),base=get(parts+12);
    if (!valid(base,count>18?88:44)) return false;
    const part=base+(second?44:0),size=get(part+32)&65535;
    // Short palettes repeat a valid bone to fill four slots. Two
    // partitions can have different orders in their 18-entry maps.
    if (!valid(records,count*76) || get(part)!==0xa417e4 ||
        (size!==Math.min(count,18) && !(count<4 && size===4))) return false;
    const order=get(part+4);
    if (!valid(order,size*2)) return false;
    // New engines compose the complete partition into private Wasm scratch.
    // Consume synchronously and retain the original upload verification.
    const ptr=w?.scene_palette?.(bones,records,order,count,size);
    if (ptr && (scratch?.byteOffset!==ptr || scratch.buffer!==w.memory.buffer))
      scratch=new Float32Array(w.memory.buffer,ptr,18*12);
    const palette=ptr?scratch:fallback;
    if (!ptr) for (let i=0;i<size;i++) {
      const index=words[order/2+i];
      if (index>=count) return false;
      const bone=get(bones+index*4);
      if (!valid(bone,0x180)) return false;
      compose(f,bone/4+83,f,records/4+19*index,matrix,0);
      for (let j=0;j<3;j++) {
        const k=12*i+4*j;
        for (let l=0;l<3;l++) palette[k+l]=matrix[3*j+l]*matrix[12];
        palette[k+3]=matrix[9+j]-f[0xae8004/4+j];
      }
    }
    const values=second?row.secondValues:row.values;
    if (!values) return false;
    for (let i=0;i<size*12;i++) {
      if (!Number.isFinite(palette[i]) || (verify && palette[i]!==values[168+i])) return false;
    }
    if (verify) {
      row.boneCount=count;
      row.paletteSize=size;
    } else {
      if (count!==row.boneCount || size!==row.paletteSize || (count>18)!==!!row.second) return false;
      values.set(palette.subarray(0,size*12),168);
    }
    return true;
  }
  const inverse=new Float32Array(13),model=new Float32Array(13);
  function transform(row,out) {
    if (!valid(row.skin,44) || get(row.skin)!==0xa2499c || get(row.skin+36)!==3) return false;
    const data=get(row.skin+8),root=get(row.skin+16);
    if (!valid(data,72) || !valid(root,0x180) || !valid(get(row.skin+40),64) ||
        !skinTransform(f,root,data,inverse,model)) return false;
    compose(row.group.transform,0,model,0,out,0);
    return out[12]===1;
  }
  // 0x87186e adds the camera origin to the skin transform before
  // D3DXMatrixInverse. A transpose loses precision even on nominally
  // rigid skeletons. Use the same pivots and float stores as D3DX.
  const m=new Float32Array(32),invert=matrixInverter(new DataView(m.buffer));
  function prepare(w) {
    for (let i=0;i<3;i++) {
      for (let j=0;j<3;j++) m[4*i+j]=w[i+3*j];
      m[12+i]=w[9+i]+f[0xae8004/4+i];
    }
    m[15]=1;
    return !!invert(64,0,0);
  }
  function position(at,out,k) {
    const x=f[at],y=f[at+1],z=f[at+2],h=x*m[19]+y*m[23]+z*m[27]+m[31];
    for (let i=0;i<3;i++) out[k+i]=(x*m[16+i]+y*m[20+i]+z*m[24+i]+m[28+i])/h;
    return Number.isFinite(out[k]+out[k+1]+out[k+2]);
  }
  function light(w,at,out,k) {
    return prepare(w) && position(at,out,k);
  }
  // 0x871a60 negates the light before D3DXVec3TransformNormal.
  // D3DX stores a float3 before normalization. Keep signed zeros even
  // for axis-aligned interior lights.
  function sun(out,k) {
    const t=-f[0xb523a0/4],u=-f[0xb523a4/4],v=-f[0xb523a8/4];
    const x=Math.fround(t*m[16]+u*m[20]+v*m[24]);
    const y=Math.fround(t*m[17]+u*m[21]+v*m[25]);
    const z=Math.fround(t*m[18]+u*m[22]+v*m[26]);
    const scale=1/Math.sqrt(x*x+y*y+z*z);
    if (!Number.isFinite(scale)) return false;
    out[k]=x*scale;out[k+1]=y*scale;out[k+2]=z*scale;
    return true;
  }
  return {fill,transform,light,prepare,position,sun};
}
