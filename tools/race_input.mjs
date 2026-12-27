import {menuSnapshot} from './hud_snapshot.mjs';

// 640x480 test route. Observe the guest edit buffer and tile owner, never
// modify the guest player or call a menu handler from the host.
export function raceRoute(w,heap,done=false,followHud=false) {
  const mem=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const pool={base:Number(heap.startVA),size:Number(heap.endVA)-Number(heap.startVA)};
  const get=p=>mem.getUint32(p,true);
  let cursor,pinned;
  const result={states:[],callbacks:[]};
  function draw(p) {
    if (!p.color && p.image?.layout.width===32 && p.image.layout.height===32 && !p.colored)
      cursor=[Math.round(320+p.world[12]/2),Math.round(240-p.world[14]/2)];
  }
  function visit(pc,r) {
    if (pc===0x5b4768) result.reply=r[0]&255;
    if (pc===0x5b4140) result.confirmed=true;
    if (pc===0x5b419d) result.closing=true;
    if (pc===0x5ae470) {
      const sp=r[4],owner=r[1],id=get(sp+4);
      if (!done || get(owner)!==0xa2952c || get(owner+32)!==1001 || result.message)
        throw Error('unexpected race dialog');
      result.message={caller:get(sp),id,callback:get(owner+0x5c),origin:get(owner+0x60)&255,
        bound:!!get(sp+8) && get(sp+8)===get(owner+36+4*id)};
      return;
    }
    if (pc===0x5b4986) {
      // After the original BSString assignment to the player's full name.
      const name=r[7]+0xa4;
      if (mem.getUint16(name+4,true)===1 && mem.getUint16(get(name),true)===114)
        result.playerMatchesKey=true;
      return;
    }
    if (pc!==0x5bd760 && pc!==0x5b4990 && pc!==0x5b4060 && pc!==0x5b4780) return;
    const owner=r[1],sp=r[4];
    if (owner!==pinned?.menu || get(owner)!==0xa29ab4) throw Error('unexpected race menu owner');
    const arg=get(sp+4);
    const event={pc,caller:get(sp),arg};
    if (pc!==0x5b4990) event.nameTile=arg===10 && get(sp+8)===get(owner+0x30);
    if (arg===90) event.doneTile=get(sp+8)===get(owner+0x3c);
    if (result.callbacks.length>=16) throw Error('too many character creation callbacks');
    result.callbacks.push(event);
  }
  function present(rt,n,watch) {
    if (done && n>24) {
      const step={n,cursor};
      if (n===25 || n===27) rt.receiveInput({type:'mousemove',dx:254-cursor[0],dy:401-cursor[1]});
      if (n===29) {
        watch.enable(true);
        rt.receiveInput({type:'mousedown',button:0});
      }
      if (n===31) rt.receiveInput({type:'mouseup',button:0});
      if (n===34) watch.enable(false);
      if (n===42 || n===44) rt.receiveInput({type:'mousemove',dx:320-cursor[0],dy:264-cursor[1]});
      if (n===47) {
        watch.enable(true);
        rt.receiveInput({type:'mousedown',button:0});
      }
      if (n===49) rt.receiveInput({type:'mouseup',button:0});
      if (n>=51 && result.closing || n===70) watch.enable(false);
      if (!result.confirmedAt && result.closing && mem.getUint8(0xae349c)===1) result.confirmedAt=n;
      if ((result.confirmedAt && (!result.closedAt || followHud)) || [25,29,32,42,47,50,51,52,54,55,65,80,100,120].includes(n)) {
        const menus=menuSnapshot(rt.guest,[pool],true);
        step.menus=menus.map(m=>m.menuId);
        // Mirror the original Menu lookup at 0x57cf10. A fading menu can
        // still have an owner in the heap after its callback has fired.
        const table=get(0xabee6c),count=mem.getUint16(0xabee72,true);
        if (!table || count<=35) throw Error('missing guest menu table');
        step.registered=[1001,1004,1036].filter(id=>get(table+4*(id-1001)));
        step.closeFlag=mem.getUint8(0xae349c);
        if (result.confirmedAt && !result.closedAt && step.closeFlag===1 &&
            step.registered.join()==='1004' && step.menus.includes(1004) &&
            !step.menus.some(id=>id===1001 || id===1036)) result.closedAt=n;
        const dialog=menus.find(m=>m.menuId===1001);
        if (dialog) Object.assign(step,{bound:dialog.bound,callback:get(dialog.menu+0x5c),origin:get(dialog.menu+0x60)&255});
        (result.done??=[]).push(step);
      }
      return;
    }
    const rows=menuSnapshot(rt.guest,pinned?[{base:pinned.root,size:0x48}]:[pool],true)
      .filter(m=>m.menuId===1036);
    if (rows.length!==1 || pinned && rows[0].menu!==pinned.menu) throw Error('missing race menu owner');
    pinned=rows[0];
    const editor=get(pinned.menu+0x8ec);
    if (editor<65536 || editor>mem.byteLength-32) throw Error('invalid name editor');
    const focused=mem.getUint8(editor),length=mem.getUint16(editor+0x1c,true);
    const state={n,cursor,focused,length};
    if (length===1) state.matchesKey=mem.getUint16(get(editor+0x18),true)===114;
    result.bound=pinned.bound;
    if (n===1 || n>=8 && n<=24) result.states.push(state);
    if (n===8 || n===10) {
      if (!cursor) throw Error('missing race cursor');
      // race_background is 560x740 at (70,110) in 1280x960 UI units.
      // Its centered name starts at y=20 within that panel.
      if (!focused) rt.receiveInput({type:'mousemove',dx:175-cursor[0],dy:74-cursor[1]});
    }
    if (n===12) {
      watch.enable(true);
      if (!focused) rt.receiveInput({type:'mousedown',button:0});
    }
    if (n===14) rt.receiveInput({type:'mouseup',button:0});
    if (n===18) rt.receiveInput({type:'keydown',code:'KeyR'});
    if (n===20) rt.receiveInput({type:'keyup',code:'KeyR'});
    if (n===22) watch.enable(false);
  }
  const sites=[0x5b4768,0x5b4140,0x5b419d,0x5ae470,0x5b4986,0x5bd760,0x5b4990,0x5b4060,0x5b4780];
  return {draw,present,visit,result,sites};
}
