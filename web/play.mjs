import {attachInput} from './input.mjs';
import {audioOutput} from './audio.mjs';
import {musicOutput} from './music.mjs';

const $=selector=>document.querySelector(selector),canvas=$('canvas'),loading=$('#loading');
const mode=/^#(?:(economy|balanced(?:-recovery|-audio)?|fast)(?:-(io3?))?|(io3?))$/.exec(location.hash);
const engine=/^#(economy|balanced(?:-audio)?|fast)-engine(?:-(io3)(-packed)?)?$/.exec(location.hash);
const pace=engine?.[1]??mode?.[1],io=engine?.[2]??mode?.[2]??mode?.[3];
const ioWorker=!!io,ioWindow=io==='io3'?3:1;
const suffix=mode||engine?location.hash:'';
if (suffix) $('#manage').href+=suffix;
const worker=new Worker('/web/play-worker.mjs',{type:'module'});
const log=m=>fetch('/status',{method:'POST',body:m}).catch(()=>{});
const context=new AudioContext(),master=context.createGain();
master.gain.value=0;
master.connect(context.destination);
const audio=audioOutput(context,master),music=musicOutput(context,master);
const sound=$('#sound');
let enabled=false,touched=false;
async function setSound(on) {
  // Keep Web Audio's clock moving while muted. Suspending it would queue
  // stale voices and music while the guest continues advancing.
  try {
    if (on) await context.resume();
    master.gain.setTargetAtTime(on?1:0,context.currentTime,0.005);
    enabled=on;
    sound.textContent=on?'静音':'开启声音';
  } catch (e) {log('audio: '+e.message);sound.textContent='重试声音';}
}
sound.onclick=()=>{touched=true;setSound(!enabled);};
const input=attachInput(canvas,event=>worker.postMessage({input:event}));
canvas.addEventListener('keydown',e=>{if (e.code==='Tab') e.preventDefault();});
canvas.onclick=()=>{
  if (!touched && !enabled) setSound(true);
  if (!document.pointerLockElement) Promise.resolve(input.requestPointerLock()).catch(()=>{});
};
$('#full').onclick=()=>canvas.requestFullscreen();
function fail(message) {
  $('#error').textContent='运行中断 · '+message;
  loading.hidden=true;
  log(message);
  input.detach();
  audio.close();music.close();worker.terminate();
}
worker.onerror=e=>fail(e.message||'Worker 加载失败');
let previous=0;
worker.onmessage=({data})=>{
  if (data.error) return fail(data.error+' '+(data.stack??''));
  try {
    if (data.audio) return audio.receive(data.audio);
    if (data.music) return music.receive(data.music);
  } catch (e) {
    $('#error').textContent='音频错误 · '+e.message;
    log('audio: '+e.message);
    return;
  }
  if (data.settingsError) {
    const reason=data.settingsError==='quota'?'浏览器存储空间不足':
      data.settingsError==='conflict'?'另一个页面已修改设置，请重新载入':'浏览器写入失败';
    $('#error').textContent='游戏设置未保存 · '+reason;
    return;
  }
  if (data.modManager) $('#manage').hidden=false;
  if (data.reducedLighting===true) $('#lighting').hidden=false;
  if (data.backgroundPathing===true) $('#pathing').hidden=false;
  if (data.reducedGraphics===true) {
    const badge=$('#reduced');
    badge.hidden=false;
    if (data.shortDistance===true) {
      badge.textContent='短视距';
      badge.title='本次关闭高草、水面反射、远景建筑和远景树木，物体淡出倍数上限为 1。这五项更改只在本次试玩生效。';
    }
  }
  if (data.profile) {
    const label=$('header small');
    label.textContent='1.0.228 · '+data.profile+' · '+data.plugins.length+' 个插件';
    label.title=data.plugins.join('\n');
    label.dataset.fingerprint=data.fingerprint;
  }
  if (data.text) {loading.textContent=data.text;log(data.text);}
  if (data.frames!==undefined) {
    const now=performance.now(),mib=n=>(n/1048576).toFixed(1);
    const status=$('#status'),{underruns}=music.stats();
    status.title='累计资源 '+mib(data.received)+' MiB · 缓存 '+data.pages+' 页 · 音乐缓冲不足 '+underruns+' 次';
    if (data.iniRevision!==undefined) status.title+='\n个人设置版本 '+data.iniRevision;
    if (data.ioWorker) {
      const io=data.ioWorker;
      status.title+='\n独立读取 Worker · '+io.responses+' 页 · 传递 '+mib(io.transferred)+
        ' MiB · 等待 '+io.pending+' · 错误 '+io.errors;
    }
    if (data.readWindow) {
      const {width,batches,overlapped}=data.readWindow;
      status.title+='\n每次最多并行 '+width+' 页 · 跨页 '+batches+' 批 · 多页未命中 '+overlapped+' 批';
    }
    if (data.resident) status.title+='\n内存直接读取 '+data.resident.reads+' 次 · '+mib(data.resident.bytes)+' MiB';
    if (data.pace) {
      const p=data.pace;
      if (p.profile==='balanced-audio') status.title+='\n平衡档 · 音频优先使用空闲额度';
      if (p.profile==='balanced-recovery') status.title+='\n平衡档 · 空闲后加速';
      status.title+=(p.engine?'\n引擎与资源共用限速 ':'\n资源限速 ')+mib(p.rate)+' MiB/s · 最高 1 秒请求 '+mib(p.requestPeak1s)+
        ' MiB · HTTP 缓存 '+mib(p.cachedBytes)+' MiB';
      if (p.packed) {
        const disk=p.packed.disk;
        status.title+='\n压缩资源包 · 本地复用 '+(disk?.restoredPages??0)+' 页 · '+(disk?.restoredIndexes??0)+' 个索引';
      }
      if (p.disk) status.title+=' · 持久页复用 '+mib(p.disk.bytes)+' MiB';
      if (data.pageNetworkBytes!==undefined) status.title+='\n资源页下载 '+mib(data.pageNetworkBytes)+' MiB';
      if (p.engine) status.title+='\nWasm 原始 '+mib(p.engine.raw)+' MiB · 分块请求 '+mib(p.engine.requested)+
        ' MiB · 本地复用 '+mib(p.engine.cached)+' MiB';
    }
    if (data.worst) {
      const {ms,waitMs,yieldMs,received,wake}=data.worst;
      status.title+='\n最近 '+data.intervals+' 个提交间隔中，'+data.overBudget+' 个超过 60 FPS 预算'+
        ' · P99 '+data.p99Ms+' ms\n最慢 '+ms+' ms · 异步等待 '+waitMs+' ms · 主动让出 '+yieldMs+
        ' ms · 收到 '+(received/1024).toFixed(1)+' KiB';
      if (wake) status.title+='\n最长单次等待 '+wake.ms+' ms · 唤醒来源 '+wake.symbol+
        (wake.site==null?'':' · 0x'+wake.site.toString(16))+(wake.thread?' · 线程 '+wake.thread:'');
    }
    if (data.low1Fps!=null) status.title+='\n最近 '+data.intervals+' 个间隔的 1% Low '+data.low1Fps+' FPS';
    if (data.last10sFps!=null) status.title+='\n最近 10 秒 '+data.last10sFps+
      ' FPS · 首次提交以来最低 10 秒 '+data.worst10sFps+' FPS（含加载）';
    if (data.frames) {
      loading.hidden=true;
      const latency=data.p95Ms===null?'':' · P95 '+data.p95Ms+' ms';
      const rate=data.networkBytesPerSecond===undefined?'读取 '+mib(data.bytesPerSecond):
        '资源下载 '+mib(data.networkBytesPerSecond);
      status.textContent=data.fps+' FPS'+latency+' · '+rate+' MiB/s';
    } else status.textContent='加载中 · '+Math.floor(now/1000)+' 秒 · '+mib(data.received)+' MiB';
    if (data.pace) status.textContent+=' · 限速 '+mib(data.pace.rate)+' MiB/s';
    if (now-previous>8000 || data.frames===1) {log(JSON.stringify({...data,underruns}));previous=now;}
  }
};
function showManager(show) {
  for (const selector of ['#stage','footer','#sound','#full']) $(selector).hidden=show;
  $('#mods').hidden=!show;
}
function launch(mods) {
  const offscreen=canvas.transferControlToOffscreen();
  worker.postMessage({canvas:offscreen,mods,pace,ioWorker,ioWindow,engine:!!engine,usePacks:!!engine?.[3]},[offscreen]);
  showManager(false);
}
if (location.search==='?mods=1') {
  showManager(true);
  $('#manage').hidden=false;
  $('#manage').textContent='返回试玩';
  $('#manage').href='/'+suffix;
  $('#manage').target='_self';
  try {
    const [{attachModManager},{assets},{createHash},config]=await Promise.all([
      import('./mods/manager.mjs'),import('./play-assets.mjs'),import('./mods/hash.mjs'),
      fetch('/profile').then(r=>r.json())
    ]);
    if (!config.modManager) throw Error('请使用新版试玩服务');
    if (engine?.[3] && !config.packed) throw Error('未配置 REOBLIVION_PACKS');
    const base=engine?.[3]?
      (await import('./worker-assets.mjs')).workerAssets(config.files,config.assetVersion,pace,
        2048,undefined,3,true,config.packed):pace?
      (await import('./play-pacing.mjs')).pacedAssets(config.files,fetch,2048,config.assetVersion,{profile:pace}):
      assets(config.files,fetch,2048,config.assetVersion);
    const dispose=attachModManager($('#mods'),{base,createHash,onLaunch:mods=>{
      if (!mods) throw Error('缺少已预检的 Mod 配置');
      launch(mods);
      dispose();
      base.close?.();
      $('#manage').textContent='重新选择 Mod';
      $('#manage').href='/?mods=1'+suffix;
      $('#manage').target='_blank';
    }});
  } catch (error) {fail('无法打开 Mod 管理器 · '+error.message);}
} else {
  launch();
}
