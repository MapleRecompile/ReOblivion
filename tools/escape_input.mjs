import {dungeonState} from './dungeon_input.mjs';
import {activationTarget,trait} from './inventory_input.mjs';
import {tileCenter} from './dialogue_input.mjs';
import {acquiredItem,cellReference,completedStages,doorOpenBit} from './player_items.mjs';

// The passive rat on the final walkway is deliberately excluded.
const foes=[0x666a7,0x66a04,0x66a03,0x66a02];

function exitMessage(rt,n,record,leave,extent) {
  const word=p=>rt.view.getUint32(p,true);
  const root=word(word(0xabee6c)),menu=word(root+0x44);
  if (!root || word(menu)!==0xa2952c || word(menu+4)!==root || word(menu+32)!==1001) return;
  const manager=word(0xae14f0),buttons=[];
  for (let i=4;i<=13;i++) {
    const tile=word(menu+36+4*i);
    if (tile && trait(rt.view,tile,0xfa1)===2 && trait(rt.view,tile,0xfc9)===2)
      buttons.push({i,center:tileCenter(rt.view,tile,{extent}),hover:word(manager+0x98)===tile,focus:trait(rt.view,tile,0xfdd)});
  }
  record.message={n,buttons,callback:word(menu+0x5c),cursor:[44,52].map(i=>rt.view.getFloat32(manager+i,true))};
  if (!leave || record.message.callback!==0x4f6a10 || buttons.map(b=>b.i).join()!=='4,5,6,7') return;
  const button=buttons[3],tile=word(menu+0x40);
  if (trait(rt.view,tile,0xfa8)!==7) return;
  if (button.hover && button.focus===1) {
    record.click=n;
    rt.receiveInput({type:'mousedown',button:0});
  } else {
    const [cx,cy]=record.message.cursor,[a,b]=button.center;
    if (cx>=0 && cx<=extent.width && cy>=0 && cy<=extent.height)
      rt.receiveInput({type:'mousemove',dx:Math.round(a-cx),dy:Math.round(b-cy)});
  }
}

export function escapeWalk(path,leave=false,save=false,sceneReady=()=>true,fromExterior=false,crossing,extent={width:640,height:480}) {
  if (!fromExterior && (path.length!==61 || path[0][0]!==129 || path[43][0]!==35 || path.at(-1)[0]!==0 ||
      !path.every(row=>row.length===4 && row.every(Number.isFinite)))) throw Error('invalid sewer grid');
  const duration=6500;
  const record={changes:[],keys:[],reached:[],attacks:[],trail:[],polls:0};
  let walking=false,last,ready;
  function present(rt,n,{x,y,z,yaw,pitch,cg,mq,menus,main}) {
    const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4),cell=word(player+0x40);
    const id=cell && word(cell+12),live=id===0x272f2 && menus.includes(1004) && !menus.includes(1007);
    const send=e=>rt.receiveInput(e);
    function walk(down) {
      if (walking===down) return;
      walking=down;
      record.keys.push([n,down]);
      send({type:down?'keydown':'keyup',code:'KeyW'});
    }
    if (n===record.save?.down+2) {
      record.save.up=n;
      send({type:'keyup',code:'F5'});
    }
    const action=record.exit??record.door;
    if (n===action?.down+2) {
      action.up=n;
      send({type:'keyup',code:'Space'});
    }
    if (n===record.attacks.at(-1)?.n+4) send({type:'mouseup',button:0});
    const pos=p=>[44,48,52].map(i=>rt.view.getFloat32(p+i,true));
    const actors=live?foes.map(ref=>{
      const p=cellReference(rt,ref);
      if (!p) return null;
      const [a,b,c]=pos(p);
      return {ref,p,a,b,c,dead:word(p+0xb0),range:Math.hypot(a-x,b-y,c-z)};
    }):[];
    const door=live && cellReference(rt,0x66686),passive=live && cellReference(rt,0x666da);
    const state={id,cg,mq,menus,playerState:word(player+0xb0),kills:word(player+0x66c),
      dead:actors.map(a=>a?.dead),passive:passive?word(passive+0xb0):null,open:!!door && doorOpenBit(rt,door),
      amulet:acquiredItem(rt,0x250a0),stages:completedStages(rt,main)};
    if (crossing && record.exterior?.rest) {
      record.crossing=crossing.record;
      return crossing.present(rt,n,{...state,x,y,z,pitch,yaw},record.exterior.end);
    }
    const label=JSON.stringify(state);
    if (label!==last) {
      record.changes.push({n,x,y,z,...state});
      last=label;
    }
    const target=live?activationTarget(rt):0;
    if (n%10===0) record.trail.push({n,id,x,y,z,yaw,pitch,target:target && word(target+12),
      actors:actors.map(r=>r && [r.a,r.b,r.c].map(Math.round))});
    if (save && record.save && [50,150].includes(n-record.save.down))
      record.save.samples.push(dungeonState(rt,n,{x,y,z,main,mq,cg,menus},false,false,false,true));
    if (n===record.click+3) send({type:'mouseup',button:0});
    if (record.click && !menus.includes(1001)) record.result??={n,button:rt.guest[0xab5904]};
    if (live && record.exit && !record.click && menus.includes(1001) && n>record.exit.down+15 && n%5===0)
      exitMessage(rt,n,record,leave && cg===88 && mq===84 && state.amulet.count===1,extent);
    if (fromExterior || leave && record.result) {
      const stage=fromExterior?mq===100 && state.stages.includes(90) && state.stages.includes(100):mq===88;
      const outside=id===0x5e3d && stage && state.stages.includes(88) && state.amulet.count===1 &&
        !state.playerState && menus.includes(1004) && !menus.some(i=>[1001,1007,1008,1009,1011].includes(i));
      if (fromExterior && !outside && n===0) throw Error('wrong exterior checkpoint '+JSON.stringify({state,notice:record.notice}));
      if (!outside) {
        ready=undefined;
        if (record.exterior) record.exterior.interrupted=true;
        return walk(false);
      }
      record.hud??=n;
      if (ready===undefined && sceneReady(n)) ready=n;
      if (n===ready+8 && !record.exterior && n+44<duration) {
        record.exterior={down:n,before:[x,y,z],yaw,polls:[],end:n+44};
        walk(true);
      }
      const step=record.exterior;
      if (step && n===step.down+24) {
        step.up=n;
        step.after=[x,y,z];
        walk(false);
      }
      if (step && n===step.end) step.rest=[x,y,z];
      return;
    }
    if (!live || state.playerState || record.exit || n>=duration-50 ||
        menus.some(i=>[1001,1008,1009,1011].includes(i))) return walk(false);
    if (n%3) return;
    const foe=actors.filter(r=>r && !r.dead && r.range<205 && Math.abs(r.c-z)<96)
      .sort((a,b)=>a.range-b.range)[0];
    let goal=path[record.reached.length];
    if (!foe && goal && Math.hypot(goal[1]-x,goal[2]-y)<46 && Math.abs(goal[3]-z)<94) {
      record.reached.push({n,node:goal[0],x,y,z});
      goal=path[record.reached.length];
    }
    let a,b,tilt=0.12,move=true;
    if (foe) {
      ({a,b}=foe);
      tilt=foes.indexOf(foe.ref)<2?0.49:0.23;
      move=foe.range>100;
    } else if ((z>6830 && y>1420 && x<600 && !state.open) || x>3600) {
      const exit=x>3600;
      const ref=exit?cellReference(rt,0x4bed7):door;
      if (!ref || !exit && record.door) return walk(false);
      [a,b]=pos(ref);
      const range=Math.hypot(a-x,b-y);
      if (range<140 && target===ref) {
        walk(false);
        if (exit && save) {
          if (!record.save) {
            if (cg!==88 || mq!==84 || !record.door || !state.open || n>duration-450) return;
            const sample=dungeonState(rt,n,{x,y,z,main,mq,cg,menus},false,false,false,true);
            record.save={down:n,samples:[sample]};
            send({type:'keydown',code:'F5'});
          }
          if (n<record.save.down+165) return;
        }
        record[exit?'exit':'door']={down:n,id:word(ref+12),x,y,z,range,space:[]};
        send({type:'keydown',code:'Space'});
        return;
      }
      move=range>75;
    } else if (goal) [,a,b]=goal;
    else return walk(false);
    const angle=Math.atan2(a-x,b-y)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((tilt-pitch)*500);
    if (!Number.isFinite(dx+dy)) throw Error('invalid sewer steering');
    if (dx || dy) send({type:'mousemove',dx,dy});
    walk(move && Math.abs(dx)<110);
    if (foe && foe.range<154 && Math.abs(dx)<105 && n-(record.attacks.at(-1)?.n??0)>=18) {
      record.attacks.push({n,id:foe.ref,range:foe.range,target:target && word(target+12)});
      send({type:'mousedown',button:0});
    }
  }
  const noticeMotion=[];
  function resumeNotice(rt,{frame,menus},cursor) {
    const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4);
    if (frame===record.notice?.click+2) rt.receiveInput({type:'mouseup',button:0});
    if (!menus.includes(1011)) {
      if (record.notice && !record.notice.closed) {
        if (!record.notice.click || word(0xae29dc)!==1 || word(0xae29d8)) throw Error('unexpected exterior reply');
        record.notice.closed=frame;
      }
      if (!record.notice && frame>300) throw Error('missing MQ02 notice');
      return !record.notice || frame<record.notice.click+3;
    }
    const root=word(word(0xabee6c)+40),menu=word(root+0x44);
    const active=word(player+0x5f4),cell=word(player+64);
    if (!root || word(menu)!==0xa28384 || word(menu+4)!==root || word(menu+32)!==1011 ||
        word(menu+40) || word(menu+52) || !active || word(active+12)!==0x1e724 || rt.guest[active+0x5c]!==20 ||
        !cell || word(cell+12)!==0x5e3d || !menus.includes(1004) || record.notice?.closed)
      throw Error('unexpected exterior notification '+JSON.stringify({frame,menus,active:active && word(active+12)}));
    const note=record.notice??={opened:frame,active:word(active+12),stage:rt.guest[active+0x5c],clicks:[]};
    const dt=frame-note.opened;
    const x=extent.width/2,y=dt<120?Math.round(extent.height*326/480):0;
    if (extent.width!==640) {
      const manager=word(0xae14f0);
      cursor=[44,52].map(i=>rt.view.getFloat32(manager+i,true));
    }
    if (!y) throw Error('exterior notification still open '+JSON.stringify({note,cursor,menus}));
    if (cursor && [15,17].includes(dt%40)) {
      noticeMotion.push(frame);
      rt.receiveInput({type:'mousemove',dx:Math.round(x-cursor[0]),dy:Math.round(y-cursor[1])});
    }
    if (cursor && dt%40===20 && Math.hypot(cursor[0]-x,cursor[1]-y)<3) {
      note.clicks.push([frame,...cursor]);
      note.click=frame;
      rt.receiveInput({type:'mousedown',button:0});
    }
    return true;
  }
  return {record,present,duration,fromExterior,resumeNotice,noticeMotion,
    get end(){return crossing?crossing.record.end??duration:record.exterior?.end;}};
}
