import {gearTarget} from './pit_gear.mjs';
import {acquiredItem,cellReference,completedStages} from './player_items.mjs';
import {dungeonState} from './dungeon_input.mjs';
import {activationTarget,inventoryState,trait} from './inventory_input.mjs';
import {healthPrompt} from './health_prompt.mjs';

const goblins=[[0x3b543,0x3b542],[0x3b52f,0x3b517],[0x3b52e,0x3b52d],[0x3b541,0x3b531]];

export function campActors(rt,{x,y,z}) {
  const word=p=>rt.view.getUint32(p,true);
  return goblins.map(([id,base])=>{
    const ref=cellReference(rt,id);
    if (!ref || word(word(ref+28)+12)!==base) throw Error('missing camp actor '+id.toString(16));
    const pos=[44,48,52].map(i=>rt.view.getFloat32(ref+i,true));
    return {id,pos,dead:word(ref+0xb0),range:Math.hypot(pos[0]-x,pos[1]-y,pos[2]-z)};
  });
}

export function healAtChest(rt,n,heal,settleMs=0) {
  const {view}=rt,word=p=>view.getUint32(p,true),manager=word(0xae14f0);
  const send=e=>rt.receiveInput(e);
  const ui=inventoryState(rt),count=acquiredItem(rt,0x9310).count;
  const [down,code]=heal.keys.at(-1)??[];
  if (count!==heal.counts.at(-1)?.[1]) {
    heal.counts.push([n,count]);
    // Measure from the guest inventory change, not the earlier mouse
    // press. At fast menu rates 15 frames may be shorter than one gulp.
    if (settleMs && heal.clicks.length) heal.nextAction=performance.now()+settleMs;
  }
  function key(code) {
    heal.keys.push([n,code]);
    send({type:'keydown',code});
  }
  if (!heal.keys.length) {
    if (n>=110 && count===3 && !ui.top && ui.mode===1) key('Tab');
    return;
  }
  if (heal.leave) {
    if (n>heal.leave+2 && !ui.top && ui.mode===1) heal.hud=n;
    return;
  }
  if (!ui.active && ui.top===1 && n-down>16 && code==='Tab') key('F2');
  if (!ui.active || ui.visible!==2 || n-down<18 || n%4) return;
  if (settleMs && performance.now()<heal.nextAction) return;
  if (count===1 && heal.clicks.length===2 && n-heal.clicks[1].n>15) {
    key('Tab');
    heal.leave=n;
    return;
  }
  if (count!==3-heal.clicks.length || count<2 || n-heal.counts.at(-1)[0]<15) return;
  const probe=heal.probe?null:heal.probe={n,rows:[]};
  const row=gearTarget(rt,false,[0x9310],probe);
  if (!row) return;
  const {tile,center,id,form}=row;
  if (probe) probe.center=center;
  if (word(manager+0x98)===tile && trait(view,tile,0xfdd)===1) {
    heal.clicks.push({n,id,form,center});
    send({type:'mousedown',button:0});
  } else {
    const f=i=>view.getFloat32(manager+i,true);
    const scroll=center[1]>344?-120:center[1]<128?120:0;
    send({type:'mousemove',dx:Math.round(center[0]-f(0x2c)),dy:Math.round((scroll?230:center[1])-f(0x34))});
    if (scroll && n%8===0) {
      (heal.scroll??=[]).push([n,center[1],scroll]);
      send({type:'wheel',wheel:scroll});
    }
  }
}

export function campWalk(path,exit=false,save=false,heal=false,live=false,returnPath) {
  if (save && live) throw Error('unexpected live camp save');
  if (save && !exit) throw Error('cannot save before entering the Subterrane');
  if (path.length!==(exit?39:26) || path[0][0]!==79 || path.at(-1)[0]!==(exit?199:120) ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('invalid camp path');
  const record={trail:[],changes:[],keys:[],reached:[],polls:0,attacks:[],casts:[],castPolls:0,notices:[]};
  if (heal) record.heal={keys:[],clicks:[],counts:[]};
  // A long pursuit can consume several thousand Presents. Keep the
  // original F5 timeline for isolated runs and extend live steering.
  const duration=save?8850:exit?(live?12000:8700):6200;
  if (live && exit) record.liveEnd=duration;
  const pursuit=[];
  if (returnPath && (returnPath.length!==23 || returnPath[0][0]!==222 || returnPath.at(-1)[0]!==271 ||
      !returnPath.every(p=>p.length===4 && p.every(Number.isFinite)))) throw Error('invalid camp pit return');
  let returning;
  let walking=false,last,notice,castAt=-Infinity;
  function present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main,cursor}) {
    const word=p=>rt.view.getUint32(p,true),send=e=>rt.receiveInput(e);
    const player=word(0xad51d4),cell=word(player+0x40),id=cell && word(cell+12);
    function walk(down) {
      if (down===walking) return;
      walking=down;
      record.keys.push([n,down]);
      send({type:down?'keydown':'keyup',code:'KeyW'});
    }
    if (save && n>8700) {
      if (n===record.save?.down+2) {
        record.save.up=n;
        send({type:'keyup',code:'F5'});
      }
      if ([8705,8750,8850].includes(n) && (n===8705 || record.save)) {
        if (!record.down || id!==0x22288 || word(player+0xb0) || !menus.includes(1004) ||
            menus.some(i=>[1001,1007,1008,1009,1011].includes(i))) return;
        const sample=dungeonState(rt,n,{x,y,z,main,mq,cg,menus},false,true);
        if (sample.back!==0x2485c || Math.hypot(x-3200.538,y-3203.458,z+760.789)>=60) return;
        if (n===8705) {
          record.save={down:n,samples:[]};
          send({type:'keydown',code:'F5'});
        }
        record.save.samples.push(sample);
      }
      return;
    }
    if (n===record.casts.at(-1)?.n+3) send({type:'keyup',code:'KeyC'});
    if (n===record.attacks.at(-1)?.n+4 || n===notice?.clicks.at(-1)?.[0]+4) send({type:'mouseup',button:0});
    if (n===record.down+2) {
      record.up=n;
      send({type:'keyup',code:'Space'});
    }
    if (record.down) {
      if (live && [duration-100,duration-50,duration].includes(n) && id===0x22288 && !menus.includes(1007))
        (record.samples??=[]).push(dungeonState(rt,n,{x,y,z,main,mq,cg,menus},false,true));
      const state={id,menus,cg,mq,stages:completedStages(rt,main),playerState:word(player+0xb0),kills:word(player+0x66c)};
      const label=JSON.stringify(state);
      if (last!==label) {
        last=label;
        record.travel.push({n,x,y,z,...state});
      }
      if (n%10===0) {
        const back=id===0x22288 && !menus.includes(1007) && menus.includes(1004)?cellReference(rt,0x26c36):0;
        record.trail.push({n,id,x,y,z,back:back && word(word(back+28)+12)});
      }
      return;
    }
    if (id!==0x380bd || menus.includes(1007)) return walk(false);
    const actors=campActors(rt,{x,y,z});
    const state={id,menus,cg,mq,stages:completedStages(rt,main),playerState:word(player+0xb0),
      kills:word(player+0x66c),dead:actors.map(a=>a.dead)};
    const label=JSON.stringify(state);
    if (label!==last) {
      last=label;
      record.changes.push({n,x,y,z,...state});
    }
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,actors:actors.map(a=>a.pos)});
    if (heal && !record.heal.hud) {
      const [down,code]=record.heal.keys.at(-1)??[];
      if (n===down+2) send({type:'keyup',code});
      if (n===record.heal.clicks.at(-1)?.n+3) send({type:'mouseup',button:0});
      if (n>460) throw Error('camp healing incomplete '+JSON.stringify(record.heal));
    }
    if (n>=(save?8700:duration)-50 || state.playerState || !menus.includes(1004) ||
        menus.some(i=>[1001,1008,1009].includes(i))) return walk(false);
    if (menus.includes(1011) && (!notice || notice.closed)) {
      const previous=record.changes.at(-2);
      const added=previous?state.stages.filter(s=>!previous.stages.includes(s)):[];
      if (added.length!==1 || !((heal && !record.heal.hud && added[0]===36) || [72,73,74].includes(added[0])) || record.changes.at(-1).n!==n)
        return walk(false);
      notice={stage:added[0],clicks:[]};
      record.notices.push(notice);
    }
    if (notice && healthPrompt(rt,n,notice,state,{main,cursor,duration,walk,resourceStage:notice.stage})) return;
    if (heal && !record.heal.hud) return healAtChest(rt,n,record.heal,live?620:0);
    if (n%3) return;
    let goal=path[record.reached.length+1];
    if (goal && Math.hypot(goal[1]-x,goal[2]-y)<54 && Math.abs(goal[3]-z)<80) {
      record.reached.push({n,node:goal[0],x,y,z});
      goal=path[record.reached.length+1];
    }
    const foe=actors.filter(a=>!a.dead && Math.abs(a.pos[2]-z)<100 && a.range<650)
      .sort((a,b)=>a.range-b.range)[0];
    // Cast while closing on the staff user. A large rock separates the
    // two ledges and prevents melee when the witch backs away to the west.
    const witch=foe?.id===0x3b52e && y>3800;
    const ranged=witch?record.casts.filter(c=>c.id===foe.id).length<5:
      foe && foe.id!==0x3b52e && !state.stages.includes(73);
    const cast=ranged && foe.range>=175 && performance.now()-castAt>3400 && n-(record.casts.at(-1)?.n??0)>=65;
    const melee=!cast && foe && (foe.range<175 || witch);
    const target=melee || cast;
    // The witch can flee around the rocks to the west. Retrace the
    // detour on the same ledge before resuming the path to the door.
    if (witch) {
      const prev=pursuit.at(-1);
      if (!prev || Math.hypot(prev[1]-x,prev[2]-y)>90) pursuit.push([-1,x,y,z]);
    } else if (!target && !returning && !record.recovery && returnPath && z< -600 &&
               record.reached.at(-1)?.node===271) {
      // Only recover from an observed fall. Never move the player directly
      // or credit the detour as progress along the main path.
      const distance=([,a,b,c])=>Math.hypot(a-x,b-y,c-z);
      const near=returnPath.slice(0,3).sort((a,b)=>distance(a)-distance(b))[0];
      if (distance(near)<200) {
        pursuit.length=0;
        returning=returnPath.slice(returnPath.indexOf(near));
        record.recovery={start:{n,node:near[0],x,y,z},steps:[]};
      }
    }
    if (!target && returning) {
      const [node,a,b,c]=returning[0];
      if (Math.hypot(a-x,b-y)<54 && Math.abs(c-z)<80) {
        record.recovery.steps.push({n,node,x,y,z});
        returning.shift();
        if (!returning.length) returning=null;
      }
      goal=returning?.[0]??goal;
    } else if (!target && pursuit.length) {
      while (pursuit.length && Math.hypot(pursuit.at(-1)[1]-x,pursuit.at(-1)[2]-y)<55) pursuit.pop();
      goal=pursuit.at(-1)??goal;
    }
    if (!target && !goal) {
      if (!exit) return walk(false);
      const door=cellReference(rt,0x3816c);
      if (!door || word(word(door+28)+12)!==0x4f701) throw Error('missing Subterrane door');
      const a=rt.view.getFloat32(door+44,true),b=rt.view.getFloat32(door+48,true);
      const range=Math.hypot(a-x,b-y);
      if (activationTarget(rt)===door && range<145) {
        walk(false);
        record.down=n;
        record.door={n,x,y,z,range,id:word(door+12)};
        record.travel=[];
        send({type:'keydown',code:'Space'});
        return;
      }
      goal=[null,a,b,0];
    }
    const [a,b,c]=target?foe.pos:goal.slice(1);
    const angle=Math.atan2(a-x,b-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const tilt=cast?Math.atan2(z+32-c,Math.hypot(a-x,b-y)):melee?0.18:0.1;
    const dy=Math.round((tilt-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid camp aim');
    if (dx || dy) send({type:'mousemove',dx,dy});
    walk(!cast && Math.abs(dx)<110 && (melee?foe.range>100:goal[0]!==null || Math.hypot(a-x,b-y)>70));
    if (cast && Math.abs(dx)<40 && Math.abs(dy)<45) {
      record.casts.push({n,id:foe.id,range:foe.range});
      castAt=performance.now();
      send({type:'keydown',code:'KeyC'});
    }
    if (melee && foe.range<154 && Math.abs(dx)<105 && n-(record.attacks.at(-1)?.n??0)>=18) {
      record.attacks.push({n,id:foe.id,range:foe.range});
      send({type:'mousedown',button:0});
    }
  }
  return {present,record,duration};
}
