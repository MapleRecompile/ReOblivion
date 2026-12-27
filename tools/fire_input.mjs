import {cellReference} from './player_items.mjs';
import {scriptState} from './tripwire_input.mjs';

export function fireWalk(path) {
  if (path.length!==7 || path[0][0]!==11 || path.at(-1)[0]!==65 ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('invalid fire path');
  const record={trail:[],keys:[],reached:[],polls:0},duration=1050;
  let walking=false;
  function present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus}) {
    const word=p=>rt.view.getUint32(p,true);
    const player=word(0xad51d4),cell=word(player+0x40),id=cell && word(cell+12);
    const flame=cellReference(rt,0x486cf),logs=cellReference(rt,0x3b49e);
    if (!flame || !logs || word(word(flame+28)+12)!==0x6717f || word(word(logs+28)+12)!==0x51ac1)
      throw Error('missing cavern hazards');
    const fire=scriptState(rt,flame,0x6a9cd,2),rolling=scriptState(rt,logs,0x51ac2);
    const dead=word(player+0xb0);
    const hud=menus.includes(1004) && !menus.some(i=>[1001,1007,1008,1009,1011].includes(i));
    record.trail.push({n,x,y,z,id,cg,mq,dead,fire,rolling,hud});
    function walk(down) {
      if (down===walking) return;
      walking=down;
      record.keys.push([n,down]);
      rt.receiveInput({type:down?'keydown':'keyup',code:'KeyW'});
    }
    if (!hud || dead || id!==0x380bd || n>=duration-50) return walk(false);
    if (n%3) return;
    let goal=path[record.reached.length+1];
    if (goal && Math.hypot(goal[1]-x,goal[2]-y)<32 && Math.abs(goal[3]-z)<65) {
      record.reached.push({n,node:goal[0]});
      goal=path[record.reached.length+1];
    }
    if (!goal) return walk(false);
    const angle=Math.atan2(goal[1]-x,goal[2]-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((0.1-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid fire aim');
    if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
    walk(Math.abs(dx)<110);
  }
  return {present,record,duration};
}
