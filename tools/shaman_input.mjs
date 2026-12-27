import {activationTarget} from './inventory_input.mjs';
import {takeBody} from './thief_input.mjs';
import {baseKey,cellReference,completedStages} from './player_items.mjs';

export function searchShaman(limit=1500) {
  const loot=takeBody(0x15985a,0x159859,0x159826,baseKey);
  const record={loot:loot.record,trail:[],changes:[],clicks:[],attacks:[],keys:[],polls:0};
  let walking=false,held,last,leg=0;
  function present(rt,n,{x,y,z,yaw,pitch,menus,cg,mq,cursor,main}) {
    const {view}=rt,word=p=>view.getUint32(p,true),f=p=>view.getFloat32(p,true);
    const send=e=>rt.receiveInput(e);
    const key=(code,down)=>send({type:down?'keydown':'keyup',code});
    const walk=down=>{
      if (walking===down) return;
      record.keys.push([n,down]);
      key('KeyW',walking=down);
    };
    const press=()=>{held=n;send({type:'mousedown',button:0});};
    if (held && n>=held+4) {held=0;send({type:'mouseup',button:0});}
    if (n===record.ready+2) key('KeyF',false);
    if (n===record.activate+2) key('Space',false);
    const player=word(0xad51d4),rat=cellReference(rt,0x37e40),body=cellReference(rt,0x15985a);
    if (!rat || word(word(rat+28)+12)!==0x2509b || !body || word(word(body+28)+12)!==0x159859)
      throw Error('missing corridor actors');
    const pos=p=>[44,48,52].map(o=>Math.round(f(p+o)));
    const dead=word(rat+0xb0),corpse=word(body+0xb0),target=activationTarget(rt);
    const state={menus,cg,mq,dead,corpse,kills:word(player+0x66c),stages:completedStages(rt,main)};
    const label=JSON.stringify(state);
    if (last!==label) {
      record.changes.push({n,...state});
      last=label;
    }
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,leg,target:target?word(target+12):0,rat:pos(rat),body:pos(body)});
    if (record.activate && menus.includes(1008)) record.container??=n;
    if (record.container) {
      loot.present(rt,n,menus,record.container);
      const item=loot.record.changes.at(-1);
      if (!loot.record.click || item.source!==0 || item.count!==loot.record.changes[0].count+1 ||
          !menus.includes(1004) || menus.some(id=>[1008,1009,1011].includes(id)) ||
          n>=limit-10 || record.door) return walk(false);
      record.leave??=n;
      const door=cellReference(rt,0x248b2);
      if (!door || word(word(door+28)+12)!==0x4e86f) throw Error('missing corridor door');
      const [dx,dy]=[f(door+44)-x,f(door+48)-y],range=Math.hypot(dx,dy);
      if (target===door && range<138) {
        record.door={n,ref:word(door+12),range,x,y,z};
        return walk(false);
      }
      if (n-record.leave<10 || (n-record.leave)%3) return;
      const diff=Math.atan2(dx,dy)-yaw;
      const turn=Math.round(Math.atan2(Math.sin(diff),Math.cos(diff))*500);
      send({type:'mousemove',dx:turn,dy:Math.round((0.04-pitch)*500)});
      return walk(Math.abs(turn)<110 && range>80);
    }
    if (menus.includes(1011)) {
      walk(false);
      const root=word(word(0xabee6c)+40),menu=word(root+0x44);
      if (!root || word(menu)!==0xa28384 || word(menu+4)!==root || word(menu+32)!==1011) return;
      const callback=word(menu+0x28),arg=word(menu+0x34),active=word(player+0x5f4);
      record.prompt??={n,callback,arg,active:active?word(active+12):0,cursor};
      if (record.closed || callback || arg || active!==main || mq!==52 || !cursor) return;
      const step=n-record.prompt.n,top=[298,312,326,340][Math.floor(step/40)];
      if (!top) return;
      if ([15,17].includes(step%40)) send({type:'mousemove',dx:320-cursor[0],dy:top-cursor[1]});
      if (step%40===20) {record.clicks.push([n,...cursor]);press();}
      return;
    }
    if (!record.clicks.length || !menus.includes(1004) || menus.includes(1009) || menus.includes(1008)) return walk(false);
    if (!record.closed) {
      record.closed=n;
      record.button=word(0xae29dc);
      record.payloadMatches=word(0xae29d8)===0;
    }
    if (!record.payloadMatches || record.button!==1 || n>=limit-15 || record.activate) return walk(false);
    const dt=n-record.closed;
    if (dt===8) {record.ready=n;key('KeyF',true);}
    if (dt<15 || dt%3) return;
    const [rx,ry,rz]=pos(rat),[bx,by,bz]=pos(body);
    const distance=Math.hypot(rx-x,ry-y,rz-z);
    const combat=dead===0 && distance<215;
    if (leg===0 && y<3080) leg++;
    if (leg===1 && x>1740) leg++;
    let [a,b,c]=leg===0?[1400-x,3020-y,0]:leg===1?[1820-x,2944-y,0]:[bx-x,by-y,bz-z];
    let tilt=0.08;
    if (combat) {
      a=rx-x;b=ry-y;tilt=0.37;
    } else if (leg===2) {
      const camera=word(word(0xad52dc)+0x280);
      if (!camera || word(camera)!==0xa3b528) throw Error('missing corridor camera');
      [a,b,c]=[0,4,8].map(i=>f(body+44+i)-f(camera+0x170+i));
      tilt=Math.atan2(-c-10,Math.hypot(a,b));
    }
    const angle=Math.atan2(a,b)-yaw;
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500),dy=Math.round((tilt-pitch)*500);
    if (!Number.isFinite(dx+dy+distance)) throw Error('invalid corridor aim');
    if (dx || dy) send({type:'mousemove',dx,dy});
    if (combat && Math.abs(dx)<140 && distance<155 && n-(record.attacks.at(-1)??0)>=18) {
      record.attacks.push(n);
      press();
    }
    if (!combat && corpse===2 && target===body && Math.hypot(bx-x,by-y)<145) {
      record.activate=n;
      record.aim={target:word(target+12),range:Math.hypot(bx-x,by-y),x,y,z};
      key('Space',true);
      return walk(false);
    }
    walk(Math.abs(dx)<110 && (combat?distance>100:leg<2 || Math.hypot(bx-x,by-y)>90));
  }
  return {present,record};
}
