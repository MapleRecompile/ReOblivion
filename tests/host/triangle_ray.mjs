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

// Triangle support IDs are byte offsets. In a tie B beats C, and either
// beats A. Round-trip the chosen ID through the guest's vertex cache reader.
const ids=output+64,restored=output+80;
const vertices=[[3,-2,1],[-1,4,2],[0,1,-3]];
vertices.forEach((p,i)=>vector(shape+16*(i+1),...p,100+i));
const original=bytes.slice(shape,shape+64);
const seen=new Set();
for (let x=-2;x<=2;x++) for (let y=-2;y<=2;y++) for (let z=-2;z<=2;z++) {
  vector(input,x,y,z,-50);
  bytes.fill(0xcd,output-4,output+20);
  slot(shape,9,input,output);
  const scores=vertices.map(([a,b,c])=>a*x+b*y+c*z);
  const i=[1,2,0].find(index=>scores[index]===Math.max(...scores));
  seen.add(i);
  assert.deepEqual([0,4,8].map(k=>v.getFloat32(output+k,true)),vertices[i]);
  assert.equal(get(output+12),0x3f000000+16*i);
  assert.deepEqual([get(output-4),get(output+16)],[0xcdcdcdcd,0xcdcdcdcd]);
  v.setUint16(ids,get(output+12)&65535,true);
  slot(shape,10,ids,1,restored);
  assert.deepEqual(bytes.slice(restored,restored+16),bytes.slice(output,output+16));
}
assert.equal(seen.size,3);
assert.deepEqual(bytes.slice(shape,shape+64),original);
console.log('125 triangle support directions, ties and vertex cache round trips passed');
