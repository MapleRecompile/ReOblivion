// D3D byte order on little-endian x86. Coordinates are in logical texels,
// while pitches and byte offsets are calculated in whole compression blocks.
const formats=new Map([
  [21,['bgra8unorm',4,1,false]], [22,['bgra8unorm',4,1,true]],
  [32,['rgba8unorm',4,1,false]], [33,['rgba8unorm',4,1,true]],
  // Luminance expands to RGB on upload only. Keep D3D lock pitches in bytes.
  [50,['rgba8unorm',1,1,false]],
  [81,['rgba32float',2,1,false]], [113,['rgba16float',8,1,false]],
  [114,['r32float',4,1,false]], [116,['rgba32float',16,1,false]],
  [28,['r8unorm',1,1,false]], [0x31545844,['bc1-rgba-unorm',8,4,false]],
  [0x33545844,['bc2-rgba-unorm',16,4,false]], [0x35545844,['bc3-rgba-unorm',16,4,false]]
]);

export function textureLayout(width,height,count,format,bc=false,side=4096) {
  const info=formats.get(format);
  if (!info || ![width,height,count].every(Number.isInteger) || width<1 || height<1 ||
      Math.max(width,height)>side || count<0) return;
  const [gpuFormat,unit,block,opaque]=info;
  if (block>1 && (!bc || width%block || height%block)) return;
  const max=1+Math.floor(Math.log2(Math.max(width,height)));
  if (count>max) return;
  const levels=[];
  let bytes=0;
  for (let i=0;i<(count||max);i++) {
    const w=Math.max(1,width>>i),h=Math.max(1,height>>i);
    const pitch=4*Math.ceil(Math.ceil(w/block)*unit/4);
    const size=pitch*Math.ceil(h/block);
    levels.push({w,h,pitch,offset:bytes,size});
    bytes+=size;
  }
  return {width,height,format,gpuFormat,unit,block,opaque,levels,bytes};
}

export function region(layout,level,rect) {
  const {block,unit}=layout;
  const {w,h,pitch,offset}=level;
  const [x,y,right,bottom]=rect??[0,0,w,h];
  if (!(x>=0 && y>=0 && x<right && y<bottom && right<=w && bottom<=h) ||
      x%block || y%block || (right%block && right!==w) || (bottom%block && bottom!==h)) return;
  const columns=Math.ceil((right-x)/block),rows=Math.ceil((bottom-y)/block);
  return {x,y,width:columns*block,height:rows*block,rows,rowBytes:columns*unit,
    start:offset+y/block*pitch+x/block*unit,length:(rows-1)*pitch+columns*unit,pitch};
}

// Queue submission snapshots the source before returning to the guest.
// X8 has no alpha channel. Fill only the outgoing copy, leaving guest bytes
// and row padding untouched. No staging buffer or readback on the hot path.
export function gpuTexture(device,layout,render=false,beforeMutation) {
  const {width,height,gpuFormat,opaque,levels}=layout;
  const texture=device.createTexture({size:layout.cube?[width,height,6]:[width,height],format:gpuFormat,mipLevelCount:levels.length,
    usage:GPUTextureUsage.COPY_DST | GPUTextureUsage.COPY_SRC | GPUTextureUsage.TEXTURE_BINDING |
      (render?GPUTextureUsage.RENDER_ATTACHMENT:0)});
  function upload(mipLevel,rect,source,face) {
    const {x,y,width,height,rows,rowBytes,pitch,length}=rect;
    if (source.length!==length) throw RangeError('incomplete texture upload');
    let data=source;
    if (layout.format===50) {
      data=new Uint8Array(width*height*4);
      for (let row=0,i=0;row<rows;row++) for (let col=0;col<width;col++) {
        const luma=source[row*pitch+col];
        data[i++]=luma;
        data[i++]=luma;
        data[i++]=luma;
        data[i++]=255;
      }
    } else if (layout.format===81) {
      const view=new DataView(source.buffer,source.byteOffset,source.byteLength);
      data=new Float32Array(width*height*4);
      for (let row=0,i=0;row<rows;row++) for (let col=0;col<width;col++) {
        const luma=view.getUint16(row*pitch+col*2,true)/65535;
        data[i++]=luma;
        data[i++]=luma;
        data[i++]=luma;
        data[i++]=1;
      }
    } else if (opaque) {
      data=new Uint8Array(rows*rowBytes);
      for (let row=0;row<rows;row++)
        data.set(source.subarray(row*pitch,row*pitch+rowBytes),row*rowBytes);
      for (let i=3;i<data.length;i+=4) data[i]=255;
    }
    beforeMutation?.(texture);
    device.queue.writeTexture({texture,mipLevel,origin:layout.cube?[x,y,face]:[x,y]},data,
      {bytesPerRow:layout.format===50?width*4:layout.format===81?width*16:opaque?rowBytes:pitch},[width,height]);
  }
  return {texture,upload,destroy(){beforeMutation?.(texture);texture.destroy();}};
}

// D3D9 cube faces use the same +X,-X,+Y,-Y,+Z,-Z layer order as WebGPU.
// Rendering addresses a single 2D subresource, sampling uses the whole cube.
export function attachmentView(color) {
  const descriptor={baseMipLevel:color.mip,mipLevelCount:1};
  if (color.face!==undefined)
    Object.assign(descriptor,{dimension:'2d',baseArrayLayer:color.face,arrayLayerCount:1});
  return color.texture.createView(descriptor);
}
