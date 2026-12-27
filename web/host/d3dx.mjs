import {mathWords,mathImports} from './d3dx_math.mjs';
import {encodeBC3} from './bc3.mjs';

const invalid=0x8876086c;
const dxt1=0x31545844,dxt3=0x33545844,dxt5=0x35545844;
const bgra8=21,rgb565=23,bgra4=26,luminance8=50;

// Accept only the masks and tightly packed rows used by these DDS encodings.
function packedFormat(word) {
  if (word(84)!==0) return;
  const flags=word(80),bits=word(88),r=word(92),g=word(96),b=word(100),a=word(104);
  if (flags===0x20000 && bits===8 && r===255 && !g && !b && !a) return luminance8;
  if (flags===0x40 && bits===16 && r===0xf800 && g===0x7e0 && b===31 && !a) return rgb565;
  if (flags===0x41 && bits===16 && r===0xf00 && g===0xf0 && b===15 && a===0xf000) return bgra4;
  if (flags===0x41 && bits===32 && r===0xff0000 && g===0xff00 && b===255 && a===0xff000000) return bgra8;
}

const signatures=new Map([...mathWords,['D3DXLoadSurfaceFromSurface',8],['D3DXGetImageInfoFromFileInMemory',3],['D3DXCreateTextureFromFileInMemory',4]]);

// DDS in-file mips are tightly packed, including a full compression block
// for the 2x2 and 1x1 tail. This parser is independent of GPU features.
export function ddsInfo(data) {
  if (data.length<128) return;
  const v=new DataView(data.buffer,data.byteOffset,data.length);
  const word=i=>v.getUint32(i,true);
  if (word(0)!==0x20534444 || word(4)!==124 || word(76)!==32 ||
      !(word(108)&0x1000) || (word(112)&0x20fe00) || word(24)>1) return;
  const width=word(16),height=word(12),count=word(28)||1;
  const compressed=!!(word(80)&4);
  const format=compressed?word(84):packedFormat(word);
  if (!format || (compressed && ![dxt1,dxt3,dxt5].includes(format))) return;
  const unit=compressed?(format===dxt1?8:16):word(88)/8;
  if (!compressed && (word(8)&8) && word(20)!==width*unit) return;
  if (!width || !height ||
      Math.max(width,height)>16384 || count>1+Math.floor(Math.log2(Math.max(width,height)))) return;
  const levels=[];
  let offset=128;
  for (let i=0;i<count;i++) {
    const w=Math.max(1,width>>i),h=Math.max(1,height>>i);
    const pitch=(compressed?Math.ceil(w/4):w)*unit;
    const size=pitch*(compressed?Math.ceil(h/4):h);
    if (offset+size>data.length) return;
    levels.push({w,h,pitch,offset,size});
    offset+=size;
  }
  return {width,height,format,levels};
}

// Decode into managed BGRA for missing BC support or partial chains. The tail
// levels still consume a whole input block, with writes clipped to texels.
export function expandBC(data,info,target,layout) {
  const {format}=info;
  const stride=format===dxt1?8:16;
  const alpha=new Uint8Array(8);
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
      const block=offset+(y>>2)*pitch+(x>>2)*stride;
      const p=block+stride-8;
      if (format===dxt5) {
        const a=data[block],b=data[block+1],steps=a>b?7:5;
        alpha[0]=a; alpha[1]=b;
        alpha[6]=0; alpha[7]=255;
        for (let i=1;i<steps;i++) alpha[1+i]=((steps-i)*a+i*b)/steps;
      }
      const a=v.getUint16(p,true),b=v.getUint16(p+2,true);
      expand(0,a); expand(4,b);
      const four=format!==dxt1 || a>b;
      for (let i=0;i<4;i++) {
        const u=colors[i],t=colors[4+i];
        colors[8+i]=four?(2*u+t)/3:(u+t)/2;
        colors[12+i]=four?(u+2*t)/3:0;
      }
      const bits=v.getUint32(p+4,true);
      for (let dy=0;dy<4 && y+dy<h;dy++) for (let dx=0;dx<4 && x+dx<w;dx++) {
        const index=((bits>>>(dy*8+dx*2))&3)*4;
        const q=dest.offset+(y+dy)*dest.pitch+(x+dx)*4;
        for (let i=0;i<4;i++) target[q+i]=colors[index+i];
        if (format===dxt3) {
          const nibble=data[block+2*dy+(dx>>1)]>>((dx&1)*4);
          target[q+3]=(nibble&15)*17;
        } else if (format===dxt5) {
          // Each row has 12 selector bits. Odd rows start at bit 4.
          const shift=dy*12;
          const row=v.getUint16(block+2+(shift>>3),true)>>(shift&7);
          target[q+3]=alpha[(row>>(3*dx))&7];
        }
      }
    }
  }
}

function expandPacked(data,{levels,format},pixels,layout) {
  for (const [i,{offset,size}] of levels.entries()) {
    let q=layout.levels[i].offset;
    if (format===bgra8) {
      pixels.set(data.subarray(offset,offset+size),q);
    } else if (format===luminance8) {
      for (let p=offset;p<offset+size;p++,q+=4) {
        pixels[q]=pixels[q+1]=pixels[q+2]=data[p];
        pixels[q+3]=255;
      }
    } else if (format===bgra4) {
      for (let p=offset;p<offset+size;p+=2,q+=4) {
        pixels[q]=(data[p]&15)*17;
        pixels[q+1]=(data[p]>>4)*17;
        pixels[q+2]=(data[p+1]&15)*17;
        pixels[q+3]=(data[p+1]>>4)*17;
      }
    } else {
      for (let p=offset;p<offset+size;p+=2,q+=4) {
        const v=data[p]|(data[p+1]<<8),b=v&31,g=(v>>5)&63,r=v>>11;
        pixels[q]=(b<<3)|(b>>2);
        pixels[q+1]=(g<<2)|(g>>4);
        pixels[q+2]=(r<<3)|(r>>2);
        pixels[q+3]=255;
      }
    }
  }
}

// D3DX_DEFAULT requests a complete chain. Reduce only the missing levels
// with a box filter, reusing the managed backing. A collapsed axis repeats
// the same texel, so 1xN and Nx1 still average exactly two samples.
function completeMips(pixels,levels,first) {
  for (let i=first;i<levels.length;i++) {
    const src=levels[i-1],dst=levels[i];
    const dx=src.w>1?4:0,dy=src.h>1?src.pitch:0;
    for (let y=0;y<dst.h;y++) {
      let p=src.offset+2*y*src.pitch,q=dst.offset+y*dst.pitch;
      for (let x=0;x<dst.w;x++,p+=8,q+=4)
        for (let c=p;c<p+4;c++)
          pixels[q+c-p]=(pixels[c]+pixels[c+dx]+pixels[c+dy]+pixels[c+dx+dy]+2)>>2;
    }
  }
}

function convertSurface(data,format,from,target,destination,to) {
  if (format===bgra8 && destination===dxt5) {
    encodeBC3(data,from,target,to);
    return true;
  }
  if (destination!==bgra8 || ![dxt1,dxt3,dxt5].includes(format)) return false;
  expandBC(data,{format,levels:[{...from,offset:0}]},target,{levels:[{...to,offset:0}]});
  return true;
}

export function d3dx(guest,graphics,bc=false) {
  const v=new DataView(guest.buffer,guest.byteOffset,guest.length);
  const math=mathImports(v);
  function call(name,args,thread,frame) {
    if (mathWords.has(name)) return math(name,args,frame);
    if (!signatures.has(name)) throw Error('unexpected D3DX method');
    if (name==='D3DXLoadSurfaceFromSurface') {
      const [dst,palette,rect,src,srcPalette,srcRect,filter,key]=args;
      if (!dst || !src) return invalid;
      if (palette || rect || srcPalette || srcRect || filter!==0xffffffff || key)
        return {pending:'unsupported D3DX copy options'};
      return graphics.copySurface(dst,src,convertSurface);
    }
    const create=name==='D3DXCreateTextureFromFileInMemory';
    const [p,size,out]=create?args.slice(1):args;
    const end=out+(create?4:28);
    if (p<65536 || size<128 || p+size>guest.length || out<65536 || end>guest.length ||
        (out<p+size && p<end) || (frame && out<frame.end && frame.start<end)) return invalid;
    const data=guest.subarray(p,p+size),info=ddsInfo(data);
    if (!info) return {pending:'unsupported or incomplete D3DX image'};
    const {width,height,levels,format}=info;
    if (create) {
      if ((width&(width-1)) || (height&(height-1)))
        return {pending:'unsupported D3DX texture conversion'};
      const count=1+Math.floor(Math.log2(Math.max(width,height)));
      const compressed=format===dxt1 || format===dxt3 || format===dxt5;
      const native=bc && compressed && levels.length===count && width%4===0 && height%4===0;
      return graphics.loadTexture(args[0],[width,height,count,0,native?format:21,1,out,0],
        frame,(pixels,layout)=>{
          if (native) pixels.set(data.subarray(128,128+layout.bytes));
          else {
            if (compressed) expandBC(data,info,pixels,layout);
            else expandPacked(data,info,pixels,layout);
            completeMips(pixels,layout.levels,levels.length);
          }
        });
    }
    [width,height,1,levels.length,format,3,4].forEach((value,i)=>v.setUint32(out+i*4,value,true));
    return 0;
  }
  return {dll:'d3dx9_27.dll',words:name=>signatures.get(name),call};
}
