import {sha256} from '/vendor/sha2.js';
import {bytesToHex} from '/vendor/utils.js';
import {streamedClient} from '../../web/r2/client.mjs';
import {verifyWinMain} from './winmain.mjs';
import {ioMetrics,transferTimeline} from '../../tools/perf/metrics.mjs';

async function verify(config,graphicsProfile,device) {
  const {layout,imports,file,engine,assets,archive,loadIcon,throughWindow,devices,graphics}=config;
  const canvas=config.display?new OffscreenCanvas(1,1):undefined;
  const target=canvas?(await import('../../web/gpu/display.mjs')).display(device,canvas,{batch:!config.sceneImmediate}):undefined;
  const createTexture=target?.createTexture;
  const verifyUpload=!config.restartSave && config.texture?(await import('./guest_texture.mjs')).captureUpload(target,device,!!config.raceClosed):undefined;
  const verifyDraws=!config.restartSave && config.draws?(await import('./guest_texture.mjs')).captureDraws(target,device,config.layers,config.firstFrame?canvas:null):undefined;
  const verifyTargets=!config.restartSave && config.targets?(await import('./guest_texture.mjs')).captureTargets(target,device):undefined;
  if (config.programs) {
    await import('/vendor/d9wg.js');
    const {shaderCompiler}=await import('../../web/gpu/shaders.mjs');
    target.shaders=shaderCompiler(globalThis.D3D9ShaderPipeline,device);
  }
  const plugin=config.plugin?(await import('./test_plugin.mjs')).testPlugin({records:config.override}):null;
  const events=[];
  let arrivedBytes=0;
  const start=performance.now();
  const timeline=config.sceneFrames?transferTimeline(start):null;
  const {instance,mount,assetsStats,flushAssets}=await streamedClient({
    base:location.origin,engine,assets,layers:plugin?[plugin.layer]:[],
    loadZstd:async()=> (await import('/vendor/zstd.mjs')).default(),
    createHash() {
      const hash=sha256.create();
      return {update:bytes=>hash.update(bytes),digest:()=>bytesToHex(hash.digest())};
    },
    transportOptions:{pacing:{profile:'balanced'},
      onTransfer(kind,bytes){
        if (kind==='arrival') arrivedBytes+=bytes;
        const event={at:performance.now(),kind,bytes};
        events.push(event);
        timeline?.transfer(event);
      }}
  });
  const compiled=performance.now();
  if (assetsStats().cachedBytes!==0) throw Error('eager data fetch');
  if (config.restartSave) {
    const {saveScene}=await import('./save_scene.mjs');
    const run=await saveScene(instance.exports,config,mount,plugin,graphicsProfile,device,canvas,target,events);
    await flushAssets();
    const end=performance.now();
    const {arrived,requested,peakInFlightBytes,inFlightBytes}=ioMetrics({io:{events,dropped:0},start,end});
    if (inFlightBytes || requested.bytes!==arrived.bytes || target.lost() || canvas.width!==640 || canvas.height!==480)
      throw Error('streaming or display mismatch');
    target.close();
    return {...run,io:{arrived,peakInFlightBytes,engineMs:Math.round(compiled-start),runMs:Math.round(end-compiled)},
      gpu:{bc:graphicsProfile.bc,fallback:graphicsProfile.fallback},disk:assetsStats().disk};
  }
  const probe=loadIcon?await import('./archives.mjs'):archive?await import('./archive.mjs'):null;
  let firstResult;
  let sceneDepth,sceneTargets;
  const afterFrame=async()=>{
    firstResult=await verifyDraws();
    if (config.sceneStrip) {
      sceneDepth=await (await import('./guest_texture.mjs')).verifyDepth(target,device);
      sceneTargets=await verifyTargets();
    }
  };
  const personal=config.restartProfile?
    await (await import('../../web/vfs/profile_store.mjs')).openProfile('tes4-1.0.228:acceptance'):null;
  const revision=personal?.revision;
  if (personal && (revision!==(config.restored?2:0) || !!personal.existingIni!==config.restored))
    throw Error('unexpected initial profile revision '+revision);
  const race=config.raceName || config.raceDone?(await import('../../tools/race_input.mjs')).raceRoute(
    instance.exports,layout.regions.heap,config.raceDone,config.hudFrames>0):null;
  const newGame=config.newGame?(await import('../../tools/new_game_input.mjs')).newGameRoute(
    instance.exports,layout.regions.heap,race):null;
  let loadingStart;
  function markLoading() {
    loadingStart={at:performance.now(),offset:events.length,bytes:arrivedBytes};
  }
  function sampleLoading(at=performance.now()) {
    return {atUs:Math.round((at-loadingStart.at)*1000),bytes:arrivedBytes-loadingStart.bytes};
  }
  const observed=timeline?{...mount,readAt(...args) {
    timeline.read(performance.now());
    return mount.readAt(...args);
  }}:mount;
  const menuFrame=config.menuFrame?(await import('./menu_frame.mjs')).menuFrame(
    instance.exports,layout,device,canvas,target,createTexture,observed,newGame?125:config.gameplay?155:config.options?55:config.menuRun?120:1,undefined,config.restored,newGame,config.loadingStrips?{start:markLoading,sample:sampleLoading,assets:config.loadingAssets,scene:config.sceneStrip,list:config.sceneList,pass:config.scenePass,drawCount:config.sceneDraws,presentScene:config.scenePresent,sceneFrames:config.sceneFrames,sceneTiming:config.sceneTiming,sceneCosts:config.sceneCosts,raceClosed:config.raceClosed,hudFrames:config.hudFrames}:null):null;
  const result=devices || graphics?await (await import('./input_boundary.mjs')).verifyInput(
    instance.exports,layout,imports,menuFrame?.mount??mount,{personal,throughAudio:true,graphicsProfile:config.raceClosed?{...graphicsProfile,cube:true}:graphicsProfile,target,verifyUpload,renderer:config.renderer,
      facegen:config.facegen,thread:config.thread,runWorker:config.runWorker,loadShaders:config.loadShaders,environment:config.environment,effects:config.effects,programs:config.programs,targets:config.targets,diagnoseIntro:config.diagnoseIntro,loadingMenu:config.loadingMenu,lighting:config.lighting,draws:config.draws,layers:config.layers,firstFrame:config.firstFrame,atmosphere:config.atmosphere,clouds:config.clouds,havok:config.havok,world:config.world,plugin,motion:config.motion,forms:config.forms,meshFields:config.meshFields,afterFrame,menuFrame})
    :loadIcon?await probe.verifyArchives(instance.exports,layout,imports,mount,true,throughWindow)
    :archive?await probe.verifyArchive(instance.exports,layout,imports,mount)
    :await verifyWinMain(instance.exports,layout,imports,{mount},file.sha256);
  if (personal) {
    if (personal.revision!==(config.restored?3:2)) throw Error('profile commit failed '+personal.revision);
    menuFrame.result.revisions=[revision,personal.revision];
    personal.close();
  }
  const end=performance.now();
  const {arrived,requested,peakInFlightBytes,inFlightBytes}=ioMetrics({io:{events,dropped:0},start,end});
  if (inFlightBytes || requested.bytes!==arrived.bytes) throw Error('transfer accounting');
  if (loadingStart) {
    const {at,offset}=loadingStart;
    const loading=ioMetrics({io:{events:events.slice(offset),dropped:0},start:at,end});
    if (loading.inFlightBytes || loading.requested.bytes!==loading.arrived.bytes)
      throw Error('loading transfer accounting');
    menuFrame.result.loading.io={arrived:loading.arrived,peakInFlightBytes:loading.peakInFlightBytes,
      elapsedMs:Math.round(end-at)};
  }
  const before=events.length;
  const warm=config.restored?[]:[[file.path,file.bytes]];
  if (archive) warm.push(['Data/Oblivion.esm',plugin?(result.masterEnd??result.masterBytes):764]);
  if (plugin) warm.push(['Data/'+plugin.name,plugin.bytes.length]);
  if (loadIcon) warm.push(...probe.archives.map(a=>[a.path,a.bytes]));
  else if (archive) warm.push([probe.meshes,262144]);
  if (config.loadShaders) warm.push(['Data/Shaders/shaderpackage002.sdp',result.shaderBytes]);
  if (config.environment) warm.push(['Data/Oblivion - Textures - Compressed.bsa',20480,result.ddsOffset]);
  if (config.effects) for (const [offset,n] of [[666501905,512],[665764864,512],[666167085,35328],[665848401,27648]])
    warm.push(['Data/Oblivion - Textures - Compressed.bsa',n,offset]);
  if (config.restartProfile || config.sceneStrip) await flushAssets();
  const stats=assetsStats();
  const cache=archive?{assetCacheBytes:stats.cachedBytes,assetDecodedBytes:stats.decodedBytes,
    assetRestores:stats.restores}:{};
  if (config.restartProfile || config.sceneStrip) cache.assetDisk=stats.disk;
  if (config.sceneStrip) cache.assetStoredBytes=stats.storedBytes;
  if (config.facegen) warm.push(['Data/Oblivion - Misc.bsa',result.archiveReadBytes,result.archiveOffset]);
  if (config.atmosphere) warm.push(['Data/Oblivion - Meshes.bsa',result.meshBytes,685478637]);
  if (config.clouds) warm.push(...config.cloudReads);
  if (config.loadingMenu) warm.push(...config.menuReads);
  for (const [path,count,offset=0] of warm) {
    const handle=mount.open(path);
    try { await mount.readAt(handle,offset,count); } finally { mount.close(handle); }
    if (events.length!==before) throw Error('repeated transfer '+JSON.stringify({
      path,count,offset,disk:stats.disk,arrived:arrived.bytes,scene:menuFrame?.result.scene
    }));
  }
  if (archive) cache.warmRestores=assetsStats().restores-stats.restores;
  if (config.sceneStrip) {
    const disk=assetsStats().disk;
    cache.warmDiskBytes=disk.restoredBytes+disk.restoredIndexBytes-stats.disk.restoredBytes-stats.disk.restoredIndexBytes;
  }
  const gpu=graphicsProfile?{gpu:{bc:graphicsProfile.bc,fallback:graphicsProfile.fallback}}:{};
  if (verifyUpload) gpu.gpu.verifiedGuestBytes=result.uploadedBytes;
  if (config.raceClosed) gpu.gpu.verifiedCubeFaces=verifyUpload.faces;
  if (verifyDraws) Object.assign(gpu.gpu,firstResult??await verifyDraws());
  if (config.lighting) gpu.gpu.depthSamples=sceneDepth??await (await import('./guest_texture.mjs')).verifyDepth(target,device);
  if (verifyTargets) gpu.gpu.targetSamples=sceneTargets??await verifyTargets();
  if (canvas) {
    if (canvas.width!==640 || canvas.height!==480 || target.lost()) throw Error('guest display mismatch');
    target.close();
  }
  return {result,menuFrame:menuFrame?.result,...cache,...gpu,io:{arrived,peakInFlightBytes,
    ...(timeline?{timeline:timeline.finish(loadingStart.at,end),requested}:{}),engineMs:Math.round(compiled-start),
    startupMs:Math.round(end-compiled),warmReadBytes:0}};
}
try {
  const config=await (await fetch('/profile')).json();
  if (config.graphics) {
    const {probeGraphics}=await import('../../web/gpu/probe.mjs');
    postMessage(await probeGraphics(navigator.gpu,(profile,device)=>verify(config,profile,device)));
  } else postMessage(await verify(config));
} catch (e) { postMessage({error:String(e).slice(0,500)}); }
