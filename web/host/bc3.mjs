// Encode one tightly bounded BGRA mip into BC3. Reuse the scratch palettes
// for every block. Edge texels are replicated into the 2x2 and 1x1 tails.
function rgb565(b,g,r) {
  return (Math.round(r*31/255)<<11)|(Math.round(g*63/255)<<5)|Math.round(b*31/255);
}
function unpack(colors,i,x) {
  const b=x&31,g=(x>>5)&63,r=x>>11;
  colors[i]=(b<<3)|(b>>2);
  colors[i+1]=(g<<2)|(g>>4);
  colors[i+2]=(r<<3)|(r>>2);
}
export function encodeBC3(source,{w,h,pitch},target,output) {
  const v=new DataView(target.buffer,target.byteOffset,target.byteLength);
  const pixels=new Uint32Array(16),colors=new Uint8Array(12),alpha=new Uint8Array(8);
  for (let y=0;y<h;y+=4) for (let x=0;x<w;x+=4) {
    const block=(y>>2)*output.pitch+(x>>2)*16;
    let low=255,high=0;
    for (let i=0;i<16;i++) {
      const p=Math.min(y+(i>>2),h-1)*pitch+Math.min(x+(i&3),w-1)*4;
      pixels[i]=p;
      low=Math.min(low,source[p+3]);
      high=Math.max(high,source[p+3]);
    }
    target[block]=alpha[0]=high;
    target[block+1]=alpha[1]=low;
    for (let j=1;j<=6;j++) alpha[j+1]=((7-j)*high+j*low)/7;
    // Two independent 24-bit groups avoid truncating 48 bits in JS.
    for (let k=0;k<16;k+=8) {
      let bits=0;
      for (let i=0;i<8 && low!==high;i++) {
        const value=source[pixels[k+i]+3];
        let best=256,index=0;
        for (let j=0;j<8;j++) {
          const error=Math.abs(alpha[j]-value);
          if (error<best) { best=error;index=j; }
        }
        bits|=index<<(3*i);
      }
      const a=block+2+(k?3:0);
      target[a]=bits;target[a+1]=bits>>8;target[a+2]=bits>>16;
    }

    // Two farthest-point passes choose a line through actual colors. This
    // also handles opposing channels where a component-wise box fails.
    let end=pixels[0];
    for (let pass=0;pass<2;pass++) {
      const start=end;
      let far=-1;
      for (let i=0;i<16;i++) {
        const p=pixels[i];
        const db=source[p]-source[start],dg=source[p+1]-source[start+1],dr=source[p+2]-source[start+2];
        const distance=db*db+dg*dg+dr*dr;
        if (distance>far) { far=distance;end=p; }
      }
      const packed=rgb565(source[end],source[end+1],source[end+2]);
      v.setUint16(block+8+2*pass,packed,true);
      unpack(colors,3*pass,packed);
    }
    for (let j=0;j<3;j++) {
      colors[6+j]=(2*colors[j]+colors[3+j])/3;
      colors[9+j]=(colors[j]+2*colors[3+j])/3;
    }
    let indices=0;
    for (let i=0;i<16;i++) {
      const p=pixels[i];
      let best=Infinity,index=0;
      for (let j=0;j<4;j++) {
        const db=source[p]-colors[3*j],dg=source[p+1]-colors[3*j+1],dr=source[p+2]-colors[3*j+2];
        const distance=db*db+dg*dg+dr*dr;
        if (distance<best) { best=distance;index=j; }
      }
      indices|=index<<(2*i);
    }
    v.setUint32(block+12,indices,true);
  }
}
