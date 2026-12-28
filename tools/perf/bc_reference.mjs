// Snapshot of expandBC in web/host/d3dx.mjs at 63c7c98. Keep independent
// of the packed writer so differential tests and CPU timings share a baseline.
const dxt1=0x31545844,dxt3=0x33545844,dxt5=0x35545844;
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
