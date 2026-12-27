import {menuSnapshot} from './hud_snapshot.mjs';

// 0057C6B0 reads sorted TileValue nodes. Missing traits return zero.
export function trait(view,tile,id) {
  const word=p=>view.getUint32(p,true);
  let next=word(tile+0x18);
  for (let i=0;next && i<256;i++) {
    const value=word(next+8),key=view.getUint16(value+0x18,true);
    if (key===id) return view.getFloat32(value+4,true);
    if (key>id) return 0;
    next=word(next);
  }
  if (next) throw Error('invalid tile trait chain');
  return 0;
}

function interfaceEnabled(view,manager) {
  const layer=view.getUint32(manager+0x68,true);
  return !!view.getUint32(manager+0x1c,true) && !!layer && trait(view,layer,0xfae)===2;
}

// 0065D7C9 uses 0056C8E0 to resolve the activation target. A pointer can
// remain in the interface manager while the HUD layer is disabled.
export function activationTarget({view}) {
  const manager=view.getUint32(0xae14f0,true);
  return manager && interfaceEnabled(view,manager)?view.getUint32(manager+0xc8,true):0;
}

// Mirror the InventoryMenu keyboard handler's active-menu check at
// 0056F700, without calling into or modifying the running guest.
export function inventoryState({guest,view}) {
  const word=p=>view.getUint32(p,true);
  const manager=word(0xae14f0);
  if (!manager) throw Error('missing interface manager');
  const mode=guest[manager+8];
  let top=0;
  for (let i=0;i<10;i++) {
    const id=word(manager+0xe0+4*i);
    if (!id) break;
    top=id;
  }
  const table=word(0xabee6c);
  const root=table && view.getUint16(0xabee72,true)>1?word(table+4):0;
  const visible=root?trait(view,root,0xfa1):0;
  const enabled=interfaceEnabled(view,manager);
  const active=enabled && (top===1002 || top===1 && !!root && visible!==1);
  if (active) {
    const [menu]=menuSnapshot(guest,[{base:root,size:0x48}]);
    if (menu?.menuId!==1002 || menu.bound.join()!=='9,10,11,12,13')
      throw Error('missing inventory controls');
  }
  return {mode,top,visible,enabled,active};
}

// Additional controls start only after the original walking test has
// sampled its release interval. Frame numbers here are relative to HUD.
export function inventoryRoute() {
  const states=[],keys={Tab:[],F2:[]};
  let elapsed=0;
  function observe(rt,r) {
    if (elapsed<75 || r.eax!==0 || !r.handled || !r.symbol?.endsWith('.GetDeviceState') ||
        rt.view.getUint32(r.esp+8,true)!==256) return;
    const p=rt.view.getUint32(r.esp+12,true);
    if (rt.guest[p+15]) keys.Tab.push(elapsed);
    if (rt.guest[p+60]) keys.F2.push(elapsed);
  }
  function present(rt,n) {
    if (!(n>=72)) return;
    elapsed=n;
    const state=inventoryState(rt);
    const prev=states.at(-1);
    if (!prev || Object.keys(state).some(k=>state[k]!==prev[k]))
      states.push({n,...state});
    if ([75,77,95,97,135,137].includes(n))
      rt.receiveInput({type:[75,95,135].includes(n)?'keydown':'keyup',code:n===95||n===97?'F2':'Tab'});
  }
  function summary() {
    const at=n=>states.findLast(row=>row.n<=n);
    const hud=row=>row?.mode===1 && row.top===0 && !row.active;
    const opened=at(95),active=at(126);
    if (elapsed!==162 || !hud(at(75)) || opened?.mode!==2 || opened.top!==1 || opened.active ||
        !active?.active || active.visible!==2 || active.mode!==2 || !at(135)?.active ||
        !hud(at(162)) || keys.Tab.join()!=='75,76,135,136' || keys.F2.join()!=='95,96')
      throw Error('incomplete inventory route '+JSON.stringify({states,keys}));
    return {keys,states};
  }
  return {name:'inventory',end:162,checkpoints:[126],keys,states,observe,present,summary};
}
