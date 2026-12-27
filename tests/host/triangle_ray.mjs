import assert from 'node:assert/strict';
import {dest as shape,bytes,put,get,slot,v} from './stream_fixture.mjs';

const input=shape+128,output=shape+256,result=shape+383;
const vector=(base,...values)=>values.forEach((f,i)=>v.setFloat32(base+4*i,f,true));
put(shape,0xa45504);
vector(shape+16,0,0,0,0);
vector(shape+32,1,0,0,0);
vector(shape+48,0,1,0,0);
vector(shape+64,0,0,1,0);

function cast(x,y,from,to,max=1) {
  vector(input,x,y,from,0,x,y,to,0);
  bytes.fill(0xcc,output,output+64);
  vector(output+20,max);
  const before=bytes.slice(output,output+64);
  bytes.fill(0xaa,result-1,result+2);
  assert.equal(slot(shape,5,result,input,output),result);
  assert.equal(bytes[result-1],0xaa);
  assert.equal(bytes[result+1],0xaa);
  if (!bytes[result]) assert.deepEqual(bytes.slice(output,output+64),before);
  return bytes[result];
}
assert.equal(cast(.25,.25,1,-3),1);
assert.equal(v.getFloat32(output+20,true),.25);
assert.equal(get(output+16),0xffffffff);
assert.ok(Math.abs(v.getFloat32(output+8,true)-1)<1e-5);
assert.equal(cast(.25,.25,-3,1),0);
assert.equal(cast(.8,.8,1,-1),0);
assert.equal(cast(.25,.25,1,-1,.4),0);
assert.equal(cast(.25,.25,2,1),0);
console.log('one-sided triangle ray, closest fraction, normal and misses passed');
