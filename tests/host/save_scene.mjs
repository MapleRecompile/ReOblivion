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
import {presentWindow} from '../../tools/perf/metrics.mjs';

// Drive the actual menu on both launches. Only the origin's IndexedDB
// and the disposable engine/page caches survive the Chrome restart.
export async function saveScene(w,config,mount,plugin,graphicsProfile,device,canvas,target,transfers,exterior) {
  const {layout,imports,restored:resume}=config,heap=layout.regions.heap;
  const pluginPlan=await previewPlugins(mount,[plugin.name,'Oblivion.esm']);
  const context=JSON.stringify(['tes4-1.0.228-cb6aa2fb',pluginPlan.ordered.map(p=>[p.key,p.provider])]);
  const db=exterior?await exterior.open(context):await openSaveStore('tes4-1.0.228:acceptance',context);
  const {saves}=db,before=db.revisions(),trace={sceneSwaps:0};
  const controls=config.player?await import('../../tools/player_input.mjs'):null;
  const quick=config.quicksave,slots=quick?2:1;
  const inventory=config.inventory?(await import('../../tools/inventory_input.mjs')).inventoryRoute():null;
  let action=inventory;
  if (config.perspective) action=(await import('../../tools/perspective_input.mjs')).perspectiveRoute();
  if (config.contact) action=(await import('../../tools/contact_input.mjs')).contactRoute();
  if (config.pickup) action=(await import('../../tools/pickup_input.mjs')).pickupRoute();
  const dialogue=config.dialogue?(await import('../../tools/dialogue_input.mjs')).emperorDialogue():null;
  if (config.gate) action=(await import('../../tools/gate_input.mjs')).gateRoute(audio=>
    postMessage({audio},audio.pcm?[audio.pcm.buffer]:[]),exterior?.options??{dialogue});
  const player=controls?.playerRoute({resume,quick,action});
  // Continuing outside still has a black loading fade at the first swap.
  // Compare the first player sample and all subsequent checkpoints instead.
  const sequence=sceneSequence(device,dialogue || exterior?.returns?8240:exterior?.cross?2800:exterior?1024:player?480:120,2,true,exterior?.restart?86:1,config.extent);
  const pending=new Set(),times=[];
  const tracked={...mount,readAt(...args) {
    const read=mount.readAt(...args);
    pending.add(read);
    read.then(()=>pending.delete(read),()=>pending.delete(read));
    return read;
  }};
  try {
    if (exterior) exterior.check(db,before);
    else if (db.recovered.length || before.length!==(resume?slots:0) || before.some(n=>n!==1) || saves.list().length!==before.length)
      throw Error('unexpected initial ESS generations');
    const graph=config.gate?null:unavailableGraph(new Uint8Array(w.memory.buffer,w.guest(),w.capacity()),layout,()=>trace.sceneSwaps);
    if (config.gate) action.soundProfile.music=music=>postMessage({music},music.bytes?[music.bytes.buffer]:[]);
    const race=resume?null:raceRoute(w,heap,true);
    const menuExtent=config.extent && resume?config.extent:undefined;
    const tileCenter=menuExtent?(await import('../../tools/dialogue_input.mjs')).tileCenter:undefined;
    const route=newGameRoute(w,heap,race,{resume,menuExtent,tileCenter});
    const rt=createRuntime(route.driver,{layout,imports,soundProfile:action?.soundProfile,graphicsProfile:{...graphicsProfile,cube:true},
      profile:{mount:tracked,pluginPlan,saves,cachedReads:config.cachedReads===true,
        soundWindow:config.ioWorker && config.ioWindow===3 && config.soundWindow!==false},
      services:[unavailableBink(w,imports).provider,...(config.gate?[]:[graph.provider,route.provider])]});
    rt.attachDisplay(target);
    const mem=new DataView(rt.guest.buffer,rt.guest.byteOffset,rt.guest.byteLength);
    const word=at=>mem.getUint32(at,true);
    const observe=saveTrace(trace,rt.guest,word,exterior?.returns),bound=mainMenuRun(rt.guest,heap);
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
      if (++presents>(dialogue || exterior?.returns?9000:exterior?.cross?3400:1024)) throw Error('scene presentation limit');
      if (exterior?.restart && !scene && presents%50===0) exterior.progress(presents,true);
      if (scene) {
        const frame=++trace.sceneSwaps;
        if (dialogue || exterior) times.push(performance.now());
        sequence.capture([target.colorTexture(),canvas.getContext('webgpu').getCurrentTexture()],
          {presents,draws,programs,frame},player && frame===player.stopFrame(),
          exterior?exterior.checkpoint(frame-player.quest.controlsAt,programs,frame):action?.checkpoints.includes(frame-player.quest.controlsAt));
        swapped=true;
      } else if (!loading && draws && bound()) {
        route.present(rt,++menu,draws);
      }
      draws=programs=0;
      return 0;
    };
    // The opening conversation alone can take the run beyond 200M host
    // calls. Keep startup bounded, then detect a stall between Presents.
    let deadline=200000000,stage;
    // Outdoor Continue loads the world before the first scene draw.
    // Reset the stall detector on loading-screen Presents as well.
    let previousPresent=0,lastYield=performance.now();
    for (let i=0;;i++) {
      if (exterior?.restart && presents!==previousPresent) {
        previousPresent=presents;
        deadline=i+100000000;
      }
      if (i>=deadline) throw Error('scene step limit '+JSON.stringify({resume,presents,
        frame:trace.sceneSwaps,stage:action?.stages?.at(-1),dialogue:dialogue?.events.at(-1)}));
      const stop=rt.step(65536);
      if (stop.symbol?.startsWith('kernel32.dll!')) observe(stop);
      player?.observe(rt,stop);
      if (swapped) {
        if (dialogue) deadline=i+5000000;
        if (exterior) deadline=i+100000000;
        route.scenePresent(rt,trace.sceneSwaps);
        player?.present(rt,trace.sceneSwaps);
        if (dialogue) {
          const cg=action.stages.at(-1)?.cg;
          if (cg && (cg!==stage || action.checkpoints.at(-1)===trace.sceneSwaps-player.quest.controlsAt ||
              trace.sceneSwaps%500===0)) {
            stage=cg;
            const body=[Number(!!resume),trace.sceneSwaps,cg,action.checkpoints.length-3].join(' ');
            fetch('/progress',{method:'POST',body}).catch(()=>{});
          }
        }
        if (exterior && trace.sceneSwaps%50===0) exterior.progress(trace.sceneSwaps);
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
      if (stop.reason==='io') {
        const start=exterior && performance.now();
        await stop.ready;
        if (exterior) exterior.wait(performance.now()-start);
      } else if (!stop.handled && !stop.blocked && stop.reason!=='budget')
        throw Error(JSON.stringify({resume,menu,presents,frame:trace.sceneSwaps,pc:stop.pc?.toString(16),
          reason:stop.reason,symbol:stop.symbol,site:stop.site?.toString(16),detail:stop.detail}));
      // Match the playable worker even while loading, before scene swaps
      // start. Resolved file promises alone do not service music timers.
      if (exterior && (swapped || !(i%2048) && performance.now()-lastYield>16)) {
        const reading=rt.serviceMusic?.();
        if (reading) await scheduler.postTask(()=>{},{priority:'background'});
        else await scheduler.yield();
        lastYield=performance.now();
      }
      swapped=false;
    }
    while (pending.size) await Promise.all(pending);
    const {rows}=await sequence.finish();
    const base=Number(heap.startVA),size=Number(heap.endVA)-base;
    const menus=menuSnapshot(rt.guest,[{base,size}],true).map(m=>m.menuId);
    const table=word(0xabee6c);
    if (!table || mem.getUint16(0xabee72,true)<=35 || !word(table+12) || !menus.includes(1004) ||
        [1001,1036].some(id=>word(table+4*(id-1001))) || (!resume && !race.result.closedAt))
      throw Error('missing HUD '+menus);
    if (exterior) {
      controls.playerSummary(player);
      let samples;
      if (config.soakSeconds) {
        const {soak,checkSoakWalk}=await import('./exterior_soak.mjs');
        checkSoakWalk(exterior.options.detour.record);
        Object.assign(target,{present,readTarget,drawIndexed,drawProgrammable});
        samples=await soak({rt,device,canvas,target,source:exterior.source,memory:exterior.memory,
          audio:action.audio,seconds:config.soakSeconds,frameIO:config.frameIO,
          pair:config.pairedSoak?{driver:route.driver,w,reverse:config.reversePair}:undefined});
        while (pending.size) await Promise.all(pending);
      }
      return exterior.finish({before,after:db.revisions(),rows,times,origin:player.quest.controlsAt,
        trace,menus,entry:route.result.entry,soak:samples,audio:action.audio});
    }
    const auto=saves.stat(saveDir+'\\autosave.ess'),stats=saves.stats();
    const bytes=saves.read(saveDir+(quick?'\\quicksave.ess':'\\autosave.ess'));
    if (stats.writers || stats.files!==slots || !auto?.bytes || !bytes?.length ||
        bytes.length+(quick?auto.bytes:0)!==stats.used || db.revisions().length!==slots ||
        db.revisions().some(n=>n!==1) || !trace.saveIO) throw Error('ESS not committed '+JSON.stringify(stats));
    const digest=Array.from(new Uint8Array(await crypto.subtle.digest('SHA-256',bytes)),
      v=>v.toString(16).padStart(2,'0')).join('');
    const result=player?controls.playerSummary(player):undefined;
    let timing;
    if (dialogue) {
      const origin=player.quest.controlsAt,events=dialogue.events;
      timing={
        gameplay:presentWindow(times,transfers,origin,rows.length),
        conversation:presentWindow(times,transfers,origin+events[0].n,origin+events.at(-1).n)
      };
    }
    return {resume,player:result,timing,entry:route.result.entry,menu,previews,menus,closedAt:race?.result.closedAt,
      before,after:db.revisions(),saveBytes:bytes.length,digest,frames:rows.length,first:rows[0],last:rows.at(-1),
      inventoryFrame:inventory?rows[player.quest.controlsAt+inventory.checkpoints[0]-1]:undefined,
      ...(action && !inventory?{[action.name+'Frames']:action.checkpoints.map(n=>rows[player.quest.controlsAt+n-1])}:{}),
      saveOpens:trace.saveOpens,saveIO:trace.saveIO};
  } finally {sequence.close();db.close();}
}
