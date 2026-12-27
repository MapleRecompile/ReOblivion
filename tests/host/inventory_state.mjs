import assert from 'node:assert/strict';
import {bytes as guest,v as view,put,obj,cdecl} from './stream_fixture.mjs';
import {activationTarget,inventoryState} from '../../tools/inventory_input.mjs';

const registry=obj,root=obj+256,menu=root+128,manager=menu+512,layer=manager+512;
put(0xabee6c,registry);
view.setUint16(0xabee72,51,true);
put(0xae14f0,manager);
put(manager+0x1c,1);
put(manager+0x68,layer);
put(registry+4,root);
put(root,0xa273ac);
put(root+0x44,menu);
put(menu,0xa28794);
put(menu+4,root);
put(menu+32,1002);
for (let i=0;i<5;i++) {
  const child=menu+128+32*i;
  put(menu+40+i*4,child);
  put(child+16,root);
}
function attribute(tile,node,id) {
  put(tile+24,node);
  put(node+8,node+16);
  view.setUint16(node+40,id,true);
  return value=>view.setFloat32(node+20,value,true);
}
const visible=attribute(root,layer+128,0xfa1),enabled=attribute(layer,layer+192,0xfae);
for (const top of [0,1,1002,1003]) for (const value of [1,2]) for (const state of [1,2]) {
  put(manager+0xe0,top?1:0);
  put(manager+0xe4,top);
  visible(value);
  enabled(state);
  const active=inventoryState({guest,view}).active;
  assert.equal(active,!!(cdecl(0x56f700,1002)&255));
}
put(manager+0xc8,root);
for (const trait of [0,1,2]) for (const armed of [0,1]) {
  enabled(trait);
  put(manager+0x1c,armed);
  const result=cdecl(0x56c8e0);
  assert.equal(result,trait===2 && armed?root:0);
  assert.equal(activationTarget({view}),result);
}
put(manager+0xe4,1002);
put(menu+40,0);
assert.throws(()=>inventoryState({guest,view}),/inventory controls/);
console.log('inventory activation matches 16 original menu states and checks five bound controls');
