import {cellReference,completedStages} from './player_items.mjs';
import {birthsignInput,guardDialogue} from './birthsign_input.mjs';
import {dungeonState} from './dungeon_input.mjs';
import {activationTarget} from './inventory_input.mjs';
import {dialogueMenu,emperorDialogue} from './dialogue_input.mjs';

const actors=[[0x176ff,0x17618],[0x17708,0x17620],[0x32a16,0x23f2b],[0x32a17,0x23f2a],[0x32a18,0x23f2e]];

export function ambushWalk(path,meet=false,choose=false,save=false) {
  if (path.length!==24 || path[0][0]!==0 || path.at(-1)[0]!==83 ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('invalid ambush path');
  const record={changes:[],reached:[],trail:[],keys:[],polls:0,dialogue:[]};
  if (choose && !meet) throw Error('birthsign requires the emperor');
  if (choose) record.sign={clicks:[]};
  const afterSign=choose?emperorDialogue():null;
  if (choose) record.sign.events=afterSign.events;
  if (save) record.guard={events:[],clicks:[]};
  if (save && !choose) throw Error('saving requires birthsign');
  const duration=save?8350:choose?6150:meet?3900:3300;
  const conversation=meet?emperorDialogue():null;
  if (meet) record.meeting={events:conversation.events,aim:[],polls:[],control:[]};
  let last,walking=false,lastMenu;
  function present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main}) {
    const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4),cell=word(player+0x40);
    const id=cell && word(cell+12);
    function walk(down) {
      if (walking===down) return;
      walking=down;
      record.keys.push([n,down]);
      rt.receiveInput({type:down?'keydown':'keyup',code:'KeyW'});
    }
    if (save && n>8200) {
      if (n===record.save?.down+2) {
        record.save.up=n;
        rt.receiveInput({type:'keyup',code:'F5'});
      }
      if ([8205,8250,8350].includes(n) && (n===8205 || record.save)) {
        const sign=word(player+0x644);
        if (!sign || word(sign+12)!==record.sign.applied?.id || ![50,52].includes(cg) || word(player+0xb0) ||
            !menus.includes(1004) || menus.some(i=>[1001,1007,1008,1009,1011,1032].includes(i))) return;
        const sample=dungeonState(rt,n,{x,y,z,main,mq,cg,menus},false,true);
        sample.sign=word(sign+12);
        if (n===8205) {
          record.save={down:n,samples:[]};
          rt.receiveInput({type:'keydown',code:'F5'});
        }
        record.save.samples.push(sample);
      }
      return;
    }
    if (id!==0x22288 || menus.includes(1007)) throw Error('unexpected ambush cell change');
    const refs=actors.map(([ref,base])=>{
      const p=cellReference(rt,ref);
      if (p && word(word(p+28)+12)!==base) throw Error('wrong ambush actor');
      return p;
    });
    const dead=refs.map(p=>p?word(p+0xb0):null);
    const state={id,cg,mq,menus,dead,playerState:word(player+0xb0),kills:word(player+0x66c),
      stages:completedStages(rt,main)};
    const label=JSON.stringify(state);
    if (last!==label) {
      record.changes.push({n,x,y,z,...state});
      last=label;
    }
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,actors:refs.map(p=>p?
      [44,48,52].map(off=>Math.round(rt.view.getFloat32(p+off,true))):null)});
    const meeting=record.meeting;
    if (meeting && n===meeting.stand+2) {
      meeting.standUp=n;
      rt.receiveInput({type:'keyup',code:'ControlLeft'});
    }
    if (meeting && n===meeting.down+2) {
      meeting.up=n;
      rt.receiveInput({type:'keyup',code:'Space'});
    }
    if (choose && cg>=44) {
      walk(false);
      birthsignInput(rt,n,record.sign,menus);
      if (save && cg>=50 && afterSign.events.at(-1)?.type==='closed')
        return guardDialogue(rt,n,record.guard,menus);
      if (record.sign.applied && !menus.includes(1032)) afterSign.present(rt,n,cg,menus);
      return;
    }
    if (meeting && cg>=42 && (meeting.down || meeting.events.length || menus.includes(1009))) {
      walk(false);
      conversation.present(rt,n,cg,menus);
      return;
    }
    if (menus.includes(1009)) {
      const {speaker,state,text,topics,pane}=dialogueMenu(rt);
      const menu={speaker,state,text,topics,count:pane && word(pane+0x3c)};
      if (JSON.stringify(menu)!==lastMenu) record.dialogue.push({n,...menu});
      lastMenu=JSON.stringify(menu);
    }
    if (n>=duration-50 || state.playerState || !menus.includes(1004) ||
        menus.some(i=>[1001,1008,1009,1011].includes(i)) || cg>=40 && (!meet || cg!==42)) return walk(false);
    if (n%3) return;
    if (meeting && cg===42) {
      // This checkpoint retains the patrol's sneak toggle. Activating
      // the emperor while crouched opens the pickpocket menu.
      if (!meeting.stand) {
        meeting.stand=n;
        rt.receiveInput({type:'keydown',code:'ControlLeft'});
        return walk(false);
      }
      const actor=refs[4];
      if (!actor || dead[4] || n-meeting.stand<24) return walk(false);
      const [a,b,c]=[44,48,52].map(i=>rt.view.getFloat32(actor+i,true));
      const distance=Math.hypot(a-x,b-y);
      const target=activationTarget(rt);
      if (n%15===0) meeting.aim.push({n,x,y,z,a,b,c,distance,target:target && word(target+12)});
      if (target===actor && distance<145) {
        walk(false);
        Object.assign(meeting,{down:n,distance,ref:word(actor+12)});
        rt.receiveInput({type:'keydown',code:'Space'});
        return;
      }
      const angle=Math.atan2(a-x,b-y)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
      const dy=Math.round((Math.atan2(z-c+22,distance)-pitch)*500);
      if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
      return walk(distance>85 && Math.abs(dx)<100);
    }
    let goal=path[record.reached.length+1];
    if (goal && Math.hypot(goal[1]-x,goal[2]-y)<54 && Math.abs(goal[3]-z)<78) {
      record.reached.push({n,node:goal[0],x,y,z});
      goal=path[record.reached.length+1];
    }
    if (!goal) return walk(false);
    const angle=Math.atan2(goal[1]-x,goal[2]-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((0.15-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid ambush aim');
    if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
    walk(Math.abs(dx)<110);
  }
  return {record,present,duration};
}
