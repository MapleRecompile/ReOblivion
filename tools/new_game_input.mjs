import {watchMenu,unavailableMenuWave} from './menu_input.mjs';
import {menuSnapshot} from './hud_snapshot.mjs';

// Drive New -> No -> New -> Yes. Observe the guest callback consuming the
// reply and stop at its own call into the new-game path before world loading.
export function newGameRoute(w,heap,race,{resume=false,menuExtent,tileCenter}={}) {
  const wave=unavailableMenuWave(w);
  const pool={base:Number(heap.startVA),size:Number(heap.endVA)-Number(heap.startVA)};
  const result={buttons:[],replies:[]};
  const watch=watchMenu(w,(pc,r,get)=>{
    if (race && result.entry) {race.visit(pc,r);return false;}
    if (pc===0x5ae470) {
      const sp=r[4],owner=r[1],id=get(sp+4);
      if (get(sp)!==0x575ac0 || get(owner)!==0xa2952c || get(owner+32)!==1001 ||
          get(owner+0x5c)!==(resume?0x5a7fc0:0x5a7940) || (get(owner+0x60)&255)!==1 ||
          (id!==4 && id!==5) || !get(sp+8) || get(sp+8)!==get(owner+36+4*id))
        throw Error('unexpected message click '+id+' callback '+get(owner+0x5c).toString(16));
      result.buttons.push(id);
    }
    if (resume) {
      if (pc===0x5a7fc6) result.replies.push(r[0]&255);
      if (pc!==0x45ea00) return false;
      const main=watch.events.filter(e=>e.pc===0x5a8050);
      const manager=get(0xad7800);
      if (main.length!==1 || main[0].menu!==1044 || main[0].id!==2 || !main[0].bound ||
          main[0].caller!==0x575ac0 || result.buttons.join()!=='4' || result.replies.join()!=='1' ||
          get(r[4])!==0x5a800d || r[1]!==manager || !get(manager+0x70) ||
          !get(r[4]+4) || get(r[4]+4)!==get(get(manager+0x70)))
        throw Error('unexpected Continue transition '+JSON.stringify({result,main}));
      Object.assign(result,{clicks:1,entry:pc,caller:get(r[4]),resume:true});
      return true;
    }
    if (pc===0x5a7947) result.replies.push(r[0]&255);
    if (pc!==0x51e6e0) return false;
    const main=watch.events.filter(e=>e.pc===0x5a8050);
    if (main.length!==2 || !main.every(e=>e.menu===1044 && e.id===3 && e.bound && e.caller===0x575ac0) ||
        result.buttons.join()!=='5,4' || result.replies.join()!=='2,1' ||
        get(r[4])!==0x5a7a1c || get(r[4]+4)!==1 || (get(0xae144b)&255)!==1 ||
        (get(get(0xad51d4)+0x7f4)&255)!==1)
      throw Error('unexpected New Game transition '+JSON.stringify(result));
    Object.assign(result,{clicks:main.length,entry:pc,caller:get(r[4]),waveUnavailable:wave.opens});
    return true;
  },[0x5ae470,...(resume?[0x5a7fc6,0x45ea00]:[0x5a7947,0x51e6e0]),...(race?.sites??[])]);
  const clicks=resume?[[6,11,-168,138],[25,29,168,-138]]:[[6,11,-168,138],[25,29,168,-114],[54,58,-168,114],[76,80,168,-138]];
  function present(rt,n,draws) {
    if (n===25 || n===76 || n===54) {
      const dialogs=menuSnapshot(rt.guest,[pool]).filter(m=>m.menuId===1001);
      if (n===54) {
        if (dialogs.length || draws!==19 || result.replies.join()!=='2')
          throw Error('New Game cancellation failed '+JSON.stringify({draws,result}));
        result.cancelled=true;
      } else if (dialogs.length!==1 || ![4,5].every(id=>dialogs[0].bound.includes(id)) || draws<=19)
        throw Error('missing confirmation dialog '+n);
    }
    watch.enable(n>=6);
    for (const [move,down,dx,dy] of clicks) {
      if (n===move && resume && menuExtent) {
        // Continue and its Yes reply have different owner layouts.
        const main=n===6,view=rt.view,word=p=>view.getUint32(p,true);
        const owner=menuSnapshot(rt.guest,[pool],true).find(m=>m.menuId===(main?1044:1001));
        if (!owner?.bound.includes(main?2:4)) throw Error('missing Continue tile');
        const [x,y]=tileCenter(view,word(owner.menu+(main?40:52)),{extent:menuExtent});
        const manager=word(0xae14f0);
        rt.receiveInput({type:'mousemove',dx:Math.round(x-view.getFloat32(manager+44,true)),
          dy:Math.round(y-view.getFloat32(manager+52,true))});
      } else if (n===move) rt.receiveInput({type:'mousemove',dx,dy});
      if (n===down) rt.receiveInput({type:'mousedown',button:0});
      if (n===down+2) rt.receiveInput({type:'mouseup',button:0});
    }
  }
  function continueRun({noWorldFX=false}={}) {
    if (!result.entry) throw Error('New Game not confirmed');
    watch.enable(false);
    if (noWorldFX) result.worldFXUnavailable=wave.declineWorldFX();
  }
  return {driver:watch.driver,provider:wave.provider,present,result,continueRun,
    race,scenePresent:(rt,n)=>race?.present(rt,n,watch)};
}
