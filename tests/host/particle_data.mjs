// Drive the actual particle count, simulation step and swap-remove entries.
import assert from 'node:assert/strict';
import {obj,ctrl,src,v,put,get,bytes,slot} from './stream_fixture.mjs';
put(obj,0xa49800);
put(ctrl,0xa48908);
const count=()=>slot(obj,20)&65535;
for (const capacity of [0,1,4,32768,65535]) {
  put(obj+8,capacity);
  for (const value of [0,1,3,5,32767,32768,65535]) {
    put(obj+72,0xcdef0000);
    slot(obj,19,value);
    assert.equal(count(),Math.min(value,capacity));
    assert.equal(get(obj+72)>>>16,0xcdef);
  }
}
const positions=src,records=src+256;
put(obj+8,4);
put(obj+28,positions);
put(obj+92,records);
slot(obj,19,2);
put(obj+100,0x20001); // one more particle waiting after the two active ones
const floats=(p,x)=>x.forEach((n,i)=>v.setFloat32(p+4*i,n,true));
const xyz=p=>[0,4,8].map(i=>v.getFloat32(p+i,true));
for (let i=0;i<4;i++) {
  floats(positions+12*i,[1,-2,3]);
  floats(records+28*i,[2,i,-4,0,0,i/4]);
}
for (const [bits,time] of [[0x3f800000,1],[0x3f800000,1],[0x3fc00000,1.5]]) {
  slot(ctrl,19,bits,obj);
  assert.equal(count(),3);
  assert.equal(get(obj+100),0x30000);
  for (let i=0;i<4;i++) {
    const dt=i===3?0:time-i/4;
    assert.deepEqual(xyz(positions+i*12),[1+2*dt,-2+i*dt,3-4*dt]);
    assert.equal(v.getFloat32(records+28*i+20,true),i===3?i/4:time);
  }
}

const fields=[[28,12],[32,12],[36,16],[68,4],[76,4],[80,16],[84,4],[88,12],[92,28],[96,4]];
for (const index of [0,2,3]) {
  slot(obj,19,4);
  const expected=[];
  for (const [i,[offset,size]] of fields.entries()) {
    const base=src+256*i;
    put(obj+offset,base);
    bytes.fill(0xcc,base-4,base+4*size+4);
    for (let j=0;j<4*size;j++) bytes[base+j]=(j*7+i)&255;
    const copy=bytes.slice(base-4,base+4*size+4);
    copy.copyWithin(4+index*size,4+3*size,4+4*size);
    expected.push([base-4,copy]);
  }
  slot(obj,22,index);
  assert.equal(count(),3);
  for (const [p,data] of expected) assert.deepEqual(bytes.subarray(p,p+data.length),data);
}
console.log('particle capacity, pending additions, time deltas and ten parallel arrays passed');
