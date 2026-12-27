import {attachInput} from './input.mjs';
import {audioOutput} from './audio.mjs';
import {musicOutput} from './music.mjs';

const $=selector=>document.querySelector(selector),canvas=$('canvas'),loading=$('#loading');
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
  if (data.text) {loading.textContent=data.text;log(data.text);}
  if (data.frames!==undefined) {
    const now=performance.now(),mib=n=>(n/1048576).toFixed(1);
    const status=$('#status'),{underruns}=music.stats();
    status.title='累计资源 '+mib(data.received)+' MiB · 缓存 '+data.pages+' 页 · 音乐缓冲不足 '+underruns+' 次';
    if (data.worst) {
      const {ms,waitMs,yieldMs,received}=data.worst;
      status.title+='\n最近 '+data.intervals+' 个提交间隔中，'+data.overBudget+' 个超过 60 FPS 预算'+
        ' · P99 '+data.p99Ms+' ms\n最慢 '+ms+' ms · 异步等待 '+waitMs+' ms · 主动让出 '+yieldMs+
        ' ms · 收到 '+(received/1024).toFixed(1)+' KiB';
    }
    if (data.frames) {
      loading.hidden=true;
      const latency=data.p95Ms===null?'':' · P95 '+data.p95Ms+' ms';
      status.textContent=data.fps+' FPS'+latency+' · '+mib(data.bytesPerSecond)+' MiB/s';
    } else status.textContent='加载中 · '+Math.floor(now/1000)+' 秒 · '+mib(data.received)+' MiB';
    if (now-previous>8000 || data.frames===1) {log(JSON.stringify({...data,underruns}));previous=now;}
  }
};
const offscreen=canvas.transferControlToOffscreen();
worker.postMessage({canvas:offscreen},[offscreen]);
