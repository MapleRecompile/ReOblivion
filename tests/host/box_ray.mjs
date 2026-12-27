import assert from 'node:assert/strict';
import {dest as box,bytes,put,get,slot,v} from './stream_fixture.mjs';

const input=box+128,out=box+256,flag=out+80;
const vec=(p,values)=>values.forEach((x,i)=>v.setFloat32(p+4*i,x,true));
const axis=(index,value)=>[0,1,2].map(i=>i===index?value:0);
const lengths=[1,2,3];
put(box,0xa45f80);
vec(box+16,[...lengths,0]);
function cast(start,end,max=1) {
  vec(input,[...start,0,...end,0]);
  bytes.fill(0xcc,out-4,out+68);
  vec(out+20,[max]);
  const before=bytes.slice(out,out+64);
  bytes.fill(0xaa,flag-1,flag+2);
  assert.equal(slot(box,5,flag,input,out),flag);
  assert.equal(bytes[flag-1],0xaa);
  assert.equal(bytes[flag+1],0xaa);
  assert.deepEqual([get(out-4),get(out+64)],[0xcccccccc,0xcccccccc]);
  if (!bytes[flag]) assert.deepEqual(bytes.slice(out,out+64),before);
  return bytes[flag];
}
for (const radius of [0,.25]) {
  vec(box+12,[radius]);
  for (let i=0;i<3;i++) for (const sign of [-1,1]) {
    const span=lengths[i]+radius;
    const from=axis(i,sign*span*2),to=axis(i,-sign*span*2);
    assert.equal(cast(from,to),1);
    assert.equal(v.getFloat32(out+20,true),.25);
    assert.equal(get(out+16),0xffffffff);
    assert.deepEqual([0,4,8].map(p=>v.getFloat32(out+p,true)||0),axis(i,sign));
    assert.equal(cast(from,to,.125),0);
    assert.equal(cast(from,axis(i,sign*span*3)),0);
    assert.equal(cast([0,0,0],to),0);
  }
}
assert.equal(cast([2,5,0],[-2,3,0]),0);
console.log('inflated box ray, all six normals, closer hits, inside starts and misses passed');
