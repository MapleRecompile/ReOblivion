import assert from 'node:assert/strict';
import {w,r,v,put,dest} from './stream_fixture.mjs';
import {tileCenter} from '../../tools/dialogue_input.mjs';

const root=dest,parent=root+512,tile=parent+512;
function traits(p,values) {
  const entries=Object.entries(values);
  put(p+24,p+80);
  for (let i=0;i<entries.length;i++) {
    const [id,value]=entries[i],node=p+80+i*48;
    put(node,i+1<entries.length?node+48:0);
    put(node+8,node+12);
    v.setFloat32(node+16,value,true);
    v.setUint16(node+36,Number(id),true);
  }
}
put(parent+16,root);
put(tile+16,parent);
function position(pc) {
  w.enter(pc);
  const sp=r[4];
  r[1]=tile;
  assert.equal(w.run(512),1);
  assert.equal(r[4],sp+4);
  return w.st0();
}
for (const a of [0,1,2]) for (const b of [0,1,2]) {
  traits(root,{0xfa6:a,0xfad:80,0xfac:90});
  traits(parent,{0xfa6:b,0xfad:-20,0xfac:12});
  traits(tile,{0xfad:160,0xfac:60,0xfcb:175,0xfca:35});
  const x=position(0x57c730),y=position(0x57c7c0);
  assert.deepEqual(tileCenter(v,tile),[Math.floor((x+87.5)/2),Math.floor((y+17.5)/2)]);
  for (const extent of [{width:1280,height:720},{width:1920,height:1080}])
    assert.deepEqual(tileCenter(v,tile,{extent}),
      [Math.floor((x+87.5)*extent.height/960),Math.floor((y+17.5)*extent.height/960)]);
}
put(root+16,tile);
assert.throws(()=>tileCenter(v,tile),/cyclic/);
console.log('dialogue tile center matches 18 translated coordinate queries');
