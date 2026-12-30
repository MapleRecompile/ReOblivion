import {attachInput} from './input.mjs';
import {audioOutput} from './audio.mjs';
import {musicOutput} from './music.mjs';

const $=selector=>document.querySelector(selector),canvas=$('canvas'),loading=$('#loading');
const mode=/^#(?:(unlimited|economy|balanced(?:-recovery|-audio)?|fast)(?:-(io3?))?|(io3?))$/.exec(location.hash);
const engine=/^#(unlimited|economy|balanced(?:-audio)?|fast)-engine(?:-(io3)(-packed)?)?$/.exec(location.hash);
// Older bookmarks still select the same engine, pack and I/O paths.
const pace=engine || mode?.[1]?'unlimited':undefined,io=engine?.[2]??mode?.[2]??mode?.[3];
const ioWorker=!!io,ioWindow=io==='io3'?3:1;
const suffix=mode||engine?location.hash:'';
if (suffix) $('#manage').href+=suffix;
const worker=new Worker('/web/play-worker.mjs',{type:'module'});
const log=m=>fetch('/status',{method:'POST',body:m}).catch(()=>{});
const context=new AudioContext(),master=context.createGain();
master.gain.value=1;
master.connect(context.destination);
const audio=audioOutput(context,master),music=musicOutput(context,master);
const sound=$('#sound');
let muted=false;
// Autoplay may leave resume() pending until a user gesture. Volume changes
// must take effect immediately, even while the audio clock is suspended.
function resumeAudio() {
  if (context.state!=='running') context.resume().catch(e=>log('audio: '+e.message));
}
sound.onclick=()=>{
  muted=!muted;
  const volume=muted?0:1;
  if (context.state==='running') master.gain.setTargetAtTime(volume,context.currentTime,0.005);
  else master.gain.setValueAtTime(volume,context.currentTime);
  sound.textContent=muted?'Unmute':'Mute';
  resumeAudio();
};
const audioGestures=['pointerdown','keydown','click'];
function unlockAudio(event) {
  if (event.target!==sound && !muted) resumeAudio();
}
for (const type of audioGestures) document.addEventListener(type,unlockAudio,true);
const input=attachInput(canvas,event=>worker.postMessage({input:event}));
canvas.addEventListener('keydown',e=>{if (e.code==='Tab') e.preventDefault();});
canvas.onclick=()=>{
  if (!document.pointerLockElement) Promise.resolve(input.requestPointerLock()).catch(()=>{});
};
$('#full').onclick=()=>canvas.requestFullscreen();
function fail(message) {
  $('#saves').hidden=true;
  if ($('#save-panel').open) $('#save-panel').close();
  $('#error').textContent='Game stopped · '+message;
  loading.hidden=true;
  log(message);
  for (const type of audioGestures) document.removeEventListener(type,unlockAudio,true);
  input.detach();
  audio.close();music.close();worker.terminate();
}
worker.onerror=e=>fail(e.message||'Failed to load the game worker');
let previous=0,loadingSave=false;
worker.onmessage=({data})=>{
  if (data.error) return fail(data.error+' '+(data.stack??''));
  try {
    if (data.audio) return audio.receive(data.audio);
    if (data.music) return music.receive(data.music);
  } catch (e) {
    $('#error').textContent='Audio error · '+e.message;
    log('audio: '+e.message);
    return;
  }
  if (data.settingsError) {
    const reason=data.settingsError==='quota'?'Your browser is out of storage space.':
      data.settingsError==='conflict'?'Settings changed in another tab. Reload this page.':'Your browser could not save the changes.';
    $('#error').textContent='Settings not saved · '+reason;
    return;
  }
  if (data.modManager) $('#manage').hidden=false;
  if (data.loaded || data.loadError) {
    loadingSave=false;
    loading.hidden=true;
    if (data.loadError) $('#error').textContent=data.loadError;
  }
  if (data.savedAt) $('#saved-at').textContent=' · Saved at '+new Date(data.savedAt).toLocaleTimeString();
  if (data.playerSaveContext && location.search!=='?mods=1') {
    const button=$('#saves');
    button.hidden=false;
    button.onclick=async()=>{
      button.disabled=true;
      try {
        const {openSaves}=await import('./play-saves.mjs');
        button.disabled=false;
        openSaves(worker,data.playerSaveContext);
      } catch (error) {
        button.disabled=false;
        $('#error').textContent='Could not open saves · '+error.message;
      }
    };
  }
  if (data.profile) {
    const label=$('header small');
    label.textContent='1.0.228 · '+data.profile+' · '+data.plugins.length+(data.plugins.length===1?' plugin':' plugins');
    label.title=data.plugins.join('\n');
    label.dataset.fingerprint=data.fingerprint;
  }
  if (data.text) {loading.textContent=data.text;log(data.text);}
  if (data.frames!==undefined) {
    const now=performance.now(),mib=n=>(n/1048576).toFixed(1);
    const status=$('#status'),{underruns}=music.stats();
    status.title='Assets '+mib(data.received)+' MiB · Cached pages '+data.pages+' · Music underruns '+underruns;
    if (data.iniRevision!==undefined) status.title+='\nSettings revision '+data.iniRevision;
    if (data.ioWorker) {
      const io=data.ioWorker;
      status.title+='\nI/O worker · Pages '+io.responses+' · Transferred '+mib(io.transferred)+
        ' MiB · Pending '+io.pending+' · Errors '+io.errors;
    }
    if (data.readWindow) {
      const {width,batches,overlapped}=data.readWindow;
      status.title+='\nParallel reads up to '+width+' pages · Batches '+batches+' · Multiple cache misses '+overlapped;
    }
    if (data.resident) status.title+='\nDirect memory reads '+data.resident.reads+' · '+mib(data.resident.bytes)+' MiB';
    if (data.pace) {
      const p=data.pace;
      status.title+='\nPeak requests in 1 s '+mib(p.requestPeak1s)+' MiB · HTTP cache '+mib(p.cachedBytes)+' MiB';
      if (p.packed) {
        const disk=p.packed.disk;
        status.title+='\nAsset packs · Cached pages '+(disk?.restoredPages??0)+' · Cached indexes '+(disk?.restoredIndexes??0);
      }
      if (p.disk) status.title+=' · Disk cache '+mib(p.disk.bytes)+' MiB';
      if (data.pageNetworkBytes!==undefined) status.title+='\nAsset downloads '+mib(data.pageNetworkBytes)+' MiB';
      if (p.engine) status.title+='\nWasm size '+mib(p.engine.raw)+' MiB · Requested '+mib(p.engine.requested)+
        ' MiB · Cached '+mib(p.engine.cached)+' MiB';
    }
    if (data.worst) {
      const {ms,waitMs,yieldMs,received,wake}=data.worst;
      status.title+='\nFrames over the 60 FPS budget · '+data.overBudget+' of the last '+data.intervals+
        ' · P99 '+data.p99Ms+' ms\nSlowest frame '+ms+' ms · Async wait '+waitMs+' ms · Yield time '+yieldMs+
        ' ms · Received '+(received/1024).toFixed(1)+' KiB';
      if (wake) status.title+='\nLongest wait '+wake.ms+' ms · Wake source '+wake.symbol+
        (wake.site==null?'':' · 0x'+wake.site.toString(16))+(wake.thread?' · Thread '+wake.thread:'');
    }
    if (data.low1Fps!=null) status.title+='\n1% low over the last '+data.intervals+' frames · '+data.low1Fps+' FPS';
    if (data.last10sFps!=null) status.title+='\nLast 10 s · '+data.last10sFps+
      ' FPS · Lowest 10 s average '+data.worst10sFps+' FPS (including loading)';
    if (data.frames) {
      loading.hidden=!loadingSave;
      const latency=data.p95Ms===null?'':' · P95 '+data.p95Ms+' ms';
      const rate=data.networkBytesPerSecond===undefined?'Read '+mib(data.bytesPerSecond):
        'Download '+mib(data.networkBytesPerSecond);
      status.textContent=data.fps+' FPS'+latency+' · '+rate+' MiB/s';
    } else status.textContent='Loading · '+Math.floor(now/1000)+' s · '+mib(data.received)+' MiB';
    if (now-previous>8000 || data.frames===1) {log(JSON.stringify({...data,underruns}));previous=now;}
  }
};
function showManager(show) {
  for (const selector of ['#stage','footer','#sound','#full']) $(selector).hidden=show;
  $('#mods').hidden=!show;
}
function launch(mods) {
  resumeAudio();
  const offscreen=canvas.transferControlToOffscreen();
  let selection;
  if (mods===undefined) {
    try {
      const saved=sessionStorage.getItem('ReOblivion-load');
      if (saved) {
        sessionStorage.removeItem('ReOblivion-load');
        selection=JSON.parse(saved);
        loadingSave=!!selection;
      }
    } catch { /* The regular game can start without session storage. */ }
  }
  worker.postMessage({canvas:offscreen,selection,mods,pace,ioWorker,ioWindow,engine:!!engine,usePacks:!!engine?.[3]},[offscreen]);
  document.title='ReOblivion';
  showManager(false);
}
if (location.search==='?mods=1') {
  document.title='Mod Manager · ReOblivion';
  showManager(true);
  $('#manage').hidden=false;
  $('#manage').textContent='Back to Game';
  $('#manage').href='/'+suffix;
  $('#manage').target='_self';
  try {
    const [{attachModManager},{assets},{createHash},config]=await Promise.all([
      import('./mods/manager.mjs'),import('./play-assets.mjs'),import('./mods/hash.mjs'),
      fetch('/profile').then(r=>r.json())
    ]);
    if (!config.modManager) throw Error('Update the game server to use the Mod Manager.');
    if (engine?.[3] && !config.packed) throw Error('REOBLIVION_PACKS is not configured.');
    const base=engine?.[3]?
      (await import('./worker-assets.mjs')).workerAssets(config.files,config.assetVersion,pace,
        2048,undefined,3,true,config.packed):pace?
      (await import('./play-pacing.mjs')).pacedAssets(config.files,fetch,2048,config.assetVersion,{profile:pace}):
      assets(config.files,fetch,2048,config.assetVersion);
    const dispose=attachModManager($('#mods'),{base,createHash,onLaunch:mods=>{
      if (!mods) throw Error('Verify your mod profile before launching.');
      launch(mods);
      dispose();
      base.close?.();
      $('#manage').textContent='Change Mods';
      $('#manage').href='/?mods=1'+suffix;
      $('#manage').target='_blank';
    }});
  } catch (error) {fail('Could not open the Mod Manager · '+error.message);}
} else {
  launch();
}
