// Optional input after the broken-wall quest update in ImperialDungeon01.
// Only act on MQ01's own quest notification. No menu calls or guest writes.
export function pitCombat(extraFrames=0) {
  const record={attacks:[],turns:[]};
  let payload,held,awaitingUpdate=false;
  function present(rt,n,{cg,mq,x,y,z,yaw,menus,cursor},party,extended=false) {
    const word=p=>rt.view.getUint32(p,true);
    const button=down=>rt.receiveInput({type:down?'mousedown':'mouseup',button:0});
    if (held && n>=held+4) {
      button(false);
      held=undefined;
    }
    if (record.ready && n===record.ready+2) rt.receiveInput({type:'keyup',code:'KeyF'});
    if (cg===29 && mq===24) awaitingUpdate=true;
    if (record.completed || (cg!==29 && !(extended && cg===30)) || mq!==28) return;
    if (!record.closed && menus.includes(1011)) {
      const root=word(word(0xabee6c)+40),menu=word(root+0x44);
      if (!root || word(menu)!==0xa28384 || word(menu+4)!==root || word(menu+32)!==1011) return;
      const callback=word(menu+0x28),arg=word(menu+0x34);
      // 0065682B and 0065682F push a null payload and callback when
      // the player already follows MQ01. The button still sets AE29DC.
      const active=word(word(0xad51d4)+0x5f4);
      const update=!callback && !arg && awaitingUpdate && active && word(active+12)===0x1e723;
      if (!update && (callback!==0x651db0 || !arg)) return;
      if (!record.opened) {
        record.opened=n;
        payload=arg;
        record.update=!!update;
      }
      if (word(menu+0x34)!==payload) return;
      const step=n-record.opened;
      if ((step===15 || step===17) && cursor) {
        record.cursor=cursor;
        rt.receiveInput({type:'mousemove',dx:320-cursor[0],dy:312-cursor[1]});
      }
      if (step===20 && record.cursor) {
        record.clicked=held=n;
        button(true);
      }
      return;
    }
    if (!record.clicked || menus.includes(1011) || !menus.includes(1004) || menus.includes(1009)) return;
    if (!record.closed) {
      record.closed=n;
      record.button=word(0xae29dc);
      record.payloadMatches=word(0xae29d8)===payload;
    }
    if (!record.payloadMatches || record.button!==1) return;
    const dt=n-record.closed;
    if (dt===8) {
      record.ready=n;
      rt.receiveInput({type:'keydown',code:'KeyF'});
    }
    if (dt<15 || dt%(extended?3:5)!==0 || n>(extended?1785+extraFrames:1545)) return;
    const targets=(party?.rats??[]).filter(Boolean).map(([rx,ry,rz])=>({
      delta:Math.atan2(rx-x,ry-y)-yaw,range:Math.hypot(rx-x,ry-y,rz-z)
    })).sort((a,b)=>a.range-b.range);
    if (!targets.length) return;
    const {range,delta}=targets[0];
    const dx=Math.round(Math.atan2(Math.sin(delta),Math.cos(delta))*500);
    if (dx) rt.receiveInput({type:'mousemove',dx,dy:0});
    record.turns.push([n,dx,Math.round(range)]);
    if (dt>=40 && Math.abs(dx)<140 && range<165 && n-(record.attacks.at(-1)??0)>=18) {
      record.attacks.push(n);
      held=n;
      button(true);
    }
  }
  return {record,present};
}
