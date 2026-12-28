import {tileCenter} from './dialogue_input.mjs';
import {activationTarget,trait} from './inventory_input.mjs';
import {acquiredItem,completedStages,cellReference,questForm} from './player_items.mjs';

export function keyMessage(rt,n,record,menus,id,cellId,reference) {
  const word=p=>rt.view.getUint32(p,true);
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
    if (callback===0x4ae820 && id===cellId && pending && pending===cellReference(rt,reference) &&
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
}

// The old cell can unload at any point following Space. Never dereference
// a cached actor or door while the loading menu owns the display.
export function enterDungeon(save=false,live=false) {
  if (save && live) throw Error('unexpected save during live tutorial');
  const record={changes:[],trail:[]};
  if (save) record.save={clicks:[]};
  if (live) record.tutorial={clicks:[]};
  const reply=record.save??record.tutorial;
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
    keyMessage(rt,n,record,menus,id,0x1fbb9,0x248b2);
    if (reply) {
      if (n===reply.clicks.at(-1)?.[0]+4) rt.receiveInput({type:'mouseup',button:0});
      if (save && n===reply.down+2) {
        reply.up=n;
        rt.receiveInput({type:'keyup',code:'F5'});
      }
      if (id===0x22ff6 && menus.includes(1004) && !menus.includes(1007))
        answerTutorial(rt,n,state,reply,save);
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

export function dungeonState(rt,n,{x,y,z,main,mq,cg,menus},cavern=false,subterrane=false,sanctum=false,sewer=false) {
  const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4);
  const cell=word(player+0x40),id=cell && word(cell+12);
  if (id!==(sewer?0x272f2:sanctum?0x22282:subterrane?0x22288:cavern?0x380bd:0x22ff6) || menus.includes(1007)) throw Error('wrong dungeon cell');
  const sign=(sanctum || sewer) && word(player+0x644);
  const back=cellReference(rt,sewer?0x666b7:sanctum?0x22812:subterrane?0x26c36:cavern?0x3816d:0x25041);
  const extra={};
  if ((sanctum || sewer) && cg===88) {
    const active=word(player+0x5f4),objective=questForm(rt,0x1e724);
    const form=word(word(player+28)+0x104);
    Object.assign(extra,{profession:form && word(form+12),key:acquiredItem(rt,0x1e702),amulet:acquiredItem(rt,0x250a0),
      next:rt.guest[objective+0x5c],completed:completedStages(rt,objective),active:active && word(active+12)});
  }
  return {n,id,back:back && word(word(back+28)+12),player:[x,y,z],mq,cg,menus,...extra,
    stages:completedStages(rt,main),kills:word(player+0x66c),
    ...(sanctum || sewer?{sign:sign && word(sign+12)}:{}),
    items:[0x47abf,0x66c44,0x47ac2,0x159826,...(subterrane || sanctum || sewer?[0x9310]:[])].map(id=>acquiredItem(rt,id))};
}

function answerTutorial(rt,n,state,record,save) {
  const {main,mq,cg,menus,cursor}=state;
  const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4);
  const send=e=>rt.receiveInput(e);
  if (menus.some(id=>[1001,1008,1009].includes(id))) return;
  if (menus.includes(1011)) {
    const root=word(word(0xabee6c)+40),menu=word(root+0x44);
    if (!root || word(menu)!==0xa28384 || word(menu+4)!==root || word(menu+32)!==1011) return;
    const callback=word(menu+0x28),arg=word(menu+0x34),active=word(player+0x5f4);
    record.prompt??={n,callback,arg,active:active?word(active+12):0,cursor,stages:completedStages(rt,main)};
    if (record.closed || callback || arg || active!==main || cg!==30 || mq!==52 || !cursor ||
        !record.prompt.stages.includes(34)) return;
    const step=n-record.prompt.n,top=[298,312,326,340,284][Math.floor(step/40)];
    if (!top) return;
    if ([15,17].includes(step%40)) send({type:'mousemove',dx:320-cursor[0],dy:top-cursor[1]});
    if (step%40===20) {
      record.clicks.push([n,...cursor]);
      send({type:'mousedown',button:0});
    }
    return;
  }
  if (!record.clicks.length) return;
  if (!record.closed) {
    record.closed=n;
    record.button=word(0xae29dc);
    record.payloadMatches=word(0xae29d8)===0;
  }
  if (!save) return;
  if (record.payloadMatches && record.button===1 && n===record.closed+25 &&
      cellReference(rt,0x25041) && cg===30 && mq===52) {
    record.down=n;
    record.samples=[dungeonState(rt,n,state)];
    send({type:'keydown',code:'F5'});
  }
  if (record.down && n===2400) record.samples.push(dungeonState(rt,n,state));
}
