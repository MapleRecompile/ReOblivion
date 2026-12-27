import {tileCenter} from './dialogue_input.mjs';
import {activationTarget,trait} from './inventory_input.mjs';
import {cellReference} from './player_items.mjs';

// The old cell can unload at any point following Space. Never dereference
// a cached actor or door while the loading menu owns the display.
export function enterDungeon() {
  const record={changes:[],trail:[]};
  let last;
  function present(rt,n,state,door) {
    const {menus,x,y,z,cg,mq}=state;
    const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4),cell=word(player+0x40);
    const id=cell?word(cell+12):0;
    if (!record.down) {
      if (!door || n<door.n+8 || id!==0x1fbb9 || !menus.includes(1004) ||
          menus.some(i=>[1001,1007,1008,1009,1011].includes(i))) return;
      const ref=cellReference(rt,0x248b2);
      if (!ref || word(word(ref+28)+12)!==0x4e86f || activationTarget(rt)!==ref) return;
      record.down=n;
      rt.receiveInput({type:'keydown',code:'Space'});
    } else if (n===record.down+2) {
      record.up=n;
      rt.receiveInput({type:'keyup',code:'Space'});
    }
    if (record.click && n===record.click+3) rt.receiveInput({type:'mouseup',button:0});
    if (menus.includes(1001) && n>record.down+10 && !record.click && n%4===0) {
      const root=word(word(0xabee6c)),menu=word(root+0x44);
      if (!root || word(menu)!==0xa2952c || word(menu+4)!==root || word(menu+32)!==1001)
        throw Error('invalid travel message');
      // 004B03C5 retains the selected door. The one-button key message
      // calls 004AE820, which reactivates that same door for the player.
      const callback=word(menu+0x5c),pending=word(0xadac5c);
      const buttons=[];
      for (let i=4;i<=13;i++) {
        const tile=word(menu+36+4*i);
        if (tile && trait(rt.view,tile,0xfa1)===2 && trait(rt.view,tile,0xfc9)===2)
          buttons.push(i);
      }
      const manager=word(0xae14f0),f=i=>rt.view.getFloat32(manager+i,true);
      record.message={n,callback,ref:pending?word(pending+12):0,buttons};
      if (callback===0x4ae820 && id===0x1fbb9 && pending && pending===cellReference(rt,0x248b2) &&
          buttons.length===1 && buttons[0]===4) {
        const tile=word(menu+0x34);
        record.message.center=tileCenter(rt.view,tile);
        record.message.cursor=[f(0x2c),f(0x34)];
        record.message.hover=word(manager+0x98)===tile;
        record.message.focus=trait(rt.view,tile,0xfdd);
        if (record.message.hover && record.message.focus===1) {
          record.click=n;
          rt.receiveInput({type:'mousedown',button:0});
        } else {
          const {center:[a,b],cursor:[cx,cy]}=record.message;
          if (!(cx>=0 && cx<=640 && cy>=0 && cy<=480)) throw Error('invalid message cursor');
          rt.receiveInput({type:'mousemove',dx:Math.round(a-cx),dy:Math.round(b-cy)});
        }
      }
    }
    const snapshot={id,menus,cg,mq};
    const label=JSON.stringify(snapshot);
    if (label!==last) {
      record.changes.push({n,...snapshot,x,y,z});
      last=label;
    }
    if (n%10===0 || n===record.down) {
      const back=id===0x22ff6 && menus.includes(1004) && !menus.includes(1007)?cellReference(rt,0x25041):0;
      record.trail.push({n,id,x,y,z,back:back?word(word(back+28)+12):0});
    }
  }
  return {present,record};
}
