import {menuSnapshot} from './hud_snapshot.mjs';

// Diagnostic driver only. A caller that supplies all callback addresses
// can scan blocks inside Wasm without crossing the scheduling boundary.
export function watchMenu(w,visit,sites) {
  const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
  const get=p=>guest.getUint32(p,true);
  const events=[];
  let active=false;
  const filtered=!!w.run_watched && (!visit || Array.isArray(sites));
  if (filtered) {
    const flags=new Uint8Array(w.memory.buffer,w.watch_filter(),4096);
    flags.fill(0);
    for (const pc of [0x5af330,0x5a8050,0x5aefb0,0x596170,0x5aee00,...(sites??[])])
      flags[pc&4095]=1;
  }
  function run(budget) {
    if (!active) return w.run(budget);
    while (budget>0) {
      const pc=w.pc()>>>0;
      if (visit?.(pc,regs,get)) return 0;
      if (pc===0x5af330 || pc===0x5a8050 || pc===0x5aefb0 || pc===0x596170 || pc===0x5aee00) {
        const sp=regs[4],owner=regs[1];
        const row={pc,caller:get(sp)};
        if (pc!==0x5aee00) {
          const id=get(sp+4),tile=get(sp+8);
          const offset=pc===0x596170?[1,2,3,4,5,6,7,8,10].indexOf(id):
            pc===0x5aefb0?[2,5,6,7,8,9].indexOf(id):[2,null,3,4,5,6,7,8].indexOf(id);
          Object.assign(row,{menu:get(owner+32),id,bound:!!tile && offset>=0 && get(owner+40+4*offset)===tile});
        }
        events.push(row);
        if (events.length>32) throw Error('too many menu events');
      }
      const status=filtered?w.run_watched(budget):w.run(1);
      if (status) return status;
      budget=filtered?w.watch_left():budget-1;
    }
    return 0;
  }
  return {driver:{...w,run},events,enable(value){active=value;}};
}

// Only the interactive diagnostic lacks a WinMM reader. Let the guest
// perform its own fallback directory probes. Never claim an open handle.
export function unavailableMenuWave(w) {
  const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
  let opens=0,world;
  const provider={dll:'winmm.dll',words:name=>name==='mmioOpenA'?3:undefined,
    call(name,[p,info,flags],thread,frame) {
      if (name!=='mmioOpenA' || flags!==0x10000 || p<65536 || p>=guest.length ||
          info<65536 || info+72>guest.length || info%4 ||
          !frame || frame.start<65536 || frame.start+16>guest.length ||
          new DataView(guest.buffer,guest.byteOffset+frame.start,4).getUint32(0,true)!==0x691ba5)
        return {pending:'unknown menu wave request'};
      const data=guest.subarray(p,p+260),n=data.indexOf(0);
      if (n<=0 || data.subarray(0,n).some(x=>x>127)) return {pending:'invalid wave name'};
      const path=new TextDecoder().decode(data.subarray(0,n)).replaceAll('\\','/');
      if (world && /^data\/sound\/fx\/(?:[a-z0-9_-]+\/){1,6}[a-z0-9_-]+\.wav$/i.test(path)) {
        if (world.length>=128) return {pending:'world FX request limit'};
        world.push(path.toLowerCase());
        return {eax:0};
      }
      if (path.toLowerCase()!=='data/sound/fx/ui/ui_message.wav' &&
          !/^data\/sound\/fx\/ui\/menu\/(?:focus\/ui_menu_focus_\d\d|ui_menu_ok|ui_menu_cancel|ui_menu_prevnext)\.wav$/i.test(path))
        return {pending:'unknown menu wave path '+path};
      if (++opens>32) return {pending:'menu wave request limit'};
      return {eax:0};
    }};
  return {provider,get opens(){return opens;},declineWorldFX(){return world??=[];}};
}

// Drive Options and Return using the coordinates measured at 640x480. The
// checks below require the native receiver, both call sites and tile ownership.
export function optionsRoute(w,heap,gameplay=false,restored=false) {
  const watch=watchMenu(w),wave=unavailableMenuWave(w);
  const pool={base:Number(heap.startVA),size:Number(heap.endVA)-Number(heap.startVA)};
  const result={};
  const clicks=gameplay?[
    [6,11,-17,138],[25,29,17,-170],[45,49,70,-44],[65,69,86,185],[115,119,-156,-173]
  ]:[[6,11,-17,138],[25,29,17,-202]];
  const last=gameplay?155:55;
  const before=Number(restored),after=1-before;
  let initial,cursor;
  function draw(n,packet) {
    if ([32,64].includes(packet.image?.layout.width) && packet.image.layout.height===packet.image.layout.width && !packet.colored)
      cursor=[Math.round(320+packet.world[12]/2),Math.round(240-packet.world[14]/2)];
    if (!gameplay || ![45,60].includes(n) || !packet.colored) return;
    const x=Math.round(320+packet.world[12]/2),y=Math.round(240-packet.world[14]/2);
    if (x===378 && y===156) (result.glyphs??=[]).push(packet.primitives/2);
  }
  function present(rt,n,draws) {
    const menus=()=>menuSnapshot(rt.guest,[pool]);
    if (n===25) {
      const options=menus().filter(m=>m.menuId===1015);
      if (options.length!==1 || options[0].bound.join()!=='2,5,6,7,8,9' || draws<=19)
        throw Error('missing Options controls');
      result.bound=options[0].bound;
      result.openDraws=draws;
    }
    if (gameplay && n===45) {
      const game=menus().filter(m=>m.menuId===1020);
      if (game.length!==1 || game[0].bound.join()!=='1,2,3,4,5,6,7,8,10' || rt.guest[0xae1488]!==before)
        throw Error('missing Gameplay controls');
      initial=new TextDecoder().decode(rt.profileIni());
      if (!initial.includes('bGeneralSubtitles='+before)) throw Error('unexpected initial subtitle setting');
      result.gameplay=game[0].bound;
    }
    if (gameplay && [60,115,last].includes(n)) {
      if (rt.guest[0xae1488]!==after || result.glyphs?.join()!==(restored?'2,3':'3,2') ||
          new TextDecoder().decode(rt.profileIni())!==initial.replace('bGeneralSubtitles='+before,'bGeneralSubtitles='+after))
        throw Error('subtitle change mismatch '+n+' '+result.glyphs);
      if (n===115) {
        const live=menus();
        if (live.some(m=>m.menuId===1020) || !live.some(m=>m.menuId===1015))
          throw Error('gameplay did not return to Options '+draws);
      }
      result.bGeneralSubtitles=after;
    }
    // An exit animation may still be rendering after its last input event.
    if (gameplay && n>=last && draws!==19 && n<230) return;
    if (n>=last) {
      if (menus().some(m=>m.menuId===1015 || m.menuId===1020) || draws!==19)
        throw Error('Options still open '+JSON.stringify({draws,cursor,events:watch.events.map(e=>e.id)}));
      const expected=[
        [0x5af330,0x575bc1,1044,5],[0x5a8050,0x575ac0,1044,5],
        [0x5aee00,0x5a80ff],
        ...(gameplay?[[0x5aefb0,0x575ac0,1015,5],[0x596170,0x575ac0,1020,3],
          [0x596170,0x575ac0,1020,10]]:[]),
        [0x5aefb0,0x575ac0,1015,2]
      ];
      const calls=watch.events.map(({pc,caller,menu,id,bound})=>
        menu===undefined?[pc,caller]:[pc,caller,menu,bound?id:null]);
      if (JSON.stringify(calls)!==JSON.stringify(expected)) throw Error('Options trace '+JSON.stringify(calls));
      Object.assign(result,{calls,returned:true,waveUnavailable:wave.opens});
    }
    if (gameplay && n===130 && watch.events.length===6) {
      clicks.push([130,135,320-cursor[0],176-cursor[1]]);
      result.returnRetry=true;
    }
    watch.enable(clicks.some(([move,down])=>n>=move && n<=down+4));
    for (const [move,down,dx,dy] of clicks) {
      const scale=rt.view.getUint32(0xab3104,true)/640;
      if (n===move) rt.receiveInput({type:'mousemove',dx:Math.round(dx*scale),dy:Math.round(dy*scale)});
      if (n===down-2 && gameplay && n>110 && cursor && (cursor[0]!==320 || cursor[1]!==176))
        rt.receiveInput({type:'mousemove',dx:Math.round((320-cursor[0])*scale),dy:Math.round((176-cursor[1])*scale)});
      if (n===down) rt.receiveInput({type:'mousedown',button:0});
      if (n===down+2) rt.receiveInput({type:'mouseup',button:0});
    }
  }
  return {driver:watch.driver,provider:wave.provider,present,draw,result};
}
