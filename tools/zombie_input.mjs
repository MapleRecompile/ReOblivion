import {healthPrompt} from './health_prompt.mjs';
import {cellReference,completedStages} from './player_items.mjs';
import {dungeonState} from './dungeon_input.mjs';
import {activationTarget} from './inventory_input.mjs';

const actors=[[0x491fc,0x51445],[0x387da,0x387d8],[0x387db,0x387d8],[0x387d9,0x521e3],
  [0x38172,0x2509b],[0x38173,0x2509b],[0x38171,0x2509b],
  [0x38175,0x2509b],[0x38176,0x2509b],[0x38818,0x2509b]];
// The two ramps are joined by a narrow westbound tunnel.
const path=[[1080,340,55],[1110,760,65],[1115,1320,85],[1110,1840,75],
  [1030,2160,75],[475,2176,65],[-155,2176,55],[-160,2560,65],[-160,3060,65]];

const hallPath=[[-160,3490,60],[-130,3990,70],[-180,4410,65],
  // The corner at -1056,4608 blocks a direct line. Follow the north
  // side via PGRD 119,123,124,126,127,132, then the stairs at 133.
  [-410,4540,50],[-783,4625,55],[-904,4696,45],[-1039,4761,45],
  [-1183,4737,55],[-1298,4776,55],[-1430,4793,45],[-1583,4805,50],
  [-1761,4803,55],[-1967,4669,55],[-2198,4680,55],[-2404,4458,60],
  [-2401,4225,60],[-2406,4024,55]];

export function zombieWalk(hall=false,save=false,continuous=false) {
  if (save && !hall) throw Error('saving requires lower hall');
  const record={changes:[],keys:[],trail:[],attacks:[],polls:0,reached:[]};
  const rampEnd=continuous?2800:2200;
  const duration=hall?rampEnd+2000:rampEnd;
  const tracked=hall?actors:actors.slice(0,7);
  if (hall) {
    record.hall=[];
    record.clicks=[];
  }
  if (save) record.save={};
  let walking=false,last;
  function present(rt,n,{x,y,z,yaw,pitch,main,cg,mq,menus,cursor},magic) {
    const {view}=rt,word=p=>view.getUint32(p,true),f=p=>view.getFloat32(p,true);
    const player=word(0xad51d4),cell=word(player+0x40);
    const send=e=>rt.receiveInput(e);
    const walk=down=>{
      if (walking===down) return;
      record.keys.push([n,down]);
      walking=down;
      send({type:down?'keydown':'keyup',code:'KeyW'});
    };
    if (save && n>4200) {
      const slot=record.save;
      if (slot.down && n===slot.down+2) {
        slot.up=n;
        send({type:'keyup',code:'F5'});
      }
      if (n!==4205 && n!==4350) return;
      const state=record.changes.at(-1);
      if (!state || !cell || word(cell+12)!==0x22ff6 || record.hall.length!==hallPath.length || walking || word(player+0xb0) ||
          !menus.includes(1004) || menus.some(i=>[1001,1007,1008,1009,1011].includes(i)) ||
          Math.hypot(x+2406,y-4024,z+388)>=160) return;
      const dead=[];
      for (const [id,base] of actors.slice(4)) {
        const p=cellReference(rt,id);
        if (!p || word(word(p+28)+12)!==base) return;
        const status=word(p+0xb0);
        if (status!==2 && (status!==0 || Math.hypot(f(p+44)-x,f(p+48)-y,f(p+52)-z)<300)) return;
        dead.push(status);
      }
      const sample=dungeonState(rt,n,{x,y,z,main,mq,cg,menus});
      sample.dead=dead;
      if (n===4205) {
        slot.down=n;
        slot.samples=[sample];
        send({type:'keydown',code:'F5'});
      } else if (slot.down) slot.samples.push(sample);
      return;
    }
    if (n===record.clicks?.at(-1)?.[0]+4 || n===record.attacks.at(-1)?.n+4) send({type:'mouseup',button:0});
    if (!cell || word(cell+12)!==0x22ff6 || menus.includes(1007)) return walk(false);
    const rat=magic.changes.at(-1)?.dead;
    if (rat!==1 && rat!==2) return;
    const live=tracked.map(([id,base])=>{
      const p=cellReference(rt,id);
      if (!p || word(word(p+28)+12)!==base) throw Error('missing ramp actor '+id.toString(16));
      const pos=[44,48,52].map(i=>f(p+i));
      return {id,pos,dead:word(p+0xb0),distance:Math.hypot(pos[0]-x,pos[1]-y,pos[2]-z)};
    });
    const state={cg,mq,menus,dead:live.map(a=>a.dead),kills:word(player+0x66c),
      playerState:word(player+0xb0),stages:completedStages(rt,main)};
    const label=JSON.stringify(state);
    if (label!==last) {
      record.changes.push({n,...state});
      last=label;
    }
    const target=activationTarget(rt);
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,actors:live.map(a=>a.pos.map(Math.round)),
      target:target?word(target+12):0});
    if (rat!==2) return;
    if (hall && n>rampEnd && healthPrompt(rt,n,record,state,{main,cursor,duration,walk})) return;
    if (n>=duration-40 || (n>=rampEnd-40 && n<=rampEnd) || state.playerState || !menus.includes(1004) ||
        menus.some(i=>[1001,1008,1009,1011].includes(i))) return walk(false);
    if (n%3) return;
    const zombie=live[0];
    // Fleeing rats can run all the way back to the entrance. Defend
    // against those still in reach without turning back through the walls.
    const foe=!zombie.dead?zombie:live.slice(1).filter(a=>!a.dead && a.distance<200 &&
      Math.abs(a.pos[2]-z)<96)
      .sort((a,b)=>a.distance-b.distance)[0];
    const fighting=foe && foe.distance<255;
    const lower=hall && n>rampEnd;
    if (lower && record.reached.length!==path.length) return walk(false);
    const points=lower?hallPath:path,reached=lower?record.hall:record.reached;
    let goal=points[reached.length];
    if (!fighting && goal && Math.hypot(goal[0]-x,goal[1]-y)<=goal[2]) {
      reached.push({n,x,y,z});
      goal=points[reached.length];
    }
    if (fighting) goal=foe.pos;
    if (!goal) return walk(false);
    const tilt=fighting?(foe===zombie?0.04:0.49):0.14;
    const angle=Math.atan2(goal[0]-x,goal[1]-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((tilt-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid ramp aim');
    if (dx || dy) send({type:'mousemove',dx,dy});
    walk(Math.abs(dx)<110 && (!fighting || foe.distance>105));
    if (fighting && foe.distance<161 && Math.abs(dx)<120 && n-(record.attacks.at(-1)?.n??0)>=18) {
      record.attacks.push({n,id:foe.id,range:foe.distance});
      send({type:'mousedown',button:0});
    }
  }
  return {present,record,duration:save?4350:duration};
}
