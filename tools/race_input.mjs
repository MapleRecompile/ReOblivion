import {menuSnapshot} from './hud_snapshot.mjs';

// 640x480 test route. Observe the guest edit buffer and tile owner, never
// modify the guest player or call a menu handler from the host.
export function raceRoute(w,heap) {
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
    if (result.callbacks.length>=16) throw Error('too many character creation callbacks');
    result.callbacks.push(event);
  }
  function present(rt,n,watch) {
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
  return {draw,present,visit,result};
}
