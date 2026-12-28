import {activationTarget} from './inventory_input.mjs';
import {cellReference} from './player_items.mjs';

// ImperialDungeon01, east from Renault through the broken wall toward
// the dead thief. The door is locked. Do not force quest or lock changes.
const path=[[160,3200,40],[400,3200,50],[730,3200,58],[1050,3280,62],[1370,3440,58],[1386,3675,36]];
export function breachWalk(thief,shaman,limit=825) {
  const record={trail:[],reached:[],polls:0,aim:[]};
  let held=false;
  function present(rt,n,state) {
    const {x,y,z,yaw,pitch,menus,cg,mq}=state;
    if (n<=100) return;
    const word=p=>rt.view.getUint32(p,true);
    const target=activationTarget(rt);
    if (n%10===0 || !record.start) {
      const rat=cellReference(rt,0x37e40);
      record.trail.push({n,x,y,z,yaw,pitch,cg,mq,menus,target:target?word(target+12):0,
        rat:rat?[44,48,52].map(o=>Math.round(rt.view.getFloat32(rat+o,true))):null});
    }
    const key=down=>{
      if (held===down) return;
      rt.receiveInput({type:down?'keydown':'keyup',code:'KeyW'});
      held=down;
      if (down) record.down=n;
      else record.up=n;
    };
    if (record.activate && n===record.activate+2) rt.receiveInput({type:'keyup',code:'Space'});
    if (record.activate && menus.includes(1008)) record.container??=n;
    if (!shaman?.record.closed) thief?.present(rt,n,menus,record.container);
    if (shaman && (shaman.record.closed || (thief.record.click && n>thief.record.click+3 && !menus.includes(1008))))
      return shaman.present(rt,n,state);
    if (!menus.includes(1004) || menus.some(id=>[1008,1009,1011].includes(id)) || n>=limit) {
      key(false);
      return;
    }
    record.start??=n;
    let point=path[record.reached.length];
    if (point && Math.hypot(point[0]-x,point[1]-y)<=point[2]) {
      record.reached.push({n,x,y,z});
      point=path[record.reached.length];
    }
    if (!point) {
      key(false);
      if (record.activate || n-record.up<10 || (n-record.up)%5) return;
      const ref=cellReference(rt,0x26be1);
      if (!ref || word(word(ref+28)+12)!==0x27338 || word(ref+0xb0)!==2) return;
      const camera=word(word(0xad52dc)+0x280);
      if (!camera || word(camera)!==0xa3b528) throw Error('missing breach camera');
      const f=p=>rt.view.getFloat32(p,true);
      const [a,b,c]=[0,4,8].map(i=>f(ref+44+i)-f(camera+0x170+i));
      const angle=Math.atan2(a,b)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
      const dy=Math.round((Math.atan2(-c-10,Math.hypot(a,b))-pitch)*500);
      const range=Math.hypot(f(ref+44)-x,f(ref+48)-y);
      if (!Number.isFinite(dx+dy+range)) throw Error('invalid thief target');
      record.aim.push([n,Math.round(range),dx,dy,target?word(target+12):0]);
      if (target===ref && range<145) {
        record.activate=n;
        rt.receiveInput({type:'keydown',code:'Space'});
      } else if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
      return;
    }
    const dt=n-record.start;
    if (dt%3===0) {
      const delta=Math.atan2(point[0]-x,point[1]-y)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(delta),Math.cos(delta))*500);
      const dy=Math.round((0.05-pitch)*500);
      if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
    }
    if (dt>=6) key(true);
  }
  return {record,present,shaman,observe(){if (shaman?.record.closed) shaman.record.polls++; else record.polls++;}};
}
