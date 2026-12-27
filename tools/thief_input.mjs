import {gearTarget} from './pit_gear.mjs';
import {trait} from './inventory_input.mjs';
import {actorItemCount,baseWeapon,cellReference,playerItemCount} from './player_items.mjs';

// Only take items when the guest actually offers the dead thief's inventory.
export function searchThief() {
  return takeBody(0x26be1,0x27338,0x47ac2,baseWeapon);
}

export function takeBody(ref,base,id,lookup) {
  const record={changes:[]};
  let last;
  function present(rt,n,menus,opened) {
    if (!opened) return;
    const {view}=rt,word=p=>view.getUint32(p,true);
    const actor=cellReference(rt,ref);
    if (!actor || word(word(actor+28)+12)!==base || word(actor+0xb0)!==2)
      throw Error('missing body '+ref.toString(16));
    const item=lookup(rt,actor,id);
    if (!item) throw Error('missing inventory item '+id.toString(16));
    const source=actorItemCount(rt,actor,item),count=playerItemCount(rt,item);
    const key=[source,count,...menus].join('/');
    if (key!==last) {
      record.changes.push({n,source,count,menus});
      last=key;
    }
    if (record.click && n===record.click+3) rt.receiveInput({type:'mouseup',button:0});
    if (record.click || source!==1 || n-opened<16 || (n-opened)%4 || !menus.includes(1008) ||
        menus.includes(1011) || menus.includes(1009)) return;
    const probe={rows:[]},row=gearTarget(rt,true,[],probe,ref);
    record.probe=probe;
    if (!row) return;
    const manager=word(0xae14f0);
    if (word(manager+0x98)===row.tile && trait(view,row.tile,0xfdd)===1) {
      record.click=n;
      record.button=row.id;
      rt.receiveInput({type:'mousedown',button:0});
      return;
    }
    const f=i=>view.getFloat32(manager+i,true),x=f(0x2c),y=f(0x34);
    if (!(x>=0 && x<=640 && y>=0 && y<=480)) throw Error('invalid container cursor');
    rt.receiveInput({type:'mousemove',dx:Math.round(row.center[0]-x),dy:Math.round(row.center[1]-y)});
  }
  return {record,present};
}
