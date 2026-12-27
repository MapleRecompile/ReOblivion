// Only stage 72 (low health) and explicitly enabled tutorials.
// The owning input loop releases any mouse press even if the cell unloads.
export function healthPrompt(rt,n,record,state,{main,cursor,duration,walk,hotkeys=false,sneak=false,lateHealth=false,resourceStage,classTutorial=false}) {
  const word=p=>rt.view.getUint32(p,true),player=word(0xad51d4);
  const {menus,cg,mq}=state;
  const send=e=>rt.receiveInput(e);
  if (menus.includes(1011)) {
    walk(false);
    const root=word(word(0xabee6c)+40),menu=word(root+0x44);
    if (!root || word(menu)!==0xa28384 || word(menu+4)!==root || word(menu+32)!==1011) return true;
    const active=word(player+0x5f4),callback=word(menu+0x28),arg=word(menu+0x34);
    record.prompt??={n,cursor,callback,arg,active:active?word(active+12):0,stages:state.stages};
    // The active quest can be cleared when the class tutorial opens.
    const allowed=classTutorial
      ? cg===87 && mq===84 && menus.includes(1030) && main && word(main+12)===0x1e723 && (!active || active===main)
      : active===main && (cg===30 || cg===68 && resourceStage===36) &&
        (mq===72 || hotkeys && mq===76 || sneak && (mq===80 || mq===82) ||
         lateHealth && mq===82 && state.stages.includes(72) ||
         mq===82 && [36,72,73,74].includes(resourceStage) && state.stages.includes(resourceStage));
    if (record.closed || callback || arg || !main || !allowed ||
        !state.stages.includes(mq) || !cursor || state.playerState || n>=duration-40 ||
        menus.some(i=>[1001,1008,1009].includes(i))) return true;
    const step=n-record.prompt.n,top=[298,312,326,340,284,354,368,270][Math.floor(step/40)];
    if (!top) return true;
    if ([15,17].includes(step%40)) send({type:'mousemove',dx:320-cursor[0],dy:top-cursor[1]});
    if (step%40===20) {
      record.clicks.push([n,...cursor]);
      send({type:'mousedown',button:0});
    }
    return true;
  }
  if (record.clicks?.length && !record.closed) {
    record.closed=n;
    record.button=word(0xae29dc);
    record.payloadMatches=word(0xae29d8)===0;
  }
  if (record.closed && n<record.closed+8) return true;
  return false;
}
