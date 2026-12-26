import assert from 'node:assert/strict';
import {dest,bytes,get,invoke} from './stream_fixture.mjs';

for (const [pc,width] of [[0x4ea260,48],[0x751f60,12],[0x7b4450,20],[0x93f7a0,72]]) {
  for (const count of [0,1,3,6]) {
    const end=dest+count*width;
    bytes.fill(0xcd,dest-4,end+4);
    const before=get(0xb493c8);
    invoke(0,0x401080,dest,width,count,pc);
    const actual=bytes.slice(dest-4,end+4);
    const expected=new Uint8Array(actual.length).fill(0xcd);
    const view=new DataView(expected.buffer);
    for (let i=0;i<count;i++) {
      const at=4+width*i;
      if (width===48) {
        expected[at+32]=0;
        expected.fill(0,at+36,at+40);
      } else if (width===12) {
        view.setFloat32(at,-1,true);
        expected.fill(0,at+4,at+12);
      } else if (width===20) {
        view.setUint32(at,0xa4a9a8,true);
        expected.fill(0,at+4,at+20);
      } else {
        expected.fill(0,at,at+24);
        expected.fill(0,at+28,at+64);
        for (const k of [28,44,60]) view.setFloat32(at+k,1,true);
      }
    }
    assert.deepEqual(actual,expected,pc.toString(16));
    assert.equal(get(0xb493c8),before+(width===20?count:0));
  }
}
console.log('four more array constructors preserve padding, counts and both guards');
