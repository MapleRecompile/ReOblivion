import {gearTarget} from './pit_gear.mjs';
import {trait,activationTarget} from './inventory_input.mjs';
import {cellReference,chestPotion} from './player_items.mjs';
import {scriptState} from './tripwire_input.mjs';
import {dungeonState} from './dungeon_input.mjs';

function chest(rt) {
  const p=cellReference(rt,0x51d72);
  const word=a=>rt.view.getUint32(a,true);
  if (!p || word(word(p+28)+12)!==0x49341) throw Error('missing health chest');
  return p;
}

export function chestState(rt) {
  const word=a=>rt.view.getUint32(a,true),logs=cellReference(rt,0x3b49e);
  return {...chestPotion(rt,chest(rt),0x9310),rolling:scriptState(rt,logs,0x51ac2),
    destroyed:!!(word(logs+8)&0x2000),runners:[0x3b518,0x3b51a].map(id=>word(cellReference(rt,id)+0xb0))};
}

export function lootChest(rt,n,state,record,walk) {
  const {menus,x,y,yaw,pitch}=state;
  const log=record.chest;
  const {view}=rt,word=p=>view.getUint32(p,true),f=p=>view.getFloat32(p,true);
  const ref=chest(rt),send=e=>rt.receiveInput(e);
  const {source,count}=chestPotion(rt,ref,0x9310);
  const open=menus.includes(1008);
  const prev=log.changes.at(-1);
  if (!prev || prev.source!==source || prev.count!==count || String(prev.menus)!==String(menus))
    log.changes.push({n,source,count,menus});
  if (n===log.down+2) {
    log.up=n;
    send({type:'keyup',code:'Space'});
  }
  if (n===log.click+3) send({type:'mouseup',button:0});
  if (n===record.save?.down+2) {
    record.save.up=n;
    send({type:'keyup',code:'F5'});
  }
  if (n>=2100) {
    walk(false);
    if (!log.closed || open || !menus.includes(1004) || menus.some(i=>[1001,1007,1009,1011].includes(i))) return;
    if ([2105,2150,2250].includes(n)) {
      if (!log.samples && n===2105) {
        record.save={down:n,samples:[]};
        send({type:'keydown',code:'F5'});
      }
      (log.samples??record.save?.samples)?.push({...dungeonState(rt,n,state,true),chest:chestState(rt)});
    }
    return;
  }
  if (open && log.down) {
    log.opened??=n;
    if (log.click || source!==3 || n-log.opened<16 || (n-log.opened)%4 || menus.includes(1011)) return;
    const probe={rows:[]},row=gearTarget(rt,true,[],probe,0x51d72);
    log.probe=probe;
    if (!row) return;
    const manager=word(0xae14f0);
    if (word(manager+0x98)===row.tile && trait(view,row.tile,0xfdd)===1) {
      log.click=n;
      log.button=row.id;
      send({type:'mousedown',button:0});
      return;
    }
    const a=f(manager+0x2c),b=f(manager+0x34);
    if (!(a>=0 && a<=640 && b>=0 && b<=480)) throw Error('invalid chest cursor');
    send({type:'mousemove',dx:Math.round(row.center[0]-a),dy:Math.round(row.center[1]-b)});
  } else if (log.click && !open && menus.includes(1004) && !source) {
    log.closed??=n;
  } else if (!log.down && menus.includes(1004) && n%3===0) {
    const camera=word(word(0xad52dc)+0x280);
    if (!camera || word(camera)!==0xa3b528) throw Error('missing camera at chest');
    const [a,b,c]=[0,4,8].map(i=>f(ref+44+i)-f(camera+0x170+i));
    const angle=Math.atan2(a,b)-yaw,target=activationTarget(rt);
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((Math.atan2(-c-16,Math.hypot(a,b))-pitch)*500);
    const range=Math.hypot(f(ref+44)-x,f(ref+48)-y);
    if (!Number.isFinite(dx+dy+range)) throw Error('invalid chest aim');
    log.aim.push({n,range,target:target && word(target+12),dx,dy});
    if (target===ref && range<142 && n<2040) {
      walk(false);
      log.down=n;
      send({type:'keydown',code:'Space'});
    } else {
      if (dx || dy) send({type:'mousemove',dx,dy});
      walk(range>106 && Math.abs(dx)<100);
    }
  }
}
