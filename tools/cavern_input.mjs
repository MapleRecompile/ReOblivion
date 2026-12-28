import {dungeonState} from './dungeon_input.mjs';
import {healthPrompt} from './health_prompt.mjs';
import {cellReference,completedStages} from './player_items.mjs';
import {activationTarget} from './inventory_input.mjs';

// The route is computed by interior_path from this copy of the master.
// Aim and movement are ordinary input events. Never assign a guest position.
export function cavernWalk(path,save=false,continuous=false) {
  if (path.length!==59 || path[0][0]!==145 || path.at(-1)[0]!==319 ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('wrong cavern route');
  const record={changes:[],trail:[],reached:[],keys:[],polls:0,attacks:[],clicks:[]};
  const duration=save?4650:4500;
  // Hall rats remain in this cell and can pursue the player down the
  // corridor. Keep their identities and death states across the handoff.
  const refs=[0x159838,0x38174,0x159832];
  if (continuous) {
    refs.push(0x38172,0x38173,0x38171,0x38175,0x38176,0x38818);
    record.actorRefs=refs;
  }
  let walking=false,last;
  function present(rt,n,{x,y,z,yaw,pitch,main,cg,mq,menus,cursor}) {
    const word=p=>rt.view.getUint32(p,true),read=p=>rt.view.getFloat32(p,true);
    const player=word(0xad51d4),cell=word(player+0x40),id=cell && word(cell+12);
    const send=e=>rt.receiveInput(e);
    const key=(code,down)=>send({type:down?'keydown':'keyup',code});
    const walk=down=>{
      if (walking===down) return;
      record.keys.push([n,down]);
      key('KeyW',walking=down);
    };
    if (n>4500) {
      if (n===record.save?.down+2) {
        record.save.up=n;
        key('F5',false);
      }
      if (save && [4505,4550,4650].includes(n)) {
        const sample=dungeonState(rt,n,{x,y,z,main,mq,cg,menus},true);
        if (!record.down || sample.back!==0x2485c || word(player+0xb0) || !menus.includes(1004) ||
            menus.some(i=>[1001,1008,1009,1011].includes(i))) throw Error('unsafe cavern checkpoint');
        if (n===4505) {
          record.save={down:n,samples:[]};
          key('F5',true);
        }
        record.save.samples.push(sample);
      }
      return;
    }
    if (n===record.down+2) {
      record.up=n;
      key('Space',false);
    }
    if (n===record.attacks.at(-1)?.n+4 || n===record.clicks.at(-1)?.[0]+4 ||
        n===record.hotkeys?.clicks.at(-1)?.[0]+4)
      send({type:'mouseup',button:0});
    const active=id===0x22ff6 && !record.down && !menus.includes(1007);
    const live=active?refs.map(ref=>{
      const p=cellReference(rt,ref);
      if (!p || word(word(p+28)+12)!==0x2509b) throw Error('missing corridor rat '+ref.toString(16));
      const pos=[44,48,52].map(offset=>read(p+offset));
      return {ref,pos,dead:word(p+0xb0),range:Math.hypot(pos[0]-x,pos[1]-y,pos[2]-z)};
    }):[];
    const state={id,menus,cg,mq,stages:completedStages(rt,main),playerState:word(player+0xb0),
      kills:word(player+0x66c),dead:live.map(r=>r.dead)};
    const label=JSON.stringify(state);
    if (label!==last) {
      last=label;
      record.changes.push({n,x,y,z,...state});
    }
    const target=active?activationTarget(rt):0;
    if (n%10===0) {
      const back=id===0x380bd && !menus.includes(1007) && menus.includes(1004)?cellReference(rt,0x3816d):0;
      record.trail.push({n,id,x,y,z,yaw,pitch,back:back && word(word(back+28)+12),
        target:target && word(target+12),actors:live.map(r=>r.pos.map(Math.round))});
    }
    if (!active || n<110 || n>=4460 || state.playerState || !menus.includes(1004) ||
        menus.some(i=>[1001,1008,1009].includes(i))) return walk(false);
    const popup=mq===76?record.hotkeys??={clicks:[]}:record;
    if (healthPrompt(rt,n,popup,state,{main,cursor,duration,walk,hotkeys:true}) || n%3) return;
    const foe=live.filter(r=>!r.dead && r.range<205 && Math.abs(r.pos[2]-z)<96)
      .sort((a,b)=>a.range-b.range)[0];
    let goal=path[record.reached.length+1];
    if (!foe && goal && Math.hypot(goal[1]-x,goal[2]-y)<=54 && Math.abs(goal[3]-z)<100) {
      record.reached.push({n,x,y,z,node:goal[0]});
      goal=path[record.reached.length+1];
    }
    let a,b,tilt=0.12;
    if (foe) {
      [a,b]=foe.pos;
      tilt=0.49;
    } else if (goal) {
      [,a,b]=goal;
    } else {
      const door=cellReference(rt,0x381b8);
      if (!door || word(word(door+28)+12)!==0x2485c) throw Error('missing cavern door');
      a=read(door+44);
      b=read(door+48);
      tilt=0.04;
      const range=Math.hypot(a-x,b-y);
      if (target===door && range<145) {
        walk(false);
        record.down=n;
        record.door={n,ref:word(door+12),range,x,y,z};
        key('Space',true);
        return;
      }
    }
    const angle=Math.atan2(a-x,b-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500),dy=Math.round((tilt-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid cavern aim');
    if (dx || dy) send({type:'mousemove',dx,dy});
    walk(Math.abs(dx)<110 && (foe?foe.range>105:!!goal || Math.hypot(a-x,b-y)>72));
    if (foe && foe.range<161 && Math.abs(dx)<120 && n-(record.attacks.at(-1)?.n??0)>=18) {
      record.attacks.push({n,id:foe.ref,range:foe.range});
      send({type:'mousedown',button:0});
    }
  }
  return {present,record,duration};
}
