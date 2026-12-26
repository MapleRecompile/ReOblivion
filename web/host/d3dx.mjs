const invalid=0x8876086c;
const dxt1=0x31545844;
const signatures=new Map([['D3DXGetImageInfoFromFileInMemory',3]]);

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

export function d3dx(guest) {
  const v=new DataView(guest.buffer,guest.byteOffset,guest.length);
  function call(name,[p,size,out],thread,frame) {
    if (!signatures.has(name)) throw Error('unexpected D3DX method');
    if (p<65536 || size<128 || p+size>guest.length || out<65536 || out+28>guest.length ||
        (out<p+size && p<out+28) || (frame && out<frame.end && frame.start<out+28)) return invalid;
    const info=ddsInfo(guest.subarray(p,p+size));
    if (!info) return {pending:'unsupported or incomplete D3DX image'};
    const {width,height,levels,format}=info;
    [width,height,1,levels.length,format,3,4].forEach((value,i)=>v.setUint32(out+i*4,value,true));
    return 0;
  }
  return {dll:'d3dx9_27.dll',words:name=>signatures.get(name),call};
}
