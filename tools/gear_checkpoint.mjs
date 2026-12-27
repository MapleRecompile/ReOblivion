import {actorItemCount,baseWeapon,cellReference,completedStages,pitActors,playerEquipped,playerItemCount,questForm} from './player_items.mjs';

// Capture stable IDs and game state, never compare pointers across instances.
export function gearState(rt,n,{cg,mq,main,x,y,z,menus}) {
  const captain=cellReference(rt,0x32a15);
  const weapons=[0x47abf,0x66c44].map(id=>{
    const item=baseWeapon(rt,captain,id);
    return {id,count:playerItemCount(rt,item),source:actorItemCount(rt,captain,item),equipped:playerEquipped(rt,item)};
  });
  return {n,cg,mq,player:[x,y,z],menus,stages:completedStages(rt,main),weapons,rats:pitActors(rt)};
}

export function gearCheckpoint(restore=false) {
  const record={restore,samples:[]};
  function present(rt,n,state,hud) {
    if (restore) {
      if (n===0 || n===25 || n===100) record.samples.push(gearState(rt,n,state));
      return;
    }
    if (!hud || n<hud+20) return;
    if (!record.down && n<=2200 && state.menus.includes(1004) &&
        !state.menus.some(id=>[1008,1009,1011].includes(id))) {
      const sample=gearState(rt,n,state);
      if (!sample.weapons.some(w=>w.equipped)) return;
      record.samples.push(sample);
      record.down=n;
      rt.receiveInput({type:'keydown',code:'F5'});
    }
    if (n===record.down+2) {
      record.up=n;
      rt.receiveInput({type:'keyup',code:'F5'});
    }
    if (n===2250) record.samples.push(gearState(rt,n,state));
  }
  // playerRoute waits until at least scene swap 120 for the HUD. Observe
  // quest progress from the first world swap, before accepting any input.
  function loading(rt,swap) {
    const timeline=record.loading??=[];
    const cg=rt.guest[questForm(rt,0x2466e)+0x5c],mq=rt.guest[questForm(rt,0x1e723)+0x5c];
    const last=timeline.at(-1);
    if (!last || last.cg!==cg || last.mq!==mq || swap===120) timeline.push({swap,cg,mq});
  }
  return {record,present,loading};
}
