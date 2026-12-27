import {healthPrompt} from './health_prompt.mjs';
import {cellReference,completedStages} from './player_items.mjs';

// Stop on the approach to the patrol. MQ01 advances at the first line of sight.
export function sneakWalk(path) {
  if (path.length!==10 || path[0][0]!==19 || path.at(-1)[0]!==31 ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('wrong patrol path');
  const duration=1100;
  const record={polls:0,crouchPolls:0,changes:[],keys:[],trail:[],reached:[],
    sneak:{clicks:[]},eye:{clicks:[]},health:{clicks:[]}};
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
    if (n===record.down+2) {
      record.up=n;
      key('ControlLeft',false);
    }
    if ([record.sneak,record.eye,record.health].some(p=>n===p.clicks.at(-1)?.[0]+4))
      send({type:'mouseup',button:0});
    if (id!==0x380bd || menus.includes(1007)) return walk(false);
    const goblin=cellReference(rt,0x3b526);
    if (!goblin || word(word(goblin+28)+12)!==0x3b525) throw Error('missing patrol goblin');
    const state={id,menus,cg,mq,stages:completedStages(rt,main),playerState:word(player+0xb0),
      kills:word(player+0x66c),patrolState:word(goblin+0xb0)};
    const label=JSON.stringify(state);
    if (label!==last) {
      last=label;
      record.changes.push({n,x,y,z,...state});
    }
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,patrol:[44,48,52].map(i=>read(goblin+i))});
    if (n<110 || n>=duration-40 || state.playerState || !menus.includes(1004) ||
        menus.some(i=>[1001,1008,1009].includes(i))) return walk(false);
    const popup=mq===80?record.sneak:mq===82?record.eye:record.health;
    if (healthPrompt(rt,n,popup,state,{main,cursor,duration,walk,sneak:true})) return;
    if (record.sneak.closed && mq===80 && !record.down) {
      record.down=n;
      key('ControlLeft',true);
    }
    if (mq===80 || mq===82 || record.down) return walk(false);
    if (n%3) return;
    let goal=path[record.reached.length+1];
    if (goal && Math.hypot(goal[1]-x,goal[2]-y)<=48 && Math.abs(goal[3]-z)<100) {
      record.reached.push({n,x,y,z,node:goal[0]});
      goal=path[record.reached.length+1];
    }
    const [,a,b]=goal??[0,read(goblin+44),read(goblin+48)];
    const angle=Math.atan2(a-x,b-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500),dy=Math.round((0.13-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid patrol aim');
    if (dx || dy) send({type:'mousemove',dx,dy});
    walk(!!goal && Math.abs(dx)<110);
  }
  return {present,record,duration};
}
