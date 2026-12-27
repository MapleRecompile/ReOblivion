import {tileCenter} from './dialogue_input.mjs';
import {trait} from './inventory_input.mjs';
import {healthPrompt} from './health_prompt.mjs';

// The 21 playable CLAS forms in the 1.0.228 master (DATA flags bit 0).
const playable=new Set([0x23c08,0x23c07,0x23998,0x23997,0x237ac,0x237a9,0x237a8,0x23793,
  0x23792,0x2378f,0x2378c,0x2378b,0x2378a,0x23789,0x23788,0x23787,0x1c824,0x105d6,0x832,0x836,0x910]);

export function classInput(rt,n,record,state,options) {
  const {view}=rt,word=p=>view.getUint32(p,true),table=word(0xabee6c),manager=word(0xae14f0);
  const send=e=>rt.receiveInput(e);
  const {menus}=state,last=record.clicks.at(-1);
  const player=word(0xad51d4),base=word(player+28),form=word(base+0x104);
  if (n===last?.n+3 || n===record.notice.clicks.at(-1)?.[0]+4) send({type:'mouseup',button:0});
  if (last?.kind==='confirm' && form && word(form+12)===record.chosen && !menus.includes(1030))
    record.applied??={n,id:word(form+12)};
  if (!menus.includes(1030)) return;
  record.opened??=n;
  if (healthPrompt(rt,n,record.notice,state,{...options,classTutorial:true})) return;
  if (!record.notice.closed || menus.includes(1009) || n%4 || last && n-last.n<16) return;
  const root=word(table+29*4),menu=word(root+0x44);
  if (!root || word(menu)!==0xa279f4 || word(menu+4)!==root || word(menu+32)!==1030)
    throw Error('unexpected class menu');
  const selected=word(menu+0x3c);
  const id=selected && word(selected+12);
  record.initial??={n,id,previous:form && word(form+12)};
  if (record.initial.id!==id || !playable.has(id)) return;
  function click(tile,button,kind) {
    if (!tile || trait(view,tile,0xfa8)!==button || trait(view,tile,0xfc9)!==2 || trait(view,tile,0xfa1)===1) return;
    const center=tileCenter(view,tile);
    if (word(manager+0x98)===tile && trait(view,tile,0xfdd)===1) {
      record.clicks.push({n,button,kind,center});
      send({type:'mousedown',button:0});
    } else {
      const f=i=>view.getFloat32(manager+i,true);
      send({type:'mousemove',dx:Math.round(center[0]-f(0x2c)),dy:Math.round(center[1]-f(0x34))});
    }
  }
  if (menus.includes(1001)) {
    const dialogRoot=word(table),dialog=word(dialogRoot+0x44);
    if (word(dialog)!==0xa2952c || word(dialog+4)!==dialogRoot || word(dialog+32)!==1001 ||
        word(dialog+0x5c)!==0x589b30 || last?.kind!=='done' || record.chosen!==id) return;
    // 00589B70 accepts result 2. 00589C07 commits menu+3C to NPC+104.
    record.callback=word(dialog+0x5c);
    return click(word(dialog+0x38),5,'confirm');
  }
  if (last) return;
  const seen=new Set();
  function done(parent) {
    for (let node=word(parent+0x34);node;node=word(node)) {
      if (seen.has(node) || seen.size>=2048) throw Error('invalid class menu tree');
      seen.add(node);
      const tile=word(node+8);
      if (!tile || word(tile+16)!==parent) continue;
      if (trait(view,tile,0xfa8)===4 && trait(view,tile,0xfc9)===2) return tile;
      const child=done(tile);
      if (child) return child;
    }
  }
  record.chosen=id;
  click(done(root),4,'done');
}
