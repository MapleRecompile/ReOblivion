import {createRuntime} from '../../web/host/runtime.mjs';
import {previewPlugins} from '../../web/vfs/plugins.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';
import {openSaveStore} from '../../web/vfs/save_store.mjs';
import {unavailableGraph} from '../../tools/graph_fixture.mjs';
import {unavailableBink} from '../../tools/bink_fixture.mjs';
import {mainMenuRun,menuSnapshot} from '../../tools/hud_snapshot.mjs';
import {newGameRoute} from '../../tools/new_game_input.mjs';
import {raceRoute} from '../../tools/race_input.mjs';
import {saveTrace} from '../../tools/save_trace.mjs';
import {sceneSequence} from './scene_sequence.mjs';

// Drive the actual menu on both launches. Only the origin's IndexedDB
// and the disposable engine/page caches survive the Chrome restart.
export async function saveScene(w,config,mount,plugin,graphicsProfile,device,canvas,target) {
  const {layout,imports,restored:resume}=config,heap=layout.regions.heap;
  const pluginPlan=await previewPlugins(mount,[plugin.name,'Oblivion.esm']);
  const context=JSON.stringify(['tes4-1.0.228-cb6aa2fb',pluginPlan.ordered.map(p=>[p.key,p.provider])]);
  const db=await openSaveStore('tes4-1.0.228:acceptance',context);
  const {saves}=db,before=db.revisions(),trace={sceneSwaps:0};
  const controls=config.player?await import('../../tools/player_input.mjs'):null;
  const quick=config.quicksave,slots=quick?2:1;
  const inventory=config.inventory?(await import('../../tools/inventory_input.mjs')).inventoryRoute():null;
  let action=inventory;
  if (config.perspective) action=(await import('../../tools/perspective_input.mjs')).perspectiveRoute();
  if (config.contact) action=(await import('../../tools/contact_input.mjs')).contactRoute();
  if (config.pickup) action=(await import('../../tools/pickup_input.mjs')).pickupRoute();
  if (config.gate) action=(await import('../../tools/gate_input.mjs')).gateRoute(audio=>
    postMessage({audio},audio.pcm?[audio.pcm.buffer]:[]));
  const player=controls?.playerRoute({resume,quick,action});
  const sequence=sceneSequence(device,player?480:120,2,true);
  const pending=new Set();
  const tracked={...mount,readAt(...args) {
    const read=mount.readAt(...args);
    pending.add(read);
    read.then(()=>pending.delete(read),()=>pending.delete(read));
    return read;
  }};
  try {
    if (db.recovered.length || before.length!==(resume?slots:0) || before.some(n=>n!==1) || saves.list().length!==before.length)
      throw Error('unexpected initial ESS generations');
    const graph=config.gate?null:unavailableGraph(new Uint8Array(w.memory.buffer,w.guest(),w.capacity()),layout,()=>trace.sceneSwaps);
    if (config.gate) action.soundProfile.music=music=>postMessage({music},music.bytes?[music.bytes.buffer]:[]);
    const race=resume?null:raceRoute(w,heap,true);
    const route=newGameRoute(w,heap,race,{resume});
    const rt=createRuntime(route.driver,{layout,imports,soundProfile:action?.soundProfile,graphicsProfile:{...graphicsProfile,cube:true},
      profile:{mount:tracked,pluginPlan,saves},services:[unavailableBink(w,imports).provider,...(config.gate?[]:[graph.provider,route.provider])]});
    rt.attachDisplay(target);
    const mem=new DataView(rt.guest.buffer,rt.guest.byteOffset,rt.guest.byteLength);
    const word=at=>mem.getUint32(at,true);
    const observe=saveTrace(trace,rt.guest,word),bound=mainMenuRun(rt.guest,heap);
    const {drawIndexed,drawProgrammable,present,readTarget}=target;
    let menu=0,draws=0,programs=0,scene=false,loading=false,swapped=false,presents=0;
    const previews=[];
    target.readTarget=async view=>{
      const bytes=await readTarget(view);
      previews.push({width:view.width,height:view.height,bytes:bytes.length,variation:bytes.some((b,i)=>b!==bytes[i%4])});
      return bytes;
    };
    target.drawIndexed=packet=>{
      const status=drawIndexed(packet);
      if (!status) {draws++;race?.draw(packet);player?.draw(packet);}
      return status;
    };
    target.drawProgrammable=packet=>{
      const status=drawProgrammable.call(target,packet);
      if (!status) {
        programs++;
        if (loading && !packet.color) scene=true;
      }
      return status;
    };
    target.present=()=>{
      const status=present();
      if (status) return status;
      if (++presents>1024) throw Error('scene presentation limit');
      if (scene) {
        const frame=++trace.sceneSwaps;
        sequence.capture([target.colorTexture(),canvas.getContext('webgpu').getCurrentTexture()],
          {presents,draws,programs,frame},player && frame===player.stopFrame(),
          action?.checkpoints.includes(frame-player.quest.controlsAt));
        swapped=true;
      } else if (!loading && draws && bound()) {
        route.present(rt,++menu,draws);
      }
      draws=programs=0;
      return 0;
    };
    for (let i=0;i<200000000;i++) {
      const stop=rt.step(65536);
      if (stop.symbol?.startsWith('kernel32.dll!')) observe(stop);
      player?.observe(rt,stop);
      if (swapped) {
        swapped=false;
        route.scenePresent(rt,trace.sceneSwaps);
        player?.present(rt,trace.sceneSwaps);
        if (sequence.returned(stop)) break;
        if (action) {
          const full=sequence.flushIfFull();
          if (full) await full;
        }
      }
      if (!loading && route.result.entry) {
        if (stop.reason!=='budget' || stop.pc!==route.result.entry) throw Error('menu transition mismatch');
        loading=true;
        route.continueRun({noWorldFX:!config.gate});
      }
      if (stop.reason==='io') await stop.ready;
      else if (!stop.handled && !stop.blocked && stop.reason!=='budget')
        throw Error(JSON.stringify({resume,menu,presents,frame:trace.sceneSwaps,pc:stop.pc?.toString(16),
          reason:stop.reason,symbol:stop.symbol,site:stop.site?.toString(16),detail:stop.detail}));
    }
    while (pending.size) await Promise.all(pending);
    const {rows}=await sequence.finish();
    const base=Number(heap.startVA),size=Number(heap.endVA)-base;
    const menus=menuSnapshot(rt.guest,[{base,size}],true).map(m=>m.menuId);
    const table=word(0xabee6c);
    if (!table || mem.getUint16(0xabee72,true)<=35 || !word(table+12) || !menus.includes(1004) ||
        [1001,1036].some(id=>word(table+4*(id-1001))) || (!resume && !race.result.closedAt))
      throw Error('missing HUD '+menus);
    const auto=saves.stat(saveDir+'\\autosave.ess'),stats=saves.stats();
    const bytes=saves.read(saveDir+(quick?'\\quicksave.ess':'\\autosave.ess'));
    if (stats.writers || stats.files!==slots || !auto?.bytes || !bytes?.length ||
        bytes.length+(quick?auto.bytes:0)!==stats.used || db.revisions().length!==slots ||
        db.revisions().some(n=>n!==1) || !trace.saveIO) throw Error('ESS not committed '+JSON.stringify(stats));
    const digest=Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256',bytes)),
      v=>v.toString(16).padStart(2,'0')).join('');
    return {resume,player:player?controls.playerSummary(player):undefined,entry:route.result.entry,menu,previews,menus,closedAt:race?.result.closedAt,
      before,after:db.revisions(),saveBytes:bytes.length,digest,frames:rows.length,first:rows[0],last:rows.at(-1),
      inventoryFrame:inventory?rows[player.quest.controlsAt+inventory.checkpoints[0]-1]:undefined,
      ...(action && !inventory?{[action.name+'Frames']:action.checkpoints.map(n=>rows[player.quest.controlsAt+n-1])}:{}),
      saveOpens:trace.saveOpens,saveIO:trace.saveIO};
  } finally {sequence.close();db.close();}
}
