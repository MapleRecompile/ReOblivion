import {test} from 'node:test';
import {fixture,formats,verify} from '../../tools/perf/bc_decode.mjs';

for (const [name,format] of Object.entries(formats)) {
  test(name+' matches each byte including padding in clipped, unaligned and rectangular mip chains',()=>{
    function check(w,h) {
      const levels=1+Math.floor(Math.log2(Math.max(w,h)));
      verify(fixture(format,w,h,levels,true));
    }
    for (let w=1;w<=10;w++) for (let h=1;h<=10;h++) check(w,h);
    check(257,63);
    check(63,257);
  });
  const alpha=name==='BC3'?' and every pair of alpha endpoints':'';
  test(name+' matches every RGB565 value'+alpha,()=>{
    // 256x256 blocks. Exercise equal, ascending and descending color endpoints
    // and all selectors, including both odd rows sharing a selector byte.
    const item=fixture(format,1024,1024,1);
    const v=new DataView(item.data.buffer,item.data.byteOffset,item.data.length);
    const stride=name==='BC1'?8:16;
    for (let i=0;i<65536;i++) {
      const offset=128+i*stride,p=offset+stride-8;
      v.setUint16(p,i,true);
      v.setUint16(p+2,i%5===0?i:65535-i,true);
      v.setUint32(p+4,0xe41be41b,true);
      if (name==='BC2') {
        v.setUint32(offset,0x76543210,true);
        v.setUint32(offset+4,0xfedcba98,true);
      } else if (name==='BC3') {
        v.setUint16(offset,i,true);
        item.data.set([0x88,0xc6,0xfa,0x88,0xc6,0xfa],offset+2);
      }
    }
    verify(item);
  });
}
