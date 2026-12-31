import {playMetrics} from './play-metrics.mjs';
import {assets} from './play-assets.mjs';
import {guardVoices,prisonVoice,scanVoice,warmPrisonAssets} from './host/prison_voice.mjs';
import {sceneDriver} from './host/scene_driver.mjs';
import {characterDraws} from './host/character_draws.mjs';
import {menuSettings,legacyMenu} from './host/menu_settings.mjs';
import {createRuntime} from './host/runtime.mjs';
import {mountReadOnly} from './vfs/readonly.mjs';
import {previewPlugins} from './vfs/plugins.mjs';
import {openProfile} from './vfs/profile_store.mjs';
import {openSaveStore} from './vfs/save_store.mjs';
import {display} from './gpu/display.mjs';
import {probeGraphics} from './gpu/probe.mjs';
import {shaderCompiler} from './gpu/shaders.mjs';
import {testPlugin} from '../tests/host/test_plugin.mjs';
import {unavailableBink} from '../tools/bink_fixture.mjs';
import '/vendor/d9wg.js';

const status=text=>postMessage({text});
let runtime;
const saveDialog={};
// A chain of scheduler.yield() continuations can outrank incoming input
// messages for seconds, even while presenting hundreds of frames per second.
// Queue a normal task so earlier mouse, keyboard and focus messages can run.
const frameTask=()=>{};
const yieldTask=()=>globalThis.scheduler?.postTask?.(frameTask,{priority:'user-visible'})??
  new Promise(resolve=>setTimeout(resolve,0));
async function run(canvas,graphics,device,mods,pace,ioWorker,ioWindow,engine,usePacks) {
  const config=await fetch('/profile').then(r=>r.json());
  const {files,layout,imports,assetVersion,modManager,packed}=config;
  if (!engine && !ioWorker && !pace && packed) {
    engine=ioWorker=usePacks=true;
    ioWindow=3;
    pace='unlimited';
  }
  if (usePacks && (!packed || !ioWorker || ioWindow!==3 || !engine || !pace))
    throw Error('Asset packs are unavailable. Check REOBLIVION_PACKS and the launch URL.');
  if (modManager) postMessage({modManager:true});
  const source=ioWorker?
    (await import('./worker-assets.mjs')).workerAssets(files,assetVersion,pace,2048,undefined,ioWindow,engine,usePacks?packed:undefined,config.sharedMusic===true):
    engine?
    (await import('./play-engine.mjs')).engineAssets(files,assetVersion,pace):
    pace?
    (await import('./play-pacing.mjs')).pacedAssets(files,fetch,2048,assetVersion,{profile:pace}):
    assets(files,fetch,2048,assetVersion);
  const cachedReads=engine && ioWorker && ioWindow===3;
  try {await play(canvas,graphics,device,mods,source,layout,imports,cachedReads,config);}
  finally {source.close?.();}
}

async function play(canvas,graphics,device,mods,source,layout,imports,cachedReads,config) {
  let mount,pluginPlan,saveKey,saveContext,lock;
  if (mods!==undefined) {
    status('Checking files and plugin order…');
    const [{resolveModLaunch},{createHash}]=await Promise.all([import('./mods/launch.mjs'),import('./mods/hash.mjs')]);
    ({mount,pluginPlan,saveKey,saveContext,lock}=await resolveModLaunch(source,mods,{createHash}));
  } else {
    // Keep the existing diagnostic installation and its saves unchanged.
    const plugin=testPlugin();
    mount=mountReadOnly([{id:'base',source},plugin.layer],1);
    pluginPlan=await previewPlugins(mount,[plugin.name,'Oblivion.esm']);
    saveKey='ReOblivion-local';
    saveContext=JSON.stringify(['tes4-1.0.228-cb6aa2fb',pluginPlan.ordered.map(p=>[p.key,p.provider])]);
  }
  status(source.loadEngine?'Reading the engine index…':'Connecting to the server…');
  let last=-1;
  function progress(bytes,total) {
    const percent=total?Math.floor(bytes*100/total):undefined;
    const step=percent??Math.floor(bytes/1048576);
    if (step===last) return;
    last=step;
    if (percent===100) status('Compiling WebAssembly…');
    else status('Loading WebAssembly · '+(percent===undefined?'':percent+'% · ')+(bytes/1048576).toFixed(1)+' MiB');
  }
  let wasmSha256,instance;
  if (source.loadEngine) {
    ({instance,wasmSha256}=await source.loadEngine(progress));
  } else {
    const response=await fetch('/game.wasm');
    if (!response.ok) throw Error(response.status===409?'The game is being updated. Try again shortly. If the memory layout changed, restart the local server.':'Wasm HTTP '+response.status);
    wasmSha256=response.headers.get('X-ReOblivion-Wasm');
    const total=response.headers.has('content-encoding')?0:Number(response.headers.get('content-length'));
    let received=0;
    const stream=response.body.pipeThrough(new TransformStream({
      transform(chunk,controller) {
        controller.enqueue(chunk);
        progress(received+=chunk.byteLength,total);
      }
    }));
    ({instance}=await WebAssembly.instantiateStreaming(new Response(stream,{headers:response.headers}),{}));
  }
  status('Loading saves and settings…');
  const w=instance.exports;
  const metrics=playMetrics(performance.now());
  const db=await openSaveStore(saveKey,saveContext,globalThis.indexedDB,savedAt=>postMessage({savedAt}));

  let settings;
  try {
    if (!lock) {
      saveDialog.change=async({deleteSave,importSave})=>{
        if (deleteSave) return db.deleteSave(deleteSave);
        const {prepareRestore}=await import('./vfs/player_backup.mjs');
        return db.importSave(await prepareRestore(importSave));
      };
      if (saveDialog.selection) {
        try {
          const {selectPlayerSave}=await import('./host/player_load.mjs');
          saveDialog.advance=await selectPlayerSave(db.saves,saveContext,saveDialog.selection);
          status('Loading selected save…');
        } catch (error) {
          postMessage({loadError:error.message});
        }
      }
      if (!saveDialog.advance) postMessage({playerSaveContext:saveContext});
      saveDialog.context=saveContext;
    }
    // The verified fingerprint includes game profile, save namespace, package
    // contents and order. Never share personal INI changes across mod sets.
    settings=await openProfile('tes4-1.0.228-cb6aa2fb:play:'+(lock?lock.fingerprint:'local'));
    if (lock) postMessage({profile:lock.config.id,plugins:lock.ordered.map(p=>p.name),fingerprint:lock.fingerprint});
    const backgroundPathing=config.backgroundPathing===true;
    const profile={mount,pluginPlan,baseGame:mods===undefined,defaultDisplay:true,saves:db.saves,cachedReads,existingIni:settings.existingIni,
      soundWindow:cachedReads && config.soundWindow!==false,
      backgroundPathing,
      async saveIni(bytes) {
        try {await settings.saveIni(bytes);}
        catch (error) {
          postMessage({settingsError:error.name==='QuotaExceededError'?'quota':
            error.message==='stale profile revision'?'conflict':'storage'});
          throw error;
        }
      }};
    await loop(canvas,graphics,device,w,layout,imports,profile,settings,source,metrics,wasmSha256,config,saveDialog);
  } finally {
    settings?.close();
    db.close();
  }
}

async function loop(canvas,graphics,device,w,layout,imports,profile,settings,source,metrics,wasmSha256,{batchPoll,mergePasses,asyncMusicStart,musicResume,musicTimer},panel={}) {
  const target=display(device,canvas,{batch:true,fixedBatch:true,mergePasses:mergePasses===true});
  target.shaders=shaderCompiler(globalThis.D3D9ShaderPipeline,device);
  let voiceLock,voiceCache,prisonAssets;
  const voiceCPU=profile.baseGame?new Uint32Array(w.memory.buffer,w.regs(),9):null;
  const soundProfile={onVoiceLock:voiceCPU?lock=>{voiceLock=lock;}:undefined,
    lateVoiceReturnVA:0x6962ae,asyncMusicStart:asyncMusicStart===true,
    emit:audio=>postMessage({audio},audio.pcm?[audio.pcm.buffer]:[]),
    music:music=>postMessage({music},music.bytes?[music.bytes.buffer]:[])};
  let saveOptions,menuBlock;
  profile.bindMenuSettings=save=>{saveOptions=save;};
  const driver=profile.baseGame?sceneDriver(w,()=>scene):w;
  const rt=runtime=createRuntime(driver,{layout,imports,profile,
    graphicsProfile:{...graphics,cube:true,enhancedShaders:true},soundProfile,services:[unavailableBink(w,imports).provider]});
  let resume,musicTurns;
  if (musicResume===true && rt.serviceMusic && globalThis.scheduler?.postTask && globalThis.TaskController) {
    const helper=await import('./host/music_resume.mjs');
    resume=helper.musicResume(globalThis.scheduler);
    if (source.pollMusicPage) {
      musicTurns=helper.musicFrameTurns();
      rt.serviceMusic.onRead=()=>{musicTurns.reset();resume.ready();};
    } else rt.serviceMusic.onRead=resume.ready;
  }
  if (batchPoll===true && rt.continuousBatch && rt.constantBatch) {
    // This display reads its device-loss flag without touching guest state.
    // Pin the reader, not the value. Other display methods remain replaceable.
    Object.defineProperty(target,'lost',{writable:false,configurable:false});
    rt.attachDisplay(target,{constantReadOnly:true});
  } else rt.attachDisplay(target);
  const checkOptions=menuSettings({view:rt.view,saveOptions,display:target});
  const scene=profile.baseGame?characterDraws(w,rt,target):null;
  let swapped=false,lastYield=performance.now();
  const present=target.present;
  target.present=()=>{
    const code=present();
    if (!code) {scene?.present();metrics.present(performance.now(),source.receivedBytes());swapped=true;}
    return code;
  };
  const batcher=batchPoll===true || scene?(await import('./play-poll.mjs')).batchPoll(rt):null;
  let polls=batchPoll===true?batcher:null,openingCell=false;
  if (!panel.advance) status('Starting the game…');
  for (let i=0;;i++) {
    const stop=polls?polls.next(i):rt.poll(65536);
    if (polls) i+=polls.count-1;
    if (openingCell && stop.reason==='budget' && (stop.pc===0x69a777 || stop.pc===0x69a785)
        && voiceCPU[8]===stop.pc) scanVoice(voiceCPU,rt.guest);
    if (voiceLock) {
      const lock=voiceLock;
      voiceLock=undefined;
      if (openingCell && stop.handled) await prisonVoice(voiceCPU,rt.guest,lock,globalThis,voiceCache);
    }
    if (stop.reason==='io') {
      const begin=performance.now();
      await stop.ready;
      metrics.wait(performance.now()-begin,stop.wake??stop);
    } else if (!stop.handled && !stop.blocked && stop.reason!=='budget') {
      if (scene?.resume(stop)) continue;
      // The pinned engine also omits hkMouseSpringAction. Load on the
      // first virtual call, then let the module dispatch its exact PCs.
      // This includes the continuation after the game grows the array.
      if (stop.reason==='unmapped' && !menuBlock &&
          (stop.pc===0x7dc610 || stop.pc===0x76e320 || stop.pc===0x76e250 || stop.pc===0x76e2a0 ||
           stop.pc===0x84ce9d || stop.pc===0x84ce96 || stop.pc===0x58e560 || (stop.pc>=0x5d0d6f && stop.pc<=0x5d1bb0))) {
        menuBlock=await legacyMenu(w);
      }
      if (stop.reason==='unmapped' && menuBlock && w.pc()===stop.pc && menuBlock(w.regs(),w.guest())) continue;
      let saved;
      if (stop.reason==='unmapped' && wasmSha256) {
        const {pc,site,reason}=stop;
        const ok=await fetch('/unmapped',{method:'POST',body:JSON.stringify({pc,site,reason,wasmSha256}),
          signal:AbortSignal.timeout(2000)}).then(r=>r.ok,()=>false);
        saved=ok?'Stop location recorded':'Could not record the stop location';
      }
      throw Error([stop.reason,stop.symbol,stop.detail,'0x'+stop.pc?.toString(16),stop.site?.toString(16),saved].filter(Boolean).join(' · '));
    }
    if (swapped) {
      rt.saves?.endFrame();
      // Present has drained the encoder and counted the final poll.
      // Switch both policies only between frames and restore the
      // launch configuration when leaving the opening cell.
      if (scene && openingCell!==scene.active()) {
        openingCell=scene.active();
        voiceCache=openingCell && profile.cachedReads?guardVoices(source):undefined;
        if (openingCell && profile.cachedReads) prisonAssets??=warmPrisonAssets(source);
        void voiceCache?.warm('taunt');
        // A restored game can start mid-conversation without a prior line.
        if (panel.selection) void voiceCache?.warm('arrival');
        if (mergePasses!==true) target.setMergePasses(openingCell);
        if (batchPoll!==true) polls=openingCell?batcher:null;
      }
      if (panel.advance) {
        const result=panel.advance(rt);
        if (result) {
          panel.advance=undefined;
          postMessage({playerSaveContext:panel.context,loaded:result==='loaded',
            loadError:result==='timeout'?'Could not load this save automatically. Try again.':undefined});
        }
      }
      const saving=checkOptions();
      if (saving) {
        try {await saving;}
        catch (error) {
          // saveIni already notified the page. Keep playing with this session's values.
          if (error.name!=='QuotaExceededError' && error.message!=='stale profile revision') throw error;
        }
      }
    }
    if (swapped || !(i%2048)) {
      // Finish any open save before exposing the list or allowing a restart.
      if (panel.id && !profile.saves.stats().writers) {
        postMessage({savePanel:panel.id});
        await new Promise(resolve=>{panel.resume=resolve;});
        lastYield=performance.now();
      }
      const now=performance.now(),row=metrics.sample(now,source);
      if (row) postMessage({...row,iniRevision:settings.revision,pc:w.pc().toString(16)});
      if (swapped || now-lastYield>16) {
        swapped=false;
        const reading=rt.serviceMusic?.();
        const begin=performance.now();
        // A buffered shared read may finish before its message is scheduled.
        // Always yield once, and keep normal tasks for slow or low-lead reads.
        if (reading && resume) {
          const buffered=musicTimer===true && rt.serviceMusic.buffered();
          if (musicTurns?.take(source,buffered,begin)) await yieldTask();
          else await resume.park(buffered?globalThis:undefined);
        }
        else if (reading && globalThis.scheduler?.postTask) await scheduler.postTask(()=>{},{priority:'background'});
        else await yieldTask();
        lastYield=performance.now();
        metrics.yield(lastYield-begin);
      }
    }
  }
}

self.onmessage=({data})=>{
  if (data.canvas && data.mods===undefined) saveDialog.selection=data.selection;
  if (data.canvas) probeGraphics(navigator.gpu,(g,d)=>run(data.canvas,g,d,data.mods,data.pace,data.ioWorker,data.ioWindow,data.engine,data.usePacks))
    .catch(e=>postMessage({error:String(e),stack:e.stack?.slice(0,400)}));
  else if (data.input) {
    if (!saveDialog.advance) runtime?.receiveInput(data.input);
  } else if (data.deleteSave || data.importSave) {
    if (saveDialog.id!==data.id || !saveDialog.resume || !saveDialog.change)
      return data.reply.postMessage({error:'Reopen Saves and try again.'});
    saveDialog.change(data).then(leaf=>data.reply.postMessage({leaf}),
      error=>data.reply.postMessage({error:error.message}));
  } else if (data.savePanel!==undefined) {
    saveDialog.id=data.savePanel;
    saveDialog.resume?.();
    saveDialog.resume=undefined;
  }
};
