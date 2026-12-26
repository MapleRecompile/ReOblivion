const invalid=0x8876086c;
const dxt1=0x31545844;
const signatures=new Map([['D3DXGetImageInfoFromFileInMemory',3],['D3DXCreateTextureFromFileInMemory',4]]);

// DDS in-file mips are tightly packed, including a full compression block
// for the 2x2 and 1x1 tail. This parser is independent of GPU features.
export function ddsInfo(data) {
  if (data.length<128) return;
  const v=new DataView(data.buffer,data.byteOffset,data.length);
  const word=i=>v.getUint32(i,true);
  if (word(0)!==0x20534444 || word(4)!==124 || word(76)!==32 ||
      !(word(80)&4) || !(word(108)&0x1000) || (word(112)&0x20fe00) || word(24)>1) return;
  const width=word(16),height=word(12),count=word(28)||1,format=word(84);
  if (![dxt1,0x33545844,0x35545844].includes(format) || !width || !height ||
      Math.max(width,height)>16384 || count>1+Math.floor(Math.log2(Math.max(width,height)))) return;
  const levels=[];
  let offset=128;
  for (let i=0;i<count;i++) {
    const w=Math.max(1,width>>i),h=Math.max(1,height>>i);
    const pitch=Math.ceil(w/4)*(format===dxt1?8:16);
    const size=pitch*Math.ceil(h/4);
    if (offset+size>data.length) return;
    levels.push({w,h,pitch,offset,size});
    offset+=size;
  }
  return {width,height,format,levels};
}

// Decode into the managed backing only on adapters without BC1. The tail
// levels still consume a whole input block, with writes clipped to texels.
export function expandBC1(data,info,target,layout) {
  const v=new DataView(data.buffer,data.byteOffset,data.length);
  const colors=new Uint8Array(16);
  const expand=(i,x)=>{
    const b=x&31,g=x>>5&63,r=x>>11;
    colors[i]=(b<<3)|(b>>2);
    colors[i+1]=(g<<2)|(g>>4);
    colors[i+2]=(r<<3)|(r>>2);
    colors[i+3]=255;
  };
  for (const [level,{w,h,offset,pitch}] of info.levels.entries()) {
    const dest=layout.levels[level];
    for (let y=0;y<h;y+=4) for (let x=0;x<w;x+=4) {
      const p=offset+(y>>2)*pitch+(x>>2)*8;
      const a=v.getUint16(p,true),b=v.getUint16(p+2,true);
      expand(0,a); expand(4,b);
      for (let i=0;i<4;i++) {
        const u=colors[i],t=colors[4+i];
        colors[8+i]=a>b?(2*u+t)/3:(u+t)/2;
        colors[12+i]=a>b?(u+2*t)/3:0;
      }
      const bits=v.getUint32(p+4,true);
      for (let dy=0;dy<4 && y+dy<h;dy++) for (let dx=0;dx<4 && x+dx<w;dx++) {
        const index=((bits>>>(dy*8+dx*2))&3)*4;
        const q=dest.offset+(y+dy)*dest.pitch+(x+dx)*4;
        for (let i=0;i<4;i++) target[q+i]=colors[index+i];
      }
    }
  }
}

export function d3dx(guest,graphics,bc=false) {
  const v=new DataView(guest.buffer,guest.byteOffset,guest.length);
  function call(name,args,thread,frame) {
    if (!signatures.has(name)) throw Error('unexpected D3DX method');
    const create=name==='D3DXCreateTextureFromFileInMemory';
    const [p,size,out]=create?args.slice(1):args;
    const end=out+(create?4:28);
    if (p<65536 || size<128 || p+size>guest.length || out<65536 || end>guest.length ||
        (out<p+size && p<end) || (frame && out<frame.end && frame.start<end)) return invalid;
    const data=guest.subarray(p,p+size),info=ddsInfo(data);
    if (!info) return {pending:'unsupported or incomplete D3DX image'};
    const {width,height,levels,format}=info;
    if (create) {
      if (format!==dxt1 || levels.length!==1+Math.floor(Math.log2(Math.max(width,height))) ||
          (width&(width-1)) || (height&(height-1)))
        return {pending:'unsupported D3DX texture conversion'};
      const native=bc && width%4===0 && height%4===0;
      return graphics.loadTexture(args[0],[width,height,levels.length,0,native?format:21,1,out,0],
        frame,(pixels,layout)=>{
          if (native) pixels.set(data.subarray(128,128+layout.bytes));
          else expandBC1(data,info,pixels,layout);
        });
    }
    [width,height,1,levels.length,format,3,4].forEach((value,i)=>v.setUint32(out+i*4,value,true));
    return 0;
  }
  return {dll:'d3dx9_27.dll',words:name=>signatures.get(name),call};
}
