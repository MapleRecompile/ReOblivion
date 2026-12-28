import {cellReference,completedStages} from './player_items.mjs';
import {activationTarget} from './inventory_input.mjs';

export function magicWalk(extended=false) {
  const record={changes:[],keys:[],trail:[],polls:0,casts:[],castPolls:0,attacks:[]};
  if (extended) record.limit=1250;
  const limit=record.limit??650;
  let walking=false,last;
  function present(rt,n,{x,y,z,yaw,pitch,main,cg,mq,menus}) {
    const {view}=rt,word=p=>view.getUint32(p,true),f=p=>view.getFloat32(p,true);
    const player=word(0xad51d4);
    const key=(code,down)=>rt.receiveInput({type:down?'keydown':'keyup',code});
    const walk=down=>{
      if (walking===down) return;
      record.keys.push([n,down]);
      key('KeyW',walking=down);
    };
    if (n===record.casts.at(-1)+3) key('KeyC',false);
    if (n===record.attacks.at(-1)+4) rt.receiveInput({type:'mouseup',button:0});
    if (word(word(player+0x40)+12)!==0x22ff6 || menus.includes(1007)) return walk(false);
    const rat=cellReference(rt,0x38819);
    if (!rat || word(word(rat+28)+12)!==0xcd335) throw Error('missing magic tutorial rat');
    const pos=[44,48,52].map(i=>f(rat+i));
    const state={cg,mq,menus,dead:word(rat+0xb0),kills:word(player+0x66c),stages:completedStages(rt,main)};
    const label=JSON.stringify(state);
    if (label!==last) {
      record.changes.push({n,...state});
      last=label;
    }
    if (n>limit) return;
    const target=activationTarget(rt);
    if (n%10===0) record.trail.push({n,x,y,z,yaw,pitch,rat:pos,target:target?word(target+12):0});
    if (n<110 || n>=limit-25 || state.dead || !menus.includes(1004) ||
        menus.some(id=>[1001,1008,1009,1011].includes(id))) return walk(false);
    if (n%3) return;
    const distance=Math.hypot(pos[0]-x,pos[1]-y,pos[2]-z);
    const camera=word(word(0xad52dc)+0x280);
    if (!camera || word(camera)!==0xa3b528) throw Error('missing spell camera');
    const [a,b,c]=pos.map((v,i)=>v-f(camera+0x170+4*i));
    const angle=Math.atan2(a,b)-yaw,tilt=Math.atan2(-c-24,Math.hypot(a,b));
    const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500),dy=Math.round((tilt-pitch)*500);
    if (!Number.isFinite(dx+dy+distance)) throw Error('invalid spell aim');
    if (dx || dy) rt.receiveInput({type:'mousemove',dx,dy});
    const melee=n>=record.casts[0]+46;
    walk(Math.abs(dx)<110 && distance>(melee?105:560) && x<(extended?1350:1180));
    if (melee && distance<155 && Math.abs(dx)<100 && n-(record.attacks.at(-1)??0)>=18) {
      record.attacks.push(n);
      rt.receiveInput({type:'mousedown',button:0});
    }
    if (distance<760 && Math.abs(dx)<42 && Math.abs(dy)<45 && !record.casts.length) {
      record.casts.push(n);
      key('KeyC',true);
    }
  }
  return {present,record};
}
