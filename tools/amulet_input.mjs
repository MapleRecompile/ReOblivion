import {dungeonState} from './dungeon_input.mjs';
import {classInput} from './class_input.mjs';
import {guardDialogue} from './birthsign_input.mjs';
import {healAtChest} from './camp_input.mjs';
import {healthPrompt} from './health_prompt.mjs';
import {acquiredItem,cellReference,completedStages,doorOpenBit,questForm} from './player_items.mjs';
import {dialogueMenu,emperorDialogue} from './dialogue_input.mjs';
import {activationTarget} from './inventory_input.mjs';

const actors=[0x32a16,0x32a17,0x32a18,0x1e703,0x1d10d,0x1d0f4,0x1d0f0,0x1d0ef];

export function amuletWalk(path,defend=false,choose=false,exitKey=false) {
  if (path.length!==25 || path[0][0]!==0 || path.at(-1)[0]!==108 ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('invalid Sanctum passage');
  // A longer fight can delay the class menu beyond frame 5500.
  const duration=exitKey?22000:defend?11200:4300;
  const dialogue=emperorDialogue();
  const record={changes:[],reached:[],trail:[],keys:[],polls:0,events:dialogue.events,menus:[],heal:{keys:[],clicks:[],counts:[]},notices:[]};
  if (exitKey) record.farewell={events:[],clicks:[]};
  let nextQuest;
  if (choose) record.profession={clicks:[],notice:{clicks:[]}};
  if (defend) {
    record.attacks=[];
    record.guard={events:[],clicks:[]};
  }
  let last,walking=false,lastMenu;
  function present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main,cursor}) {
    const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4),cell=word(player+0x40);
    const id=cell && word(cell+12);
    function walk(down) {
      if (walking===down) return;
      walking=down;
      record.keys.push([n,down]);
      rt.receiveInput({type:down?'keydown':'keyup',code:'KeyW'});
    }
    if (exitKey && n===100 && (cg<58 || cg>68 || mq!==82)) throw Error('wrong Sanctum checkpoint');
    if (id!==0x22282 || menus.includes(1007)) throw Error('left the Sanctum');
    const refs=actors.map(ref=>cellReference(rt,ref));
    const gate=cellReference(rt,0x1760f);
    const pos=p=>p?[44,48,52].map(off=>rt.view.getFloat32(p+off,true)):null;
    const dead=refs.map(p=>p?word(p+0xb0):null);
    const state={id,cg,mq,menus,dead,playerState:word(player+0xb0),kills:word(player+0x66c),
      // GetPlayerControlsDisabled reads this byte at 004EC102.
      disabled:rt.guest[player+0x5c0],stages:completedStages(rt,main),open:doorOpenBit(rt,gate),amulet:acquiredItem(rt,0x250a0)};
    if (exitKey) {
      nextQuest??=questForm(rt,0x1e724);
      const active=word(player+0x5f4);
      Object.assign(state,{key:acquiredItem(rt,0x1e702),next:rt.guest[nextQuest+0x5c],
        completed:completedStages(rt,nextQuest),active:active && word(active+12)});
    }
    const label=JSON.stringify(state);
    if (last!==label) {
      record.changes.push({n,x,y,z,...state,emperor:pos(refs[2]),assassin:pos(refs[3])});
      last=label;
    }
    const target=activationTarget(rt);
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,target:target && word(target+12),actors:refs.map(pos)});
    if (!record.heal.hud) {
      const [down,code]=record.heal.keys.at(-1)??[];
      if (n===down+2) rt.receiveInput({type:'keyup',code});
      if (n===record.heal.clicks.at(-1)?.n+3 || n===record.notices[0]?.clicks.at(-1)?.[0]+4)
        rt.receiveInput({type:'mouseup',button:0});
      if (n>460) throw Error('Sanctum healing incomplete '+JSON.stringify(record.heal));
      if (menus.includes(1011) && !record.notices.length && state.stages.includes(36) &&
          !record.changes[0].stages.includes(36)) record.notices.push({stage:36,clicks:[]});
      if (record.notices.length && healthPrompt(rt,n,record.notices[0],state,
          {main,cursor,duration,walk,resourceStage:36})) return;
      return healAtChest(rt,n,record.heal,620);
    }
    if (n===record.down+2) {
      record.up=n;
      rt.receiveInput({type:'keyup',code:'Space'});
    }
    if (n===record.attacks?.at(-1)?.n+4) rt.receiveInput({type:'mouseup',button:0});
    if (defend && cg>=86) {
      walk(false);
      guardDialogue(rt,n,record.guard,menus);
      if (choose && cg>=87 && record.guard.closed)
        classInput(rt,n,record.profession,state,{main,cursor,duration,walk});
      if (exitKey && record.profession.applied) {
        guardDialogue(rt,n,record.farewell,menus,[1,2,1]);
        if (n===record.save?.down+2) {
          record.save.up=n;
          rt.receiveInput({type:'keyup',code:'F5'});
        }
        if (n%50 || !record.farewell.closed || n<record.farewell.closed+80 || cg!==88 ||
            state.key.count!==1 || state.next!==20 || state.disabled || !menus.includes(1004) ||
            menus.some(i=>[1001,1007,1008,1009,1011,1030].includes(i))) return;
        if (!record.save && n<=duration-150) {
          record.save={down:n,samples:[]};
          rt.receiveInput({type:'keydown',code:'F5'});
        }
        if (record.save) {
          const s=dungeonState(rt,n,{x,y,z,main,mq,cg,menus},false,false,true);
          record.save.samples.push(s);
        }
      }
      return;
    }
    if (menus.includes(1009)) {
      walk(false);
      const {speaker,state,text,topics,pane}=dialogueMenu(rt);
      const menu={speaker,state,text,topics,count:pane && word(pane+0x3c)};
      if (JSON.stringify(menu)!==lastMenu) record.menus.push({n,...menu});
      lastMenu=JSON.stringify(menu);
      if (speaker===0x32a18) dialogue.present(rt,n,cg,menus);
      return;
    }
    if (record.events.length) dialogue.present(rt,n,cg,menus);
    if (n>=duration-50 || state.playerState || !menus.includes(1004) || (cg>=74 && (!defend || cg!==80)) ||
        menus.some(i=>[1001,1008,1011].includes(i))) return walk(false);
    if (n%3) return;
    if (cg===80) {
      if (state.disabled) return walk(false);
      const actor=refs[3];
      if (!actor || dead[3]) return walk(false);
      const [a,b,c]=pos(actor);
      const range=Math.hypot(a-x,b-y,c-z);
      const angle=Math.atan2(a-x,b-y)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
      const dy=Math.round((0.18-pitch)*500);
      if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
      walk(range>100 && Math.abs(dx)<110);
      if (target===actor && range<154 && Math.abs(dx)<105 && n-(record.attacks.at(-1)?.n??0)>=18) {
        record.attacks.push({n,id:word(actor+12),range,target:target && word(target+12)});
        rt.receiveInput({type:'mousedown',button:0});
      }
      return;
    }
    let goal=path[record.reached.length+1];
    if (cg<70 && goal && Math.hypot(goal[1]-x,goal[2]-y)<54 && Math.abs(goal[3]-z)<78) {
      record.reached.push({n,node:goal[0],x,y,z});
      goal=path[record.reached.length+1];
    }
    if (cg>=70) {
      if (record.down || !refs[2]) return walk(false);
      const [a,b,c]=pos(refs[2]);
      if (cg===73 && target===refs[2] && Math.hypot(a-x,b-y)<145) {
        walk(false);
        record.down=n;
        record.activated=word(target+12);
        rt.receiveInput({type:'keydown',code:'Space'});
        return;
      }
      goal=[null,a,b,c];
    }
    if (!goal) return walk(false);
    const angle=Math.atan2(goal[1]-x,goal[2]-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const distance=Math.hypot(goal[1]-x,goal[2]-y);
    const dy=Math.round(((goal[0]===null?Math.atan2(z-goal[3]+22,distance):0.15)-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid Sanctum aim');
    if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
    walk(Math.abs(dx)<110 && (goal[0]!==null || distance>85));
  }
  return {record,present,duration};
}
