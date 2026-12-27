import {cellReference} from './player_items.mjs';
import {dungeonState} from './dungeon_input.mjs';
import {activationTarget} from './inventory_input.mjs';

const actors=[0x32a16,0x32a17,0x32a18,0x1774a,0x17734,0x1772e,0x1770c,0x17752,0x17754];

export function sanctumWalk(path,enter=false,save=false) {
  if (save && !enter) throw Error('cannot save before entering the Sanctum');
  if (path.length!==53 || path[0][0]!==71 || path.at(-1)[0]!==275 ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('invalid Sanctum approach');
  const duration=save?4350:4200;
  const record={changes:[],reached:[],trail:[],keys:[],polls:0};
  let last,walking=false;
  function present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main}) {
    const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4),cell=word(player+0x40);
    const id=cell && word(cell+12);
    function walk(down) {
      if (walking===down) return;
      walking=down;
      record.keys.push([n,down]);
      rt.receiveInput({type:down?'keydown':'keyup',code:'KeyW'});
    }
    if (save && n>4200) {
      if (n===record.save?.down+2) {
        record.save.up=n;
        rt.receiveInput({type:'keyup',code:'F5'});
      }
      if ([4205,4250,4350].includes(n) && (n===4205 || record.save)) {
        const sign=word(player+0x644);
        if (!record.door || id!==0x22282 || !sign || word(sign+12)!==0x1fd91 || cg<58 || mq!==82 ||
            word(player+0xb0) || !menus.includes(1004) ||
            menus.some(i=>[1001,1007,1008,1009,1011,1032].includes(i))) return;
        const sample=dungeonState(rt,n,{x,y,z,main,mq,cg,menus},false,false,true);
        if (sample.back!==0x1cb91 || Math.hypot(x-2812.34,y-7463.91,z+1184.023)>60) return;
        if (n===4205) {
          record.save={down:n,samples:[]};
          rt.receiveInput({type:'keydown',code:'F5'});
        }
        record.save.samples.push(sample);
      }
      return;
    }
    if (n===record.door?.down+2) {
      record.door.up=n;
      rt.receiveInput({type:'keyup',code:'Space'});
    }
    const live=!!cell && !menus.includes(1007) && menus.includes(1004);
    const refs=actors.map(ref=>live?cellReference(rt,ref):0);
    const dead=refs.map(p=>p?word(p+0xb0):null);
    const state={id,cg,mq,menus,dead,playerState:word(player+0xb0),kills:word(player+0x66c)};
    const label=JSON.stringify(state);
    if (last!==label) {
      const change={n,x,y,z,...state};
      if (cg===54 && refs[2]) change.emperor=[44,48,52].map(off=>rt.view.getFloat32(refs[2]+off,true));
      record.changes.push(change);
      last=label;
    }
    if (record.door) {
      const back=id===0x22282 && live?cellReference(rt,0x22812):0;
      if (n%10===0) record.trail.push({n,id,x,y,z,back:back && word(word(back+28)+12),
        escort:refs.slice(0,3).map(p=>p && word(p+12))});
      return;
    }
    const target=activationTarget(rt);
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,target:target && word(target+12),actors:refs.map(p=>p?
      [44,48,52].map(off=>Math.round(rt.view.getFloat32(p+off,true))):null)});
    if (n>=4150 || state.playerState || id!==0x22288 || !menus.includes(1004) ||
        menus.some(i=>[1001,1007,1008,1009,1011].includes(i))) return walk(false);
    if (n%3) return;
    let goal=path[record.reached.length+1];
    if (goal && Math.hypot(goal[1]-x,goal[2]-y)<54 && Math.abs(goal[3]-z)<78) {
      record.reached.push({n,node:goal[0],x,y,z});
      goal=path[record.reached.length+1];
    }
    // A load can change how long both skirmishes last. Let the guards
    // clear the lower hall before descending, then wait behind the bend.
    // Stage 52 calls the player to the emperor, even with enemies left.
    const node=record.reached.at(-1)?.node;
    if (cg<52 && ((node===135 && dead.slice(3,6).some(v=>v!==2)) ||
        (node===175 && dead.slice(6).some(v=>v!==2)))) return walk(false);
    if (!goal) {
      if (!enter || cg<54) return walk(false);
      const door=cellReference(rt,0x226a2);
      if (!door || word(word(door+28)+12)!==0x1cb91) throw Error('missing Sanctum door');
      const a=rt.view.getFloat32(door+44,true),b=rt.view.getFloat32(door+48,true);
      const range=Math.hypot(a-x,b-y);
      if (range<145 && target===door) {
        walk(false);
        record.door={down:n,id:word(door+12),x,y,z,range,cg,space:[]};
        rt.receiveInput({type:'keydown',code:'Space'});
        return;
      }
      goal=[null,a,b,0];
    }
    const angle=Math.atan2(goal[1]-x,goal[2]-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((0.15-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid Sanctum aim');
    if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
    walk(Math.abs(dx)<110 && (goal[0]!==null || Math.hypot(goal[1]-x,goal[2]-y)>65));
  }
  return {record,present,duration};
}
