// Diagnostic driver only. Use single-block slices inside the original run
// budget while the mouse is active. Do not change the scheduling boundary.
export function watchMenu(w) {
  const guest=new DataView(w.memory.buffer,w.guest(),w.capacity());
  const regs=new Uint32Array(w.memory.buffer,w.regs(),8);
  const get=p=>guest.getUint32(p,true);
  const events=[];
  let active=false;
  function run(budget) {
    if (!active) return w.run(budget);
    for (let i=0;i<budget;i++) {
      const pc=w.pc()>>>0;
      if (pc===0x5af330 || pc===0x5a8050 || pc===0x5aefb0 || pc===0x5aee00) {
        const sp=regs[4],owner=regs[1];
        const row={pc,caller:get(sp)};
        if (pc!==0x5aee00) {
          const id=get(sp+4),tile=get(sp+8);
          const offset=pc===0x5aefb0?[2,5,6,7,8,9].indexOf(id):[2,null,3,4,5,6,7,8].indexOf(id);
          Object.assign(row,{menu:get(owner+32),id,bound:!!tile && offset>=0 && get(owner+40+4*offset)===tile});
        }
        events.push(row);
        if (events.length>32) throw Error('too many menu events');
      }
      const status=w.run(1);
      if (status) return status;
    }
    return 0;
  }
  return {driver:{...w,run},events,enable(value){active=value;}};
}

// Only the interactive diagnostic lacks a WinMM reader. Let the guest
// perform its own fallback directory probes. Never claim an open handle.
export function unavailableMenuWave(w) {
  const guest=new Uint8Array(w.memory.buffer,w.guest(),w.capacity());
  let opens=0;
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
      if (!/^data\/sound\/fx\/ui\/menu\/(?:focus\/ui_menu_focus_\d\d|ui_menu_ok|ui_menu_cancel)\.wav$/i.test(path))
        return {pending:'unknown menu wave path '+path};
      if (++opens>32) return {pending:'menu wave request limit'};
      return {eax:0};
    }};
  return {provider,get opens(){return opens;}};
}

import {menuSnapshot} from './hud_snapshot.mjs';

// Drive Options and Return using the coordinates measured at 640x480. The
// checks below require the native receiver, both call sites and tile ownership.
export function optionsRoute(w,heap) {
  const watch=watchMenu(w),wave=unavailableMenuWave(w);
  const pool={base:Number(heap.startVA),size:Number(heap.endVA)-Number(heap.startVA)};
  const result={};
  function present(rt,n,draws) {
    watch.enable((n>=6 && n<=15) || (n>=25 && n<=33));
    if (n===6) rt.receiveInput({type:'mousemove',dx:-17,dy:138});
    if (n===11 || n===29) rt.receiveInput({type:'mousedown',button:0});
    if (n===13 || n===31) rt.receiveInput({type:'mouseup',button:0});
    if (n===25 || n===55) {
      const menus=menuSnapshot(rt.guest,[pool]).filter(m=>m.menuId===1015);
      if (n===25) {
        if (menus.length!==1 || menus[0].bound.join()!=='2,5,6,7,8,9' || draws<=19)
          throw Error('missing Options controls');
        result.bound=menus[0].bound;
        result.openDraws=draws;
        rt.receiveInput({type:'mousemove',dx:17,dy:-202});
      } else {
        if (menus.length || draws!==19) throw Error('Options still open '+draws);
        const expected=[
          [0x5af330,0x575bc1,1044,5],[0x5a8050,0x575ac0,1044,5],
          [0x5aee00,0x5a80ff],[0x5aefb0,0x575ac0,1015,2]
        ];
        const calls=watch.events.map(({pc,caller,menu,id,bound})=>
          menu===undefined?[pc,caller]:[pc,caller,menu,bound?id:null]);
        if (JSON.stringify(calls)!==JSON.stringify(expected)) throw Error('Options trace '+JSON.stringify(calls));
        Object.assign(result,{calls,returned:true,waveUnavailable:wave.opens});
      }
    }
  }
  return {driver:watch.driver,provider:wave.provider,present,result};
}
