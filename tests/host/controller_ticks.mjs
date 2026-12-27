// Walk an actual linked controller list: cached boolean/float samples drive
// visibility, modifier activation and gravity. Exercise detached emitters too.
import assert from 'node:assert/strict';
import {src,dest,put,get,bytes,invoke,slot} from './stream_fixture.mjs';

const visible=src,active=src+128,gravity=src+256,texture=src+384,emitter=src+512;
const bool=src+640,scalar=src+768,modifier=src+896,update=src+1024;
const chain=[[visible,0xa42230,bool],[active,0xa489d8,bool],[gravity,0xa48e08,scalar],
  [texture,0xa42518,0],[emitter,0xa41608,0]];
put(dest+12,visible);
for (const [index,[p,table,input]] of chain.entries()) {
  put(p,table);
  put(p+8,32);
  put(p+48,p===emitter?0:dest);
  put(p+52,chain[index+1]?.[0]??0);
  put(p+60,input);
}
put(active+68,modifier);
put(gravity+68,modifier);
put(modifier,0xa41978);
put(bool,0xa43d00);
put(scalar,0xa40d68);
put(bool+8,get(0xa3dde0));
put(scalar+8,get(0xa3dde0));
put(emitter+32,0x40000000);
for (const enabled of [0,1,1,0]) for (const strength of [0,0x40400000,0xc0000000]) {
  bytes[bool+12]=enabled;
  put(scalar+12,strength);
  put(dest+256,0x1234abcd);
  put(emitter+80,0);
  invoke(dest,0x475580,0x3f800000,1);
  assert.equal(get(dest+256),enabled?0x1234abcc:0x1234abcd);
  assert.equal(bytes[modifier+20],enabled);
  assert.equal(get(modifier+44),strength);
  assert.equal(get(texture+40),0xff7fffff);
  assert.equal(get(emitter+80),0xff7fffff);
}
put(emitter+80,0x41200000);
slot(emitter,21,0x40400000);
assert.equal(get(emitter+80),0x41200000);
put(update,0xa486d8);
put(update+48,dest);
put(dest,0xa3e5b8);
put(dest+12,0);
slot(update,21,0);
assert.deepEqual([get(update+20),get(update+24)],[0,0]);
console.log('controller list, boolean visibility, activation, gravity and emitter rewind passed');

// Reuse a float controller in the list and verify the complete emitter payload.
put(dest+12,gravity);
put(gravity+52,0);
put(modifier,0xa41050);
for (const [table,field] of [[0xa49148,24],[0xa49428,64],[0xa49370,72],[0xa49598,32]]) {
  put(gravity,table);
  for (const sample of [0x3f800000,0x40000000]) {
    bytes.fill(0xcd,modifier+24,modifier+88);
    put(scalar+12,sample);
    invoke(dest,0x475580,0x3f800000,1);
    for (let i=24;i<88;i+=4) {
      assert.equal(get(modifier+i),i===field?sample:0xcdcdcdcd);
    }
  }
}
console.log('emitter speed, initial radius, lifetime and declination updates passed');

// The emitter can use a cached value only when the channel is constant.
// A false pose is distinct from an unset value. Key data takes precedence.
for (const table of [0xa43d00,0xa43c48]) {
  put(bool,table);
  for (const data of [0,src+1408]) for (const value of [0,1,2]) {
    put(bool+16,data);
    bytes[bool+12]=value;
    assert.equal(slot(bool,44,0)&255,Number(!data && value!==2));
    assert.equal(get(bool+16),data);
    assert.equal(bytes[bool+12],value);
  }
}
console.log('boolean and timeline interpolators distinguish constant false, unset and keyed channels');
