import {menuSnapshot} from './hud_snapshot.mjs';

// 0057C6B0 reads sorted TileValue nodes. Missing traits return zero.
function trait(view,tile,id) {
  const word=p=>view.getUint32(p,true);
  let next=word(tile+0x18);
  for (let i=0;next && i<256;i++) {
    const value=word(next+8),key=view.getUint16(value+0x18,true);
    if (key===id) return view.getFloat32(value+4,true);
    if (key>id) return 0;
    next=word(next);
  }
  if (next) throw Error('invalid tile trait chain');
  return 0;
}

// Mirror the InventoryMenu keyboard handler's active-menu check at
// 0056F700, without calling into or modifying the running guest.
export function inventoryState({guest,view}) {
  const word=p=>view.getUint32(p,true);
  const manager=word(0xae14f0);
  if (!manager) throw Error('missing interface manager');
  const mode=guest[manager+8],layer=word(manager+0x68);
  let top=0;
  for (let i=0;i<10;i++) {
    const id=word(manager+0xe0+4*i);
    if (!id) break;
    top=id;
  }
  const table=word(0xabee6c);
  const root=table && view.getUint16(0xabee72,true)>1?word(table+4):0;
  const visible=root?trait(view,root,0xfa1):0;
  const enabled=!!word(manager+0x1c) && !!layer && trait(view,layer,0xfae)===2;
  const active=enabled && (top===1002 || top===1 && !!root && visible!==1);
  if (active) {
    const [menu]=menuSnapshot(guest,[{base:root,size:0x48}]);
    if (menu?.menuId!==1002 || menu.bound.join()!=='9,10,11,12,13')
      throw Error('missing inventory controls');
  }
  return {mode,top,visible,enabled,active};
}
