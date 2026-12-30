// Test-only observation of the original Continue menu and its ESS reads.
import {newGameRoute} from '../../tools/new_game_input.mjs';
import {mainMenuRun} from '../../tools/hud_snapshot.mjs';
import {tileCenter} from '../../tools/dialogue_input.mjs';

export function observeContinue(w,layout,saves,target) {
  const restored=saves.list().find(e=>e.path==='Restored 1.ess');
  if (!restored) return;
  const heap=layout.regions.heap;
  const route=newGameRoute(w,heap,null,{resume:true,menuExtent:{width:1024,height:768},tileCenter});
  const reader=saves.reader;
  let started=false,covered=0,frames=0;
  saves.reader=path=>{
    const read=reader(path);
    if (!started || !read) return read;
    if (!path.toLowerCase().endsWith('/restored 1.ess')) throw Error('Continue selected a different save');
    return (at,n)=>{
      const bytes=read(at,n);
      if (at<=covered) covered=Math.max(covered,at+bytes.length);
      if (covered===restored.bytes) postMessage({restoredBytes:covered});
      return bytes;
    };
  };
  return {driver:route.driver,attach(rt) {
    const bound=mainMenuRun(rt.guest,heap),present=target.present;
    const draw=target.drawIndexed;
    let draws=0;
    target.drawIndexed=packet=>{
      const status=draw(packet);
      if (!status) draws++;
      return status;
    };
    target.present=()=>{
      const status=present();
      if (!status && !started && draws && bound()) {
        if (!frames) rt.receiveInput({type:'focus'});
        route.present(rt,++frames,draws);
      }
      draws=0;
      return status;
    };
  },check() {
    if (!started && route.result.entry) {
      route.continueRun();
      started=true;
    }
  }};
}
