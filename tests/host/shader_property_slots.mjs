import assert from 'node:assert/strict';
import {allocations,bytes,dest,get,invoke,put,slot,v} from './stream_fixture.mjs';

const obj=dest,pass=obj+1024,node=pass+64,geometry=node+64;
const list=obj+0x18c,mode=0xb4f194;
const request=()=>slot(obj,23,geometry,63,0,0);
for (const [table,type] of [
  [0xa5a6c8,0xb52288],[0xa5ae30,0xb52914],[0xa5b0b8,0xb52964],
  [0xa5bdd0,0xb52c34],[0xa5f130,0xb53b8c],[0xa5f2b8,0xb53b9c]
]) {
  bytes.fill(0,obj,obj+1024);
  put(obj,table);
  assert.equal(slot(obj,1),type);
  put(obj+0x188,63);
  put(list+12,1);
  v.setUint16(mode,0,true);
  assert.equal(request(),list);
  if (table===0xa5a6c8 || table===0xa5ae30) {
    v.setUint16(mode,5,true);
    assert.equal(request(),list+16);
    v.setUint16(mode,6,true);
    assert.equal(request(),list+32);
  }
}

// Force a cache miss on the real decal table. Seed a single free list node.
put(obj+0x188,0);
put(list,0xa58594);
put(list+12,0);
invoke(0xad7f00,0x401000);
put(0xad7ef0,node);
put(node,0);
v.setUint16(mode,5,true);
assert.equal(request(),0);
assert.equal(get(0xad7ef0),node);
v.setUint16(mode,0,true);
allocations.push([pass,16]);
assert.equal(request(),list);
assert.deepEqual([get(list+4),get(list+8),get(list+12),get(node+8)],[node,node,1,pass]);
assert.deepEqual([get(pass),v.getUint16(pass+4,true),bytes[pass+6],get(pass+12)],
  [geometry,0x187,1,0]);
assert.equal(get(obj+0x188),63);
assert.equal(request(),list);
assert.equal(get(list+12),1);
assert.equal(allocations.length,0);
console.log('Six shader property identities, pass selection, decal creation and cache hit passed');
