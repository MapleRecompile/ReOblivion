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
    const now=performance.now();
    if (data.frames) {
      loading.hidden=true;
      $('#status').textContent=data.fps+' FPS';
    } else $('#status').textContent='加载中 · '+Math.floor(now/1000)+' 秒';
    if (now-previous>8000 || data.frames===1) {log(JSON.stringify(data));previous=now;}
  }
};
const offscreen=canvas.transferControlToOffscreen();
worker.postMessage({canvas:offscreen},[offscreen]);
