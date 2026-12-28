import {menuSnapshot} from './hud_snapshot.mjs';
import {trait} from './inventory_input.mjs';

// 0057C730 and 0057C7C0 accumulate X/Y from the widget and its locus
// ancestors. Menu coordinates use 960 units vertically at every resolution.
export function tileCenter(view,tile,{scrollable=false,extent={width:640,height:480}}={}) {
  const value=id=>trait(view,tile,id);
  const width=value(0xfcb),height=value(0xfca);
  let x=value(0xfad)+width/2,y=value(0xfac)+height/2;
  let parent=view.getUint32(tile+16,true);
  for (let i=0;parent;i++) {
    if (i>=64) throw Error('cyclic dialogue tile');
    if (trait(view,parent,0xfa6)) {
      x+=trait(view,parent,0xfad);
      y+=trait(view,parent,0xfac);
    }
    parent=view.getUint32(parent+16,true);
  }
  const scale=extent.height/960;
  if (!(width>0 && height>0 && x>=0 && x*scale<extent.width && Number.isFinite(y) && (scrollable || y>=0 && y<960)))
    throw Error('unusable dialogue choice bounds');
  return [Math.floor(x*scale),Math.floor(y*scale)];
}

export function dialogueMenu({view,guest}) {
  const word=p=>view.getUint32(p,true),table=word(0xabee6c);
  const root=table && view.getUint16(0xabee72,true)>8?word(table+32):0;
  if (!root) return null;
  const [entry]=menuSnapshot(guest,[{base:root,size:0x48}],true);
  if (entry?.menuId!==1009 || entry.bound.length!==14)
    throw Error('incomplete dialogue menu');
  const {menu}=entry;
  const actor=word(menu+0x60);
  return {
    speaker:actor?word(actor+12):0,
    state:word(menu+0x80),
    text:trait(view,word(menu+0x34),0xfa1),
    topics:trait(view,word(menu+0x3c),0xfa1),
    pane:word(menu+0x28)
  };
}

// Selection uses listindex (00591BA9), not linked-list order. The first
// displayed topic can be at the tail of the pane's child list.
export function firstChoice(view,pane) {
  const word=p=>view.getUint32(p,true);
  const count=word(pane+0x3c);
  if (!count || count>64) throw Error('invalid dialogue choice count');
  let node=word(pane+0x34),first;
  const seen=new Set();
  for (let i=0;i<count;i++) {
    if (!node) throw Error('short dialogue list');
    const tile=word(node+8),index=trait(view,tile,0xfaa),id=trait(view,tile,0xfa8);
    if (!tile || word(tile+16)!==pane || !Number.isInteger(index) || !(index>=0 && index<count) ||
        seen.has(index) || id!==101+index || trait(view,tile,0xfc9)!==2)
      throw Error('unexpected dialogue choice');
    seen.add(index);
    if (index===0) first={tile,id,count,center:tileCenter(view,tile)};
    node=word(node);
  }
  if (node || !first) throw Error('inconsistent dialogue list');
  return first;
}

export function emperorDialogue(progress) {
  const events=[],choices=[];
  let pending,phase,opened,closed,up;
  function record(n,type,detail={}) {
    const event={n,type,...detail};
    events.push(event);
    progress?.(event);
  }
  function present(rt,n,cg,menus) {
    if (up===n) rt.receiveInput({type:'mouseup',button:0});
    if (closed || cg<17) return;
    if (!menus.includes(1009)) {
      if (opened) {closed=n;record(n,'closed',{cg});}
      return;
    }
    const state=dialogueMenu(rt);
    const {speaker,topics,text,pane}=state;
    if (speaker!==0x32a18) throw Error('unexpected dialogue speaker '+speaker.toString(16));
    opened??=n;
    const key=[state.state,topics,text].join('/');
    if (key!==phase) {
      phase=key;
      record(n,'menu',{speaker,state:state.state,topics,text});
    }
    if (state.state!==1 || topics!==2) {
      pending=null;
      return;
    }
    const {view}=rt,word=p=>view.getUint32(p,true),mgr=word(0xae14f0);
    // The final reply briefly re-enables the topics panel with no rows
    // before the menu is removed. Never click an empty panel.
    if (word(pane+0x3c)===0) {
      pending=null;
      return;
    }
    if (!pending) {
      if (choices.length>=4) throw Error('unexpected extra dialogue choice');
      pending={...firstChoice(view,pane),at:n};
    }
    const step=n-pending.at;
    const {tile,center,count,id}=pending;
    if (step===3 || step===6) {
      const x=view.getFloat32(mgr+0x2c,true),y=view.getFloat32(mgr+0x34,true);
      if (!(x>=0 && x<=640 && y>=0 && y<=480)) throw Error('invalid dialogue cursor');
      rt.receiveInput({type:'mousemove',dx:Math.round(center[0]-x),dy:Math.round(center[1]-y)});
    }
    if (step===10) {
      if (word(mgr+0x98)!==tile || trait(view,tile,0xfdd)!==1 || firstChoice(view,pane).tile!==tile)
        throw Error('dialogue choice not hovered');
      rt.receiveInput({type:'mousedown',button:0});
      up=n+2;
      const choice={n,id,count,center};
      choices.push(choice);
      record(n,'click',choice);
    }
    if (step>30) throw Error('dialogue click ignored');
  }
  return {events,present,summary:(stages,party,audio)=>checkDialogue(events,stages,party,audio)};
}

// Require a fresh spoken response between each click and the next prompt.
// Only record counts and sound metadata. No dialogue strings or PCM leave
// the mounted game in the trace report.
export function checkDialogue(events,stages,party,audio) {
  const clicks=events.filter(e=>e.type==='click');
  const last=events.at(-1);
  const next=stages.findIndex(s=>s.cg===18);
  const exit=party.find(s=>s.cg>=19 && s.open===false && s.positions[2]?.[0]>450);
  if (clicks.map(e=>e.count).join()!=='1,2,1,2' || last?.type!=='closed' ||
      next<1 || stages[next-1].cg!==17 || stages[next+1]?.cg!==19 ||
      !(stages[next].n>clicks.at(-1).n && last.n>clicks.at(-1).n && exit?.n>=stages[next+1].n && exit.n>=last.n))
    throw Error('incomplete emperor dialogue or guard entry '+JSON.stringify({
      last,clicks:clicks.map(e=>e.count),stages:stages.slice(-4),final:party.at(-1)}));
  const replies=[];
  let start=-1;
  for (const click of clicks) {
    const prompt=events.find(e=>e.n>start && e.n<click.n && e.type==='menu' &&
      e.speaker===0x32a18 && e.state===1 && e.topics===2);
    const response=events.find(e=>e.n>click.n && e.type==='menu' &&
      e.speaker===0x32a18 && e.state===2 && e.topics===1);
    const end=events.find(e=>e.n>click.n && (e.type==='closed' || (e.state===1 && e.topics===2)));
    if (!prompt || click.id!==101 || !response || !(response.n<end?.n))
      throw Error('unconfirmed emperor reply');
    const plays=audio.filter(e=>e.type==='play' && e.n>=click.n && e.n<end.n &&
      e.channels===1 && e.rate===44100 && e.bits===16 && !e.loop && e.volume> -10000 &&
      Number(e.frames)%1152===0 && Number(e.offset)>=0 && Number(e.frames)>Number(e.offset) &&
      Number(e.active)>(Number(e.offset)?Number(e.skippedActive):0) && e.peak>0);
    if (!plays.length) throw Error('silent emperor reply');
    replies.push({click:click.n,response:response.n,until:end.n,
      clips:plays.map(({n,frames,offset,peak,skippedActive,skippedPeak,positionOrigin,restoredFrames})=>({
        n,frames:Number(frames),offset:Number(offset),peak,
        ...(restoredFrames?{restoredFrames,positionOrigin}:Number(offset)?{skippedActive,skippedPeak,positionOrigin}:{})
      }))});
    start=click.n;
  }
  return {events,replies,guardInside:exit.n};
}
