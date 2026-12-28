import {completedStages} from './player_items.mjs';
import {healthPrompt} from './health_prompt.mjs';

// A runner can dodge the logs and reach the player after the menu closes.
// Defend only against the two observed runners. On the upper shelf
// approach a ranged survivor, then return to the original chest position.
export function guardChest(rt,n,state,record,runners,walk,approach=false) {
  const {x,y,z,menus,main,cursor,yaw,pitch,cg,mq}=state;
  const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4);
  const guard=record[approach?'approach':'guard']??={attacks:[],changes:[],notices:[]};
  if (!approach) guard.anchor??={x,y,z};
  const send=e=>rt.receiveInput(e);
  let notice=guard.notices.at(-1);
  if (n===guard.attacks.at(-1)?.n+4 || n===notice?.clicks.at(-1)?.[0]+4)
    send({type:'mouseup',button:0});
  const current={cg,mq,menus,playerState:word(player+0xb0),stages:completedStages(rt,main),
    kills:word(player+0x66c),dead:runners.map(p=>word(p+0xb0))};
  const previous=guard.changes.at(-1);
  if (!previous || Object.keys(current).some(k=>String(current[k])!==String(previous[k])))
    guard.changes.push({n,...current});
  if (menus.includes(1011) && (!notice || notice.closed)) {
    walk(false);
    const added=previous?current.stages.filter(i=>!previous.stages.includes(i)):[];
    if (added.length!==1 || ![72,73,74].includes(added[0])) return true;
    notice={stage:added[0],clicks:[]};
    guard.notices.push(notice);
  }
  if (notice && healthPrompt(rt,n,notice,current,{main,cursor,duration:2250,walk,resourceStage:notice.stage})) return true;
  if (approach) return false;
  if (n>=2090 || current.playerState || !menus.includes(1004) ||
      menus.some(id=>[1001,1007,1008,1009,1011].includes(id))) return walk(false);
  if (n%3) return;
  const foes=[];
  for (const [index,p] of runners.entries()) {
    if (current.dead[index]) continue;
    const [a,b,c]=[44,48,52].map(i=>rt.view.getFloat32(p+i,true));
    const range=Math.hypot(a-x,b-y,c-z);
    const nearby=Math.hypot(a-guard.anchor.x,b-guard.anchor.y)<410 && Math.abs(c-guard.anchor.z)<90;
    if ((range<220 || n<1995 && nearby && range<650) && Math.abs(c-z)<90) foes.push({id:word(p+12),a,b,range});
  }
  const foe=foes.sort((a,b)=>a.range-b.range)[0];
  const distance=Math.hypot(x-guard.anchor.x,y-guard.anchor.y);
  if (!foe && distance<26) return walk(false);
  const angle=Math.atan2((foe?.a??guard.anchor.x)-x,(foe?.b??guard.anchor.y)-y)-yaw;
  const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
  const dy=Math.round((0.18-pitch)*500);
  if (!Number.isFinite(dx+dy)) throw Error('invalid chest defense aim');
  if (dx || dy) send({type:'mousemove',dx,dy});
  walk(Math.abs(dx)<90 && (!foe || foe.range>106 && n<1995 && distance<460));
  if (foe && foe.range<154 && Math.abs(dx)<110 && n-(guard.attacks.at(-1)?.n??0)>=18) {
    guard.attacks.push({n,id:foe.id,range:foe.range});
    send({type:'mousedown',button:0});
  }
}
