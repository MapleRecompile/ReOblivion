import {activationTarget} from './inventory_input.mjs';
import {cellReference,completedStages,pitActors} from './player_items.mjs';

// Search around the fallen actor's origin in camera-relative world units.
// Each look gets five frames for the game's own activation ray to settle.
const looks=[[0,0],[0,22],[0,-18],[18,0],[-18,0],[0,42],[0,-35],
  [22,22],[-22,22],[22,-22],[-22,-22],[40,0],[-40,0],[0,0]];

// ImperialDungeon01, PGRD 0x150c6. A straight approach between the two
// slopes (73 and 76) can hit IDCstmPitWall02. Walk around the south end.
const pitBend=[[73,1,2960,-772],[72,3,2892,-738],[66,3,2795,-704],[67,-76,2692,-704],
  [68,-170,2697,-704],[69,-254,2804,-704],[76,-251,2907,-754]];

export function pitLoot(extraFrames=0) {
  const record={changes:[],aim:[],clicks:[]};
  let last,held,motion,recovery,bend;
  function present(rt,n,{cg,mq,main,x,y,z,yaw,pitch,menus,cursor},combat) {
    const {view}=rt,word=p=>view.getUint32(p,true),f=p=>view.getFloat32(p,true);
    const key=(code,down)=>rt.receiveInput({type:down?'keydown':'keyup',code});
    const move=code=>{
      if (motion===code) return;
      if (motion) key(motion,false);
      motion=code;
      if (motion) key(motion,true);
    };
    const walk=down=>move(down?'KeyW':undefined);
    if (held && n>=held+4) {
      rt.receiveInput({type:'mouseup',button:0});
      held=undefined;
    }
    if (record.activate && n===record.activate+2) key('Space',false);
    if (![29,30].includes(cg) || mq<24) return walk(false);
    const state={...pitActors(rt),stages:completedStages(rt,main),menus};
    const label=JSON.stringify(state);
    if (last!==label) {
      record.changes.push({n,...state});
      last=label;
    }
    const before=record.changes[0];
    if (combat.closed && !combat.completed && state.states.some(v=>v===0)) {
      // A ragdoll may be closer than the surviving rat.
      return [0x37e42,0x37e41].map((id,i)=>{
        if (state.states[i]!==0) return null;
        const p=cellReference(rt,id);
        return [44,48,52].map(off=>f(p+off));
      });
    }
    if (!combat.closed || !state.stages.includes(15) || state.deadCount-before.deadCount!==2 ||
        !state.states.every(v=>v===1 || v===2)) {
      move();
      return [];
    }
    combat.completed??=n;
    if (menus.includes(1011)) {
      walk(false);
      const root=word(word(0xabee6c)+40),menu=word(root+0x44);
      if (record.closed || !root || word(menu)!==0xa28384 || word(menu+4)!==root || word(menu+32)!==1011) return;
      const callback=word(menu+0x28),arg=word(menu+0x34);
      record.prompt??={n,callback,arg};
      if (callback || arg || word(word(0xad51d4)+0x5f4)!==main || mq!==28) return;
      const step=n-record.prompt.n;
      const top=[312,326,340,298][Math.floor(step/40)];
      if (!top || !cursor) return;
      if ([15,17].includes(step%40)) rt.receiveInput({type:'mousemove',dx:320-cursor[0],dy:top-cursor[1]});
      if (step%40===20) {
        record.clicks.push([n,...cursor]);
        held=n;
        rt.receiveInput({type:'mousedown',button:0});
      }
      return;
    }
    if (!record.clicks.length || !menus.includes(1004) || menus.includes(1009) ||
        menus.includes(1008) || state.stages.includes(18)) return walk(false);
    if (!record.closed) {
      record.closed=n;
      record.button=word(0xae29dc);
      record.payloadMatches=word(0xae29d8)===0;
    }
    if (!record.payloadMatches || record.button!==1 || n>1790+extraFrames) return walk(false);
    if (record.activate) {
      // The reticle can leave Renault as forward motion decelerates between
      // the last Present and the Space poll. Reacquire only in the idle HUD,
      // with neither the container nor the search stage observed.
      if (!extraFrames || n<record.activate+30 || (record.missed?.length??0)>=3 ||
          menus.includes(1001) || menus.includes(1007) || mq!==28 ||
          record.changes.some(row=>row.stages.includes(18) || row.menus.includes(1008))) return walk(false);
      const manager=word(0xae14f0);
      if (!manager || rt.guest[manager+8]!==1 || word(manager+0xe0)) return walk(false);
      (record.missed??=[]).push(record.activate);
      delete record.activate;
    }
    const ref=cellReference(rt,0x32a15);
    if (!ref || word(word(ref+28)+12)!==0x2349f || word(ref+0xb0)!==2) return walk(false);
    const range=Math.hypot(f(ref+44)-x,f(ref+48)-y);
    const target=activationTarget(rt);
    if (target===ref && range<145) {
      walk(false);
      record.activate=n;
      record.target=word(target+12);
      key('Space',true);
      return;
    }
    if (motion==='KeyS' && range>=76) move();
    if ((n-record.closed)%5) return;
    const camera=word(word(0xad52dc)+0x280);
    if (!camera || word(camera)!==0xa3b528) throw Error('missing pit camera');
    const id=target?word(target+12):0;
    if (extraFrames && !record.bend && range>=145 && id===0x3c26f && motion==='KeyW' &&
        record.aim.length>=5 && record.aim.slice(-5).every(([at,r,dx,,seen],i)=>
          at===n-25+i*5 && seen===id && Math.abs(r-range)<4 && Math.abs(dx)<100)) {
      const near=([,u,v,w],xx,yy,zz)=>Math.hypot(u-xx,v-yy,w-zz)<105;
      const path=x> -128?pitBend:[...pitBend].reverse();
      if (near(path[0],x,y,z) && near(path.at(-1),f(ref+44),f(ref+48),f(ref+52))) {
        bend=path.slice(1);
        record.bend={n,wall:id,steps:[]};
        recovery=undefined;
      }
    }
    if (bend?.length) {
      const [node,u,v,w]=bend[0];
      if (Math.hypot(u-x,v-y)<36 && Math.abs(w-z)<60) {
        record.bend.steps.push({node,n,x,y,z});
        bend.shift();
      }
      if (bend.length) {
        const angle=Math.atan2(bend[0][1]-x,bend[0][2]-y)-yaw;
        const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
        const dy=Math.round((0.1-pitch)*500);
        if (!Number.isFinite(dx+dy)) throw Error('invalid pit bend');
        if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
        return walk(Math.abs(dx)<100);
      }
    }
    const [a,b,c]=[0,4,8].map(i=>f(ref+44+i)-f(camera+0x170+i));
    // A rat can cover the captain at point-blank range. Preserve the normal
    // approach first, then back up and inspect several angles. Only Space on
    // the exact reference above can end this search.
    const prior=record.aim.at(-2);
    if (!recovery && prior && range<145 && (range<=100 || Math.abs(prior[1]-range)<4)) {
      recovery={back:range<60?4:0,step:0,pass:0};
      record.recovery=n;
    }
    let side=0,forward=0,code;
    if (recovery) {
      if (range>118) {
        recovery.step=0;
        code='KeyW';
      } else if (recovery.back && range<76) {
        recovery.back--;
        code='KeyS';
      } else {
        recovery.back=0;
        const step=recovery.step++;
        if (step<looks.length) [side,forward]=looks[step];
        else {
          // Shift the line of sight. Reverse on later passes in case one
          // direction is blocked by rubble.
          code=recovery.pass%3===2?'KeyD':'KeyA';
          if (step===looks.length+2) {recovery.step=0;recovery.pass++;}
        }
      }
    }
    const bearing=Math.atan2(a,b);
    const distance=Math.max(1,Math.hypot(a,b)+forward);
    const angle=bearing+Math.atan2(side,distance)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
    const dy=Math.round((Math.atan2(-c-15,Math.hypot(distance,side))-pitch)*500);
    if (!Number.isFinite(dx+dy+range)) throw Error('invalid pit direction');
    record.aim.push([n,Math.round(range),dx,dy,id]);
    if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
    if (recovery) move(code==='KeyW' && Math.abs(dx)>=100?undefined:code);
    else walk(range>100 && Math.abs(dx)<100);
  }
  return {record,present};
}
