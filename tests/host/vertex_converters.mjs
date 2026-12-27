import assert from 'node:assert/strict';
import {dest,put,get,bytes,cdecl,v} from './stream_fixture.mjs';

const root=dest+2048,rows=root+32,zero=0x818730;
bytes.fill(0,root,root+2048);
put(0xae70a0,root);
put(root+4,rows);
const float=[0,0x6d3510,0x6d3620,0x6d3720,0x6d3840,0x6d3960,0x6d3a80,0x6d3180];
const color=[zero,zero,0x6d3ba0,0x6d3ba0,0x6d3d80,zero,zero,zero,
  0x6d3d80,zero,zero,zero,zero,zero,zero,0x6d3dc0,zero,zero,zero,0x6d3e70,
  ...Array(4).fill(0x6d3f50),...Array(4).fill(0x6d4060),...Array(4).fill(0x6d3ba0)];
const packed=[0x6d5670,0x6d57a0,0x6d58b0,0x6d59c0,0x6d5ad0,0x6d5be0,0x6d5cf0,zero];
const short=[0x6d4e70,0x6d4fb0,0x6d50d0,0x6d51f0,0x6d5310,0x6d5430,0x6d5550,zero];
const functions=new Set();
for (let d=0;d<8;d++) {
  const row=rows+32+d*192;
  put(rows+4*d,row);
  put(row+8,row+32);
  for (let s=0;s<=33;s++) {
    cdecl(0x6d6090,d,s);
    const group=(s-1)>>2;
    const fn=get(row+32+s*4);
    const expected=s===0?zero:s===33?0:d===4?color[s-1]:d===5?packed[group]:d>=6?short[group]:
      group?float[group]:d===s-1?0x6d3300:d<s-1?0x6d30d0:0x6d3180;
    assert.equal(fn,expected,`destination ${d}, source ${s}`);
    if (fn && fn!==zero) functions.add(fn);
  }
}
assert.equal(functions.size,29);

const input=root+2048,output=input+128,indices=output+128;
for (let i=0;i<96;i++) bytes[input+i]=i+1;
[2,0,1].forEach((n,i)=>v.setUint16(indices+i*2,n,true));
for (const n of [1,2,3,4]) for (const mode of ['direct','remap','empty']) {
  const width=4*n,stride=mode==='remap'?width:width+4;
  const fn=get(get(get(rows+4*(n-1))+8)+4*n);
  bytes.fill(0xcc,output-1,output+96);
  [n-1,n,3,mode==='remap'?indices:0,mode==='empty'?0:input,width,stride,width,28,output]
    .forEach((value,i)=>put(dest+4*i,value));
  assert.equal(cdecl(fn,dest),3*width);
  const expected=new Uint8Array(97).fill(0xcc);
  for (let i=0;i<3;i++) {
    const p=input+(mode==='remap'?[2,0,1][i]:i)*stride;
    expected.set(mode==='empty'?new Uint8Array(width):bytes.subarray(p,p+width),1+i*28);
  }
  assert.deepEqual(bytes.slice(output-1,output+96),expected);
}
console.log('29 vertex converters registered, strided and remapped float writes preserve padding');
