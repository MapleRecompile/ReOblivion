import assert from 'node:assert/strict';
import {dest as state,w,r,v,put,get,cdecl} from './stream_fixture.mjs';

const context=state+512,clock=context+512;
const callback=0x404a90;
for (const source of [0,clock]) {
  put(0xad5070,source);
  v.setFloat32(clock+36,1.25,true);
  cdecl(callback,0);
  assert.equal(w.st0(),(source?1.25:12)*3600);
}
v.setFloat32(0xad7ee4,0.125,true);
// The nonzero mode suppresses this delta only for an active context
// with a nonzero +28 field and a mode byte other than 1.
for (const [ptr,field,mode,expected] of [
  [0,0,0,0.125],[context,0,2,0.125],[context,1,1,0.125],[context,1,2,0]
]) {
  put(0xae14f0,ptr);
  put(context+28,field);
  put(context+8,mode);
  cdecl(callback,1);
  assert.equal(w.st0(),expected);
  for (const target of [callback,0]) {
    put(0xb4f1a4,target);
    v.setFloat32(state+0xe0,0.25,true);
    w.enter(0x86b756);
    const sp=r[4];
    r[5]=state;
    let reached=false;
    for (let i=0;i<80;i++) {
      if (w.pc()===0x86b772) {
        assert.equal(r[4],sp);
        assert.equal(w.st0(),target?expected:0);
        reached=true;
      }
      assert.equal(w.run(1),0);
      if (reached) break;
    }
    assert.ok(reached);
    assert.equal(v.getFloat32(state+0xe0,true),0.25+(target?expected:0));
    assert.equal(get(0xb4f1a4),target);
  }
}
console.log('scene callback preserves cdecl and x87 delta, clock conversion and null dispatch');
