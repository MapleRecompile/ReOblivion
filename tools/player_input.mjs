// TES4 1.0.228 only. Both startup paths store the result of 00653B80
// at 00AD51D4 before registering form 14. Observe the guest, never set
// its transform directly.
export function playerRoute({resume=false,quick=false,action}={}) {
  const samples=[],polls={keys:0,mouse:0,down:0,motion:[]};
  let cursor,payload;
  const quest={};
  function draw(p) {
    if (!p.color && p.image?.layout.width===32 && p.image.layout.height===32 && !p.colored)
      cursor=[Math.round(320+p.world[12]/2),Math.round(240-p.world[14]/2)];
  }
  function observe(rt,r) {
    if (!samples.length || r.eax!==0 || !r.handled || !r.symbol?.endsWith('.GetDeviceState')) return;
    action?.observe(rt,r);
    const word=p=>rt.view.getUint32(p,true),size=word(r.esp+8),dst=word(r.esp+12);
    if (size===256) {
      polls.keys++;
      // Keep the initial walk independent of a later action that also holds W.
      if (rt.guest[dst+17] && !(action?.tracksMovement && samples.at(-1).frame>=quest.controlsAt+72))
        polls.down++;
      if (quick && rt.guest[dst+63]) polls.f5=(polls.f5??0)+1;
    } else if (size===20 || size===16) {
      polls.mouse++;
      if (word(dst) || word(dst+4))
        polls.motion.push([samples.at(-1).frame,word(dst)|0,word(dst+4)|0]);
    }
  }
  function present(rt,frame) {
    if (frame<86) return;
    const view=rt.view;
    const word=p=>view.getUint32(p,true);
    const player=word(0xad51d4);
    if (!player || word(player)!==0xa302ac || word(player+0x18)!==0xa302a4 ||
        word(player+0x5c)!==0xa3025c || word(player+0x68)!==0xa30228 || word(player+12)!==0x14)
      throw Error('unexpected PlayerCharacter');
    const f=offset=>view.getFloat32(player+offset,true);
    const sample={frame,pitch:f(0x20),yaw:f(0x28),x:f(0x2c),y:f(0x30),z:f(0x34)};
    if (!Object.values(sample).every(Number.isFinite)) throw Error('invalid player transform');
    const table=word(0xabee6c),count=view.getUint16(0xabee72,true);
    if (count>128) throw Error('menu bounds');
    sample.menus=Array.from({length:count},(_,i)=>word(table+4*i)?1001+i:null).filter(Boolean);
    samples.push(sample);
    if (resume && !quest.controlsAt && action?.resumeNotice?.(rt,sample,cursor)) return;
    if (sample.menus.includes(1011) && !quest.controlsAt) {
      const tile=word(table+40),menu=word(tile+0x44);
      if (word(menu)!==0xa28384 || word(menu+4)!==tile || word(menu+32)!==1011 ||
          word(menu+0x28)!==0x651db0 || !word(menu+0x34))
        throw Error('unexpected introductory quest menu');
      if (!quest.opened) {
        quest.opened=frame;
        payload=word(menu+0x34);
      }
      sample.cursor=cursor;
      const step=frame-quest.opened;
      // Center of the first quest button at 640x480.
      if ((step===15 || step===17) && cursor)
        rt.receiveInput({type:'mousemove',dx:320-cursor[0],dy:312-cursor[1]});
      if (step===20) {
        quest.cursor=cursor;
        rt.receiveInput({type:'mousedown',button:0});
      }
      if (step===22) rt.receiveInput({type:'mouseup',button:0});
      return;
    }
    if (!quest.controlsAt) {
      if (quest.opened) {
        quest.closed=frame;
        quest.button=word(0xae29dc);
        quest.payloadMatches=word(0xae29d8)===payload;
      } else {
        // The initial autosave can resume directly into the HUD.
        if (!resume || frame<120 || !sample.menus.includes(1004) ||
            [1001,1036,1044].some(id=>sample.menus.includes(id))) return;
        quest.resumedHUD=true;
      }
      quest.controlsAt=frame;
    }
    const elapsed=frame-quest.controlsAt;
    if (action?.tracksCursor && sample.menus.includes(1011)) sample.cursor=cursor;
    action?.present(rt,elapsed,sample);
    if (elapsed===2) {
      const active=word(player+0x5f4);
      quest.activeForm=active?word(active+12):null;
      if (quest.opened) quest.selected=active===payload;
    }
    if (action?.passive) return;
    if (elapsed===20 || elapsed===30)
      rt.receiveInput({type:'mousemove',dx:elapsed===20?64:-64,dy:elapsed===20?16:-16});
    if (elapsed===40) rt.receiveInput({type:'keydown',code:'KeyW'});
    if (elapsed===55) rt.receiveInput({type:'keyup',code:'KeyW'});
    if (quick && !resume && (elapsed===74 || elapsed===76))
      rt.receiveInput({type:elapsed===74?'keydown':'keyup',code:'F5'});
  }
  const stopFrame=()=>quest.controlsAt+(action?.end??(quick && !resume?105:72));
  return {samples,present,polls,observe,draw,quest,resume,quick,stopFrame,action};
}

// Compare against state sampled before the input. The caller must verify
// presentation separately, since a mock display can also drive the guest.
export function playerSummary({samples,polls,quest,resume,quick,action}) {
  const at=n=>samples.find(s=>s.frame===quest.controlsAt+n);
  const start=at(20),turn=at(29),back=at(39),end=at(62),rest=at(72);
  const direct=resume && quest.resumedHUD && !quest.opened && !quest.closed;
  if (!rest || !direct && (!quest.closed || !quest.payloadMatches || !quest.selected || quest.button!==1))
    throw Error('incomplete quest reply '+JSON.stringify(quest));
  if (action?.passive) {
    if (!direct || polls.down || polls.motion.some(([frame])=>frame<quest.controlsAt+72 && !action.noticeMotion?.includes(frame))) throw Error('unexpected movement on Continue');
    return {quest,polls,[action.name]:action.summary()};
  }
  const dx=end.x-back.x,dy=end.y-back.y;
  const forward=dx*Math.sin(back.yaw)+dy*Math.cos(back.yaw);
  const drift=Math.hypot(rest.x-end.x,rest.y-end.y);
  const yaw=turn.yaw-start.yaw,pitch=turn.pitch-start.pitch;
  const returned=Math.hypot(back.yaw-start.yaw,back.pitch-start.pitch);
  if (polls.down!==15 || ![1,-1].every(sign=>polls.motion.some(([,x,y])=>x===64*sign && y===16*sign)) ||
      yaw<0.05 || pitch<0.01 || returned>0.005 || forward<2 || drift>2 ||
      !rest.menus.includes(1004) || rest.menus.includes(1011))
    throw Error('player input mismatch '+JSON.stringify({yaw,pitch,returned,forward,drift,polls}));
  const save=quick && !resume?at(74):null;
  if (quick && (resume?polls.f5:!save || polls.f5!==2 || !quest.activeForm))
    throw Error('unexpected F5 input or missing quest');
  return {quest,polls,yaw,pitch,returned,forward,drift,
    ...(action?{[action.name]:action.summary()}:{}),
    ...(save?{atSave:[save.x,save.y,save.z]}:{}),
    before:[back.x,back.y,back.z],after:[end.x,end.y,end.z]};
}
