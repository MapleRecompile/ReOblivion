import {dungeonState,keyMessage} from './dungeon_input.mjs';
import {activationTarget} from './inventory_input.mjs';
import {acquiredItem,cellReference,completedStages,doorOpenBit,questForm} from './player_items.mjs';

export function sewerWalk(path,save=false) {
  if (path.length!==24 || path[0][0]!==108 || path[3][0]!==182 || path[4][0]!==116 ||
      path.at(-1)[0]!==144 || !path.every(row=>row.length===4 && row.every(Number.isFinite)))
    throw Error('invalid secret passage');
  const record={changes:[],keys:[],jumps:[],reached:[],trail:[],polls:0};
  const duration=2600;
  let walking=false,last,objective;
  function present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main}) {
    const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4),cell=word(player+0x40);
    const id=cell && word(cell+12),live=!!cell && menus.includes(1004) && !menus.includes(1007);
    const send=e=>rt.receiveInput(e);
    function walk(down) {
      if (walking===down) return;
      walking=down;
      record.keys.push([n,down]);
      send({type:down?'keydown':'keyup',code:'KeyW'});
    }
    if (save && n===record.save?.down+2) {
      record.save.up=n;
      send({type:'keyup',code:'F5'});
    }
    if (save && [2450,2500,2600].includes(n) && record.hatch && live && id===0x272f2 &&
        cg===88 && mq===84 && !word(player+0xb0) && !menus.some(i=>[1001,1008,1009,1011].includes(i))) {
      const sample=dungeonState(rt,n,{x,y,z,cg,mq,menus,main},false,false,false,true);
      if (n===2450 && sample.next===20 && sample.amulet.count===1 && !sample.key.count) {
        record.save={down:n,samples:[]};
        send({type:'keydown',code:'F5'});
      }
      record.save?.samples.push(sample);
    }
    const jump=record.jumps.at(-1);
    if (n===jump?.down+2) {
      jump.up=n;
      send({type:'keyup',code:'KeyE'});
    }
    const action=record.hatch??record.door;
    if (n===action?.down+2) {
      action.up=n;
      send({type:'keyup',code:'Space'});
    }
    objective??=questForm(rt,0x1e724);
    const door=live && id===0x22282?cellReference(rt,0x2282e):0;
    const ladder=live && id===0x272f2?cellReference(rt,0x666b7):0;
    const state={id,cg,mq,menus,playerState:word(player+0xb0),kills:word(player+0x66c),
      next:rt.guest[objective+0x5c],completed:completedStages(rt,objective),
      key:acquiredItem(rt,0x1e702),amulet:acquiredItem(rt,0x250a0),open:!!door && doorOpenBit(rt,door),
      ladder:ladder && word(word(ladder+28)+12)};
    if (record.door && !record.hatch)
      keyMessage(rt,n,record.door,menus,id,0x22282,0x2282e);
    const label=JSON.stringify(state);
    if (last!==label) {
      record.changes.push({n,x,y,z,...state});
      last=label;
    }
    const target=live?activationTarget(rt):0;
    if (n%10===0) record.trail.push({n,id,x,y,z,yaw,pitch,target:target && word(target+12)});
    if (!live || state.playerState || id!==0x22282 || record.hatch || n>=duration-50 ||
        menus.some(i=>[1001,1008,1009,1011].includes(i))) return walk(false);
    if (n%3) return;
    let goal=path[record.reached.length];
    if (goal && Math.hypot(goal[1]-x,goal[2]-y)<48 && Math.abs(goal[3]-z)<78) {
      record.reached.push({n,node:goal[0],x,y,z});
      goal=path[record.reached.length];
    }
    // A raised sill separates the chamber from the assassin's passage.
    if (goal?.[0]===182 && walking && x<2975 && n-record.reached.at(-1).n>=12 &&
        (!jump || n-jump.down>90) && record.jumps.length<3) {
      record.jumps.push({down:n,x,y,z,polls:[]});
      send({type:'keydown',code:'KeyE'});
    }
    const atDoor=x>4280 && y<9530 && !state.open;
    const atHatch=x>4930;
    let tilt=0.12,move=!!goal;
    if (atDoor || atHatch) {
      const ref=atDoor?door:cellReference(rt,0x270e2);
      if (!ref || (atDoor && (state.key.count!==1 || record.door)) ||
          (atHatch && (!record.door || state.key.count))) return walk(false);
      const a=rt.view.getFloat32(ref+44,true),b=rt.view.getFloat32(ref+48,true);
      const range=Math.hypot(a-x,b-y);
      if (range<140 && target===ref) {
        walk(false);
        const input={down:n,id:word(ref+12),x,y,z,range,space:[]};
        if (atDoor) record.door=input;
        else record.hatch=input;
        send({type:'keydown',code:'Space'});
        return;
      }
      tilt=atDoor?0.12:Math.atan2(94,Math.max(range,15));
      move=range>76;
      goal=[null,a,b];
    }
    if (!goal) return walk(false);
    const angle=Math.atan2(goal[1]-x,goal[2]-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((tilt-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid sewer aim');
    if (dx || dy) send({type:'mousemove',dx,dy});
    walk(move && Math.abs(dx)<110);
  }
  return {record,present,duration};
}
