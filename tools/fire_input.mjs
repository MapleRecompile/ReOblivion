import {cellReference} from './player_items.mjs';
import {scriptState} from './tripwire_input.mjs';
import {guardChest} from './chest_guard.mjs';
import {lootChest} from './chest_input.mjs';
import {activationTarget} from './inventory_input.mjs';

export function fireWalk(path,push=false,save=false,loot=save) {
  if (loot && !push || save && !loot) throw Error('chest requires the log descent');
  if (path.length!==(push?15:7) || path[0][0]!==11 || path[6][0]!==65 ||
      (push && (path[8][0]!==69 || path.at(-1)[0]!==79)) ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('invalid fire path');
  const record={trail:[],keys:[],reached:[],polls:0},duration=loot?2250:push?2100:1050;
  if (loot) record.chest={aim:[],changes:[],space:[],...(!save?{samples:[]}:{})};
  const log=push?record.logs={changes:[],space:[],aim:[],positions:[]}:null;
  let last;
  let walking=false;
  function present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main,cursor}) {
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
    let runners;
    if (log) {
      const dust=cellReference(rt,0x1760f1);
      runners=[0x3b518,0x3b51a].map(i=>cellReference(rt,i));
      if (!dust || !runners.every(Boolean)) throw Error('missing log chain');
      const state={rolling,destroyed:!!(word(logs+8)&0x2000),dust:scriptState(rt,dust,0x6033d),
        run:scriptState(rt,runners[0],0x51d73),dead:runners.map(p=>word(p+0xb0))};
      const label=JSON.stringify(state);
      if (last!==label) {
        last=label;
        log.changes.push({n,...state,kills:word(player+0x66c)});
      }
      if (n%10===0) log.positions.push({n,actors:runners.map(p=>[44,48,52].map(i=>Math.round(rt.view.getFloat32(p+i,true))))});
      if (n===log.down+2) {
        log.up=n;
        rt.receiveInput({type:'keyup',code:'Space'});
      }
    }
    const state={x,y,z,yaw,pitch,cg,mq,menus,main,cursor};
    // A surviving archer can trigger a resource tutorial before reaching
    // the chest. Verify the new quest stage before sending a menu click.
    if (loot && !save && log.down && !record.chest.down && !dead && id===0x380bd &&
        guardChest(rt,n,state,record,runners,walk,true)) return;
    if (loot && record.reached.at(-1)?.node===79 && !dead && id===0x380bd) {
      lootChest(rt,n,state,record,walk);
      if (!save && record.chest.closed) guardChest(rt,n,state,record,runners,walk);
      return;
    }
    if (!hud || dead || id!==0x380bd || n>=duration-50) return walk(false);
    if (n%3) return;
    let goal=path[record.reached.length+1];
    if (goal && Math.hypot(goal[1]-x,goal[2]-y)<32 && Math.abs(goal[3]-z)<65) {
      record.reached.push({n,node:goal[0]});
      goal=path[record.reached.length+1];
    }
    if (log && record.reached.at(-1)?.node===69 && rolling!==2) {
      if (log.down) return walk(false);
      const range=Math.hypot(3640-x,1253-y),angle=Math.atan2(3640-x,1253-y)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
      const dy=Math.round((Math.atan2(z+102+255,range)-pitch)*500);
      const target=activationTarget(rt);
      log.aim.push({n,range,yaw,pitch,target:target && word(target+12)});
      if (target===logs && range<145 && n<duration-60) {
        walk(false);
        log.down=n;
        rt.receiveInput({type:'keydown',code:'Space'});
      } else {
        if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
        walk(range>80 && Math.abs(dx)<100);
      }
      return;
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
