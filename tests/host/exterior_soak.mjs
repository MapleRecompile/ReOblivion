import {sceneSequence} from './scene_sequence.mjs';
import {frameMetrics} from '../../tools/perf/metrics.mjs';
import {acquiredItem,questForm} from '../../tools/player_items.mjs';

export function soakTiming(times) {
  const start=times[0],end=times.at(-1);
  if (times.length<3 || times.some((t,i)=>!Number.isFinite(t) || i && t<=times[i-1]))
    throw Error('invalid soak interval');
  const events=times.map((present,visibleFrame)=>({present,visibleFrame}));
  const {frame_ms,newFrames,...summary}=frameMetrics({frames:{events},start,end});
  return {...summary,intervals:newFrames-1,ms:end-start};
}

// Keep the whole window as the primary measurement. The first interval
// includes the previous readback and the server round-trip for RSS. Report
// both waits, and also the uninterrupted Presents after this interval.
export function boundaryTiming(times,setupMs,readbackMs,progressMs) {
  const firstMs=times[1]-times[0];
  if (times.length<4 || ![setupMs,readbackMs,progressMs,firstMs].every(t=>Number.isFinite(t) && t>=0)
      || setupMs>firstMs || readbackMs+progressMs>setupMs+0.001)
    throw Error('invalid soak checkpoint timing');
  return {firstMs,setupMs,readbackMs,progressMs,continuous:soakTiming(times.slice(1))};
}

// Fail before a long timed run if Continue already missed a movement poll.
// Keep the independent Python verification of the final report.
export function checkSoakWalk({hud,exterior}) {
  const {down,up,end,polls,interrupted}=exterior??{};
  if (!Number.isInteger(down) || !(down>=hud+8) || interrupted || up!==down+24 ||
      end!==up+20 || polls?.length!==24 || !polls.every((n,i)=>n===down+i))
    throw Error('incomplete exterior input before soak '+JSON.stringify({hud,down,up,end,interrupted,polls}));
}

// Check the same horizontal distance as accept_exterior.check_soak while
// the worker still has the intervening checkpoints. A failed window cannot
// be recovered by completing the rest of a long timing run.
export function checkSoakPosition(samples,{position,frame}) {
  if (!samples.length) return;
  const origin=samples[0].position;
  const drift=Math.hypot(position[0]-origin[0],position[1]-origin[1]);
  if (!(drift<10)) {
    const previous=samples.at(-1).position;
    throw Error('invalid outdoor soak position '+JSON.stringify({
      checkpoint:samples.length,frame,drift,origin,previous,position
    }));
  }
}

// After the regular Continue checks, keep the same guest, browser and device.
// Keep only one sampling interval's frame history. A small mouse pan prevents
// the game's idle camera taking over without moving the character to a new cell.
export async function soak({rt,target,canvas,device,audio,source,memory,seconds,pair,frameIO}) {
  if (!Number.isInteger(seconds) || seconds<30 || seconds>1800 || seconds%30)
    throw RangeError('invalid soak duration');
  const {present,drawProgrammable}=target;
  const word=p=>rt.view.getUint32(p,true);
  const main=questForm(rt,0x1e723),initialAudio=audio.length;
  const samples=[];
  let measure,swapped=false,programs=0,frame=0,at,waitMs=0,io=0,waits=0,parked=0;
  const trial=pair && pairedFrames(pair.driver,pair.w,pair.reverse);
  const pages=frameIO?framePages(source):undefined;
  const start=performance.now(),times=[start];
  let previous=start,lastYield=start,nextTurn=start+1500,turn=1;
  function sample() {
    const player=word(0xad51d4),table=word(0xabee6c);
    const cell=word(word(player+0x40)+12),stage=rt.guest[main+0x5c];
    if (cell!==0x5e3d || stage!==100 || word(player+0xb0) || acquiredItem(rt,0x250a0).count!==1 ||
        !word(table+12) || [1001,1007,1008,1009,1011].some(n=>word(table+4*(n-1001))))
      throw Error('lost outdoor player during soak '+JSON.stringify({frame,cell,stage}));
    const {heap,virtual,readFiles,com,buffers,shaders,textures,threads}=rt.stats();
    const yaw=rt.view.getFloat32(player+0x28,true);
    const position=[44,48,52].map(k=>rt.view.getFloat32(player+k,true));
    if (![yaw,...position].every(Number.isFinite)) throw Error('invalid soak position');
    return {frame,cell,stage,position,yaw,elapsedMs:previous-start,heap:heap.used,reserved:virtual.reserved,
      files:readFiles.handles,objects:com.length,buffers:buffers.live,bufferBytes:buffers.bytes,
      shaders:shaders.live,textures:textures.live,cpuBytes:textures.cpuBytes,gpu:memory(),
      threads:threads?.tasks.length,threadHandles:threads?.handles,switches:threads?.switches,
      received:source.stats().received};
  }
  let setupMs,readbackMs=0,progressMs;
  async function checkpoint(row) {
    checkSoakPosition(samples,row);
    const begin=performance.now();
    postMessage({soakCheckpoint:samples.length});
    const response=await fetch('/progress',{method:'POST',body:'1 '+samples.length+' 100 3'});
    if (!response.ok) throw Error('soak memory checkpoint');
    progressMs=performance.now()-begin;
    samples.push(row);
  }
  target.drawProgrammable=function(packet) {
    const status=drawProgrammable.call(target,packet);
    if (!status) programs++;
    return status;
  };
  target.present=()=>{
    const status=present();
    if (status) return status;
    at=performance.now();
    frame++;
    if (!programs || at-previous>10000) throw Error('stalled exterior at '+frame);
    if (!measure && at-start>=samples.length*30000) measure=sceneSequence(device,2,2,false,1,canvas);
    if (measure) measure.capture([target.colorTexture(),canvas.getContext('webgpu').getCurrentTexture()],
      {programs,frame});
    trial?.record(at-previous,programs,waitMs,parked);
    pages?.record(frame,at-previous,waitMs,parked);
    programs=0;
    swapped=true;
    return status;
  };
  try {
    await checkpoint(sample());
    setupMs=performance.now()-previous;
    for (let i=0;samples.length<=seconds/30;i++) {
      const stop=rt.step(65536);
      if (stop.reason==='io') {
        const begin=performance.now();
        await stop.ready;
        const duration=performance.now()-begin;
        waitMs+=duration;
        pages?.wake(frame+1,duration,stop.wake??stop);
      } else if (stop.blocked==='io') io++;
      else if (stop.blocked==='wait') waits++;
      else if (!stop.handled && !stop.blocked && stop.reason!=='budget')
        throw Error(JSON.stringify({frame,pc:stop.pc?.toString(16),site:stop.site?.toString(16),
          reason:stop.reason,symbol:stop.symbol,detail:stop.detail}));
      if (swapped) {
        if (!stop.handled || stop.eax!==0 || stop.next!==0x6d22f1 ||
            stop.symbol!=='@com!IDirect3DDevice9#17.Present') throw Error('soak Present did not return');
        times.push(at);
        previous=at;
        if (at>=nextTurn) {
          rt.receiveInput({type:'mousemove',dx:turn*80,dy:0});
          turn=-turn;
          nextTurn=at+1500;
        }
        if (measure?.returned(stop)) {
          const demand=pages?.take();
          const boundary=boundaryTiming(times,setupMs,readbackMs,progressMs);
          const readStart=performance.now();
          const {rows}=await measure.finish();
          readbackMs=performance.now()-readStart;
          measure.close();
          measure=null;
          const timing=soakTiming(times);
          times.length=0;
          times.push(at);
          const paired=trial?.take();
          await checkpoint({...sample(),timing,images:rows,paired,demand,boundary,waitMs,io,waits,yieldMs:parked});
          setupMs=performance.now()-previous;
          io=waits=waitMs=parked=0;
          audio.length=initialAudio;
        }
      }
      if (swapped || !(i%2048) && performance.now()-lastYield>16) {
        const reading=rt.serviceMusic?.();
        const before=performance.now();
        if (before-previous>10000) throw Error('soak stalled at '+frame);
        if (reading) await scheduler.postTask(()=>{},{priority:'background'});
        else await scheduler.yield();
        lastYield=performance.now();
        parked+=lastYield-before;
      }
      swapped=false;
    }
    audio.length=initialAudio;
    return samples;
  } finally {
    pages?.close();
    trial?.restore();
    measure?.close();
    Object.assign(target,{present,drawProgrammable});
  }
}

// The ordinary menu route is disabled after Continue. Select a kernel only
// between Presents. Both kernels access the same CPU, scheduler and world.
export function pairedFrames(driver,w,reverse=false) {
  const normal=driver.run,pattern=reverse?'BAABABBA':'ABBABAAB';
  if (typeof w.run_prefix!=='function' || typeof w.run!=='function' || w.run===w.run_prefix)
    throw Error('two distinct Wasm kernels required');
  let entries=0,index=0,previousWait=0,previousParked=0,rows=[];
  const kernels={A:w.run_prefix,B:w.run};
  let run=kernels[pattern[0]];
  driver.run=n=>{entries++;return run(n);};
  return {
    record(ms,draws,wait,parked) {
      if (!entries || !(ms>0) || !draws || wait<previousWait || parked<previousParked)
        throw Error('incomplete paired frame');
      rows.push([Math.round(ms*1000),entries,draws,Math.round((wait-previousWait)*1000),
                 Math.round((parked-previousParked)*1000)]);
      entries=0;
      previousWait=wait;
      previousParked=parked;
      run=kernels[pattern[++index%pattern.length]];
    },
    take() {
      const result={pattern,rows};
      rows=[];
      previousWait=previousParked=index=0;
      run=kernels[pattern[0]];
      return result;
    },
    restore(){driver.run=normal;}
  };
}

// Classify completed cache fills in the interval in which the game Worker
// receives them. Background reads can overlap a frame without blocking it.
export function framePages(source) {
  let previousWait=0,previousPark=0,start=source.receivedBytes(),rows=[];
  const bytes=[0,0,0,0];
  let sites=new Map(),slow=[];
  const close=source.observePages((name,size)=>{
    const kind=/[\\/]oblivion - sounds\.bsa$/i.test(name)?0:
      /[\\/]oblivion - voices[12]\.bsa$/i.test(name)?1:/\.mp3$/i.test(name)?2:3;
    bytes[kind]+=size;
  });
  return {
    wake(frame,ms,{thread,symbol,site,reason}) {
      // Keep only small scalars, never the promise or a guest memory view.
      const key=[thread,symbol,site,reason].join('/');
      let info=sites.get(key);
      if (!info) {
        info={index:sites.size,thread,symbol,site,reason,count:0,totalUs:0,maxUs:0,frame};
        sites.set(key,info);
      }
      const us=Math.round(ms*1000);
      info.count++;
      info.totalUs+=us;
      if (us>info.maxUs) { info.maxUs=us; info.frame=frame; }
      if (us>=8000) slow.push([frame,info.index,us]);
    },
    record(frame,ms,wait,park) {
      const delta=wait-previousWait;
      if (ms>=50 || delta>0 || bytes.some(Boolean)) {
        // Round elapsed upward to preserve the strict >100 ms metric.
        rows.push([frame,Math.ceil(ms*1000),Math.round(delta*1000),
          Math.round((park-previousPark)*1000),...bytes]);
      }
      bytes.fill(0);
      previousWait=wait;
      previousPark=park;
    },
    take() {
      const end=source.receivedBytes(),received=end-start;
      if (rows.reduce((n,r)=>n+r[4]+r[5]+r[6]+r[7],0)!==received) throw Error('missing frame page');
      const result={received,rows};
      if (sites.size) result.wakes={sites:[...sites.values()],slow};
      sites=new Map();
      slow=[];
      start=end;
      previousWait=previousPark=0;
      rows=[];
      return result;
    },
    close
  };
}
