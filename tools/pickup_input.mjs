import {activationTarget} from './inventory_input.mjs';
import {cellReference,playerItemCount} from './player_items.mjs';

// LowerCupTan01 in ImperialDungeon01. Aim from the actual camera, using
// only mouse events. Re-evaluate as the first-person model settles.
export function pickupRoute({form=0x1f1dc}={}) {
  const reference=0x1fc19,end=136;
  const keys=[],states=[],moves=[],checkpoints=[72,106];
  let elapsed=0,cup,item;
  function observe({view,guest},r) {
    if (elapsed<72 || !r.handled || r.eax!==0 || !r.symbol?.endsWith('.GetDeviceState') ||
        view.getUint32(r.esp+8,true)!==256) return;
    if (guest[view.getUint32(r.esp+12,true)+57]&128) keys.push(elapsed);
  }
  function present(rt,n,{yaw,pitch}) {
    if (n<72) return;
    elapsed=n;
    const word=p=>rt.view.getUint32(p,true);
    if (n===72) {
      cup=cellReference(rt,reference);
      item=cup && word(cup+0x1c);
      if (!item || word(item+12)!==form || word(word(cup+0x40)+12)!==0x1fbb9)
        throw Error('missing prison cup, expected '+form.toString(16)+' got '+(item?word(item+12).toString(16):'none'));
    }
    if ([75,80,86,92,98].includes(n)) {
      const cam=word(word(0xad52dc)+0x280);
      if (!cam || word(cam)!==0xa3b528) throw Error('missing world camera');
      const f=p=>rt.view.getFloat32(p,true);
      const [x,y,z]=[0,4,8].map(i=>f(cup+0x2c+i)-f(cam+0x170+i));
      const angle=Math.atan2(x,y)-yaw;
      const dx=Math.round(Math.atan2(Math.sin(angle),Math.cos(angle))*500);
      const dy=Math.round((Math.atan2(-z,Math.hypot(x,y))-pitch)*500);
      if (!Number.isFinite(dx+dy)) throw Error('invalid pickup direction');
      if (dx || dy) {
        moves.push([n,dx,dy]);
        rt.receiveInput({type:'mousemove',dx,dy});
      }
    }
    if (checkpoints.includes(n) || n===end) {
      const target=activationTarget(rt);
      const current=cellReference(rt,reference);
      const state={n,selected:target?word(target+12):0,count:playerItemCount(rt,item),
        model:!!(current && word(current+0x3c)),flags:current?word(current+8):null};
      states.push(state);
      if (n===106) {
        if (current!==cup || target!==cup || !state.model)
          throw Error('cup not targeted '+JSON.stringify({moves,state}));
        rt.receiveInput({type:'keydown',code:'Space'});
      }
    }
    if (n===108) rt.receiveInput({type:'keyup',code:'Space'});
  }
  function summary() {
    const [before,aim,after]=states;
    if (keys.join()!=='106,107' || !moves.length || states.length!==3 ||
        !before.model || aim.selected!==reference || before.count!==aim.count ||
        after.model || after.selected===reference || after.count!==before.count+1)
      throw Error('pickup did not transfer the cup '+JSON.stringify({keys,states}));
    return {reference,form,moves,keys,states};
  }
  return {name:'pickup',end,checkpoints,keys,states,observe,present,summary};
}
