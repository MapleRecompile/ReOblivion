// Run all four game collision filter interfaces. Use controlled layer masks
// and parent links, without simulating the predicate in the host runtime.
import assert from 'node:assert/strict';
import {obj,bytes,put,get,invoke,slot} from './stream_fixture.mjs';

const left=obj+128,right=obj+256,a=obj+384,b=obj+512;
const shape=obj+640,data=obj+768,parts=obj+896,out=obj+1025;
assert.equal(invoke(obj,0x6f5450),obj);
assert.deepEqual([8,12,16,20].map(i=>get(obj+i)),[0xa39ef8,0xa39ef0,0xa39ee8,0xa39ee4]);
put(a+12,left);
put(b+12,right);
put(shape,0xa45584);
put(shape+16,data);
put(data+16,2);
put(data+28,parts);
let checks=0;
function check(offset,expected,...args) {
  put(out-1,0xadadadad);
  assert.equal(slot(obj+offset,0,out,...args),out);
  assert.deepEqual([...bytes.subarray(out-1,out+3)],[0xad,expected,0xad,0xad]);
  checks++;
}
function pair(x,y,expected) {
  put(left+28,x);
  put(left+32,x);
  put(left+36,x);
  put(right+28,y);
  put(parts+12,y);
  check(8,expected,left,right);
  check(12,expected,0,a,b,0,0);
  check(16,expected,left,shape,0x01000012);
  check(20,expected,left,right);
}
for (let i=0;i<32;i++) {
  put(0xb49608+i*4,1<<(31-i));
  put(0xb49688+i*4,1<<i);
}
for (let i=0;i<32;i++) for (let j=0;j<32;j++) {
  pair(0x10000+i,0x20000+j,Number(i+j===31 || (i===8 && j===8)));
  pair(0x10008+(i<<8),0x10008+(j<<8),Number(i===j));
}
pair(0,1,1);
pair(0x4001,0,0);
pair(0,0x4001,0);
pair(29,0x4001,1);
pair(0x10004,0x1001b,0);
pair(0x18104,0x1821b,0);
pair(0x18104,0x1831b,1);
pair(0x18104,0x1831a,0);
check(16,1,left,shape,0x02000000); // Out-of-range subshape returns filter info zero.
console.log(checks,'pair, parent, subshape and ray filter checks passed');
