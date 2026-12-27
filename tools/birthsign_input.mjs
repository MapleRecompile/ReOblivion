import {dialogueMenu,firstChoice,tileCenter} from './dialogue_input.mjs';
import {trait} from './inventory_input.mjs';

// ShowBirthSignMenu -> 0056DE80 -> 005C6E50 opens SkillsMenu in mode 3.
// 005C6A49 copies the selected row's user1 (form ID) to menu+0x40.
export function birthsignInput(rt,n,record,menus) {
  const {view}=rt,word=p=>view.getUint32(p,true);
  const table=word(0xabee6c),manager=word(0xae14f0),player=word(0xad51d4);
  const send=e=>rt.receiveInput(e);
  const last=record.clicks.at(-1);
  if (n===last?.n+3) send({type:'mouseup',button:0});
  const form=word(player+0x644);
  if (form && !record.applied) record.applied={n,id:word(form+12)};
  if (!menus.includes(1032) || record.applied) return;
  const root=word(table+31*4),menu=word(root+0x44);
  if (!root || word(menu)!==0xa29e7c || word(menu+4)!==root || word(menu+32)!==1032 ||
      word(menu+0x3c)!==3 || word(menu+0x4c)) throw Error('wrong birthsign menu');
  record.opened??=n;
  if (n-record.opened<24 || n%4 || last && n-last.n<16) return;
  function click(tile,id,kind) {
    if (!tile || trait(view,tile,0xfa8)!==id || trait(view,tile,0xfc9)!==2 || trait(view,tile,0xfa1)===1)
      return;
    const center=tileCenter(view,tile);
    if (word(manager+0x98)===tile && trait(view,tile,0xfdd)===1) {
      record.clicks.push({n,id,kind,center});
      send({type:'mousedown',button:0});
    } else {
      const f=i=>view.getFloat32(manager+i,true);
      send({type:'mousemove',dx:Math.round(center[0]-f(0x2c)),dy:Math.round(center[1]-f(0x34))});
    }
  }
  if (menus.includes(1001)) {
    const dialogRoot=word(table),dialog=word(dialogRoot+0x44);
    if (word(dialog)!==0xa2952c || word(dialog+4)!==dialogRoot || word(dialog+32)!==1001 ||
        word(dialog+0x5c)!==0x5c6470 || last?.kind!=='done' || word(menu+0x40)!==record.selected) return;
    // 005C6470 applies the sign only for result 2 (second button).
    record.callback=word(dialog+0x5c);
    return click(word(dialog+0x38),5,'confirm');
  }
  if (last?.kind==='select') {
    if (word(menu+0x40)!==record.chosen || word(word(menu+0x48)+16)!==word(menu+0x28)) return;
    record.selected=word(menu+0x40);
    return click(word(menu+0x34),4,'done');
  }
  if (last) return;
  const pane=word(menu+0x28),list=[];
  let node=word(pane+0x34);
  for (let i=0;node;i++,node=word(node)) {
    if (i>=64) throw Error('invalid birthsign list');
    const tile=word(node+8);
    if (word(tile+16)!==pane || trait(view,tile,0xfa8)!==99) continue;
    const id=trait(view,tile,0xfb0);
    if (Number.isInteger(id) && id>=0x1fd91 && id<=0x1fd9d)
      list.push({tile,id,index:trait(view,tile,0xfaa)});
  }
  record.forms=list.map(t=>t.id);
  if (new Set(record.forms).size!==13 || list.length!==13) return;
  const first=list.find(t=>t.index===0);
  if (!first) return;
  record.chosen=first.id;
  click(first.tile,99,'select');
}

// Baurus initiates another conversation when the emperor releases the
// player. Respond to forced choices, then use the PC goodbye button.
export function guardDialogue(rt,n,record,menus,expectedReplies=null) {
  const {view}=rt,word=p=>view.getUint32(p,true),manager=word(0xae14f0);
  const send=e=>rt.receiveInput(e),last=record.clicks.at(-1);
  if (n===last?.n+3) send({type:'mouseup',button:0});
  if (!menus.includes(1009)) {
    if (record.opened) record.closed??=n;
    return;
  }
  if (record.closed) return;
  const state=dialogueMenu(rt);
  const root=word(word(0xabee6c)+32),menu=word(root+0x44);
  const {speaker,pane,topics,text}=state;
  record.opened??=n;
  const goodbye=word(menu+0x30);
  const count=word(pane+0x3c);
  const exit=trait(view,goodbye,0xfa1)===2 && trait(view,goodbye,0xfc9)===2;
  const label=[speaker,state.state,text,topics,count,exit].join('/');
  if (label!==record.last) {
    record.last=label;
    record.events.push({n,speaker,state:state.state,text,topics,count,exit});
  }
  if (speaker!==0x32a17 || state.state!==1 || topics!==2 || last && n-last.n<30 || n%4) return;
  if (last?.kind==='goodbye' || record.clicks.length>=5) return;
  const leave=exit && (record.clicks.length || !count);
  if (!leave && !count) return;
  if (expectedReplies && (leave ? record.clicks.length!==expectedReplies.length :
      count!==expectedReplies[record.clicks.length])) return;
  const item=leave?{tile:goodbye,id:3,center:tileCenter(view,goodbye)}:firstChoice(view,pane);
  const {tile,id,center}=item;
  if (trait(view,tile,0xfa8)!==id) return;
  if (word(manager+0x98)===tile && trait(view,tile,0xfdd)===1) {
    record.clicks.push({n,kind:leave?'goodbye':'reply',id,center,count});
    send({type:'mousedown',button:0});
  } else {
    const f=i=>view.getFloat32(manager+i,true);
    send({type:'mousemove',dx:Math.round(center[0]-f(0x2c)),dy:Math.round(center[1]-f(0x34))});
  }
}
