import {dungeonState} from './dungeon_input.mjs';
import {cellReference,completedStages} from './player_items.mjs';
import {healthPrompt} from './health_prompt.mjs';

// 004EB1C0 -> 004CDA20 -> 0041D430 resolves ExtraScript 0x12.
// 004F0210 reads locals from the event list, by index (not list position).
// All five scripts declare "triggered" at SLSD index 1 in the locked ESM.
export function scriptState({view,guest},p,expected,triggerIndex=1) {
  const word=a=>view.getUint32(a,true);
  let count=0;
  for (let q=word(p+0x48);q;q=word(q+8)) {
    if (++count>256) throw Error('invalid trap extra list');
    if (guest[q+4]!==0x12) continue;
    const events=word(q+16),script=events && word(events);
    if (!script || word(script+12)!==expected) throw Error('wrong trap script');
    let damage=null,triggered=null;
    for (let node=word(events+12);node;node=word(node+4)) {
      if (++count>512) throw Error('invalid trap local list');
      const item=word(node);
      if (!item) continue;
      const index=word(item);
      if (index===triggerIndex) triggered=view.getFloat64(item+8,true);
      if (index===2 && expected===0x51ac4) damage=view.getFloat64(item+8,true);
    }
    if (!Number.isInteger(triggered) || triggered<0 || triggered>3) throw Error('invalid trap stage');
    return expected===0x51ac4?[triggered,damage]:triggered;
  }
  return null;
}

export function trapState(rt,{x,y,z}) {
  const word=p=>rt.view.getUint32(p,true),read=p=>rt.view.getFloat32(p,true);
  function ref(id,base) {
    const p=cellReference(rt,id);
    if (!p || word(word(p+28)+12)!==base) throw Error('missing tripwire reference '+id.toString(16));
    return p;
  }
  const actors=[[0x3b526,0x3b525],[0x3b513,0x3b512]].map(([id,base])=>{
    const p=ref(id,base),pos=[44,48,52].map(i=>read(p+i));
    return {id,pos,range:Math.hypot(pos[0]-x,pos[1]-y,pos[2]-z),dead:word(p+0xb0)};
  });
  const wire=ref(0x51ac9,0xcd4cc);
  const objects=[ref(0x51acd,0x51ace),wire,...[0x51acb,0x51acc,0x51aca].map(i=>ref(i,0x51abf))];
  return {actors,wire:word(wire+8),
    scripts:objects.map((p,i)=>scriptState(rt,p,i===0?0x51acf:i===1?0x3f279:0x51ac4))};
}

export function tripwireWalk(path,save=false,live=false) {
  if (save && live) throw Error('live tripwire cannot save');
  if (path.length!==31 || path[0][0]!==19 || path.at(-1)[0]!==11 ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite))) throw Error('wrong tripwire path');
  let duration=save?4650:4500;
  const record={polls:0,casts:[],castPolls:0,keys:[],changes:[],attacks:[],reached:[],trail:[],clicks:[]};
  let walking=false,last,index,castAt=-Infinity;
  function present(rt,n,{x,y,z,yaw,pitch,main,cg,mq,menus,cursor},approach) {
    const word=p=>rt.view.getUint32(p,true);
    const player=word(0xad51d4),cell=word(player+0x40),id=cell && word(cell+12);
    const send=e=>rt.receiveInput(e);
    function walk(down) {
      if (walking===down) return;
      record.keys.push([n,down]);
      walking=down;
      send({type:down?'keydown':'keyup',code:'KeyW'});
    }
    if (n===record.casts.at(-1)?.n+3) send({type:'keyup',code:'KeyC'});
    if (n===record.save?.down+2) {
      record.save.up=n;
      send({type:'keyup',code:'F5'});
    }
    if (n===record.attacks.at(-1)?.n+4 || n===record.clicks.at(-1)?.[0]+4) send({type:'mouseup',button:0});
    if (id!==0x380bd || menus.includes(1007)) return walk(false);
    if (!approach.eye.closed) throw Error('missing sneak tutorial');
    index??=approach.reached.length+1;
    const {actors,wire,scripts}=trapState(rt,{x,y,z});
    const state={id,menus,cg,mq,stages:completedStages(rt,main),playerState:word(player+0xb0),
      kills:word(player+0x66c),dead:actors.map(a=>a.dead),wire,scripts};
    const label=JSON.stringify(state);
    if (label!==last) {
      last=label;
      record.changes.push({n,x,y,z,...state});
    }
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,actors:actors.map(a=>a.pos)});
    if (save && n>4500) {
      if ([4505,4550,4650].includes(n) && !state.playerState && menus.includes(1004) &&
          !menus.some(i=>[1001,1008,1009,1011].includes(i)) && record.reached.at(-1)?.node===11) {
        const sample=dungeonState(rt,n,{x,y,z,main,mq,cg,menus},true);
        if (n===4505) {
          record.save={down:n,samples:[]};
          send({type:'keydown',code:'F5'});
        }
        record.save?.samples.push({...sample,dead:state.dead,wire:state.wire,scripts:state.scripts});
      }
      return;
    }
    // Late combat can leave the last bend unfinished. Extend only this
    // leg, once, and still leave 40 frames for key release and settling.
    if (live && n===4460 && record.reached.at(-1)?.node!==11 && !state.playerState)
      duration=record.liveEnd=5000;
    if (n>=(record.liveEnd??4500)-40 || state.playerState || !menus.includes(1004) ||
        menus.some(i=>[1001,1008,1009].includes(i))) return walk(false);
    // MQ01's highest stage remains 82 when the optional low-health tutorial
    // is first earned later. Require a new completion on the popup frame.
    const previous=record.changes.at(-2);
    if (menus.includes(1011) && state.stages.includes(72) && previous && !previous.stages.includes(72))
      record.warning??=n;
    if (healthPrompt(rt,n,record,state,{main,cursor,duration,walk,lateHealth:!!record.warning}) || n%3) return;
    const foe=actors.filter(a=>!a.dead && a.range<166 && Math.abs(a.pos[2]-z)<90)
      .sort((a,b)=>a.range-b.range)[0];
    let goal=path[index];
    if (!foe && goal && Math.hypot(goal[1]-x,goal[2]-y)<=55 && Math.abs(goal[3]-z)<100) {
      record.reached.push({n,x,y,z,node:goal[0]});
      goal=path[++index];
    }
    if (scripts[0] && !record.trigger) record.trigger=n;
    if (!foe && record.trigger && x<350 && n-record.trigger<220) {
      walk(false);
      const runner=actors[1];
      if (runner.dead || runner.range>700 || runner.range<175) return;
      const [a,b,c]=runner.pos;
      const angle=Math.atan2(a-x,b-y)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
      const dy=Math.round((Math.atan2(z+32-c,Math.hypot(a-x,b-y))-pitch)*500);
      if (dx || dy) send({type:'mousemove',dx,dy});
      // The second cast reuses the same guest buffer. Give the first
      // 142,450-frame effect its full playing time, including on fast runs.
      if (Math.abs(dx)<40 && Math.abs(dy)<45 && n-(record.casts.at(-1)?.n??0)>=65 &&
          performance.now()-castAt>=3350) {
        castAt=performance.now();
        record.casts.push({n,range:runner.range});
        send({type:'keydown',code:'KeyC'});
      }
      return;
    }
    if (!foe && !goal) return walk(false);
    const [a,b]=foe?foe.pos:goal.slice(1);
    const angle=Math.atan2(a-x,b-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round(((foe?0.18:0.1)-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid tripwire aim');
    if (dx || dy) send({type:'mousemove',dx,dy});
    walk(Math.abs(dx)<115 && (!foe || foe.range>104));
    if (foe && foe.range<154 && Math.abs(dx)<110 && n-(record.attacks.at(-1)?.n??0)>=18) {
      record.attacks.push({n,id:foe.id,range:foe.range});
      send({type:'mousedown',button:0});
    }
  }
  return {present,record,get duration(){return duration;}};
}
