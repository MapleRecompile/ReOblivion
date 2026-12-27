// Browser diagnostic only. Keep the native menu traversal and drawing intact.
import {unavailableGraph} from '../../tools/graph_fixture.mjs';
import {menuLayers} from './menu_layers.mjs';
import {optionsRoute} from '../../tools/menu_input.mjs';
import {mainMenuRun} from '../../tools/hud_snapshot.mjs';

export function menuFrame(w,layout,device,canvas,target,createTexture,mount,count=1,layers=count===120?menuLayers(device,target):null,restored=false,newGame=null,onLoading=null) {
  const route=newGame??([55,155].includes(count)?optionsRoute(w,layout.regions.heap,count===155,restored):null);
  if (newGame?count!==125:![1,55,120,155].includes(count)) throw RangeError('invalid menu frame count');
  let scenePresents=0;
  const graph=unavailableGraph(new Uint8Array(w.memory.buffer,w.guest(),w.capacity()),layout,()=>scenePresents);
  const result={},extra=new Map();
  let tracking=false;
  const pending=new Map(),waitByFile=new Map();
  const tracked={...mount,readAt(h,pos,size) {
    const name=mount.info(h).path;
    const task=readAt(h,pos,size,name);
    pending.set(task,name);
    const done=()=>pending.delete(task);
    task.then(done,done);
    return task;
  }};
  async function readAt(h,pos,size,name) {
    const data=await mount.readAt(h,pos,size);
    if (tracking && data.length && (/\.bsa$/i.test(name) || (onLoading && name==='Data/Oblivion.esm'))) {
      if (!extra.has(name)) extra.set(name,new Set());
      const pages=extra.get(name);
      for (let i=Math.floor(pos/65536);i<Math.ceil((pos+data.length)/65536);i++) pages.add(i);
    }
    return data;
  }
  async function run(rt) {
    tracking=true;
    // The earlier hook verifies a fixed set of startup uploads only.
    target.createTexture=createTexture;
    const {present,clear,drawIndexed}=target;
    const sequence=onLoading?.sceneFrames?(await import('./scene_sequence.mjs')).sceneSequence(device,onLoading.sceneFrames,undefined,onLoading.sceneTiming):null;
    const measure=onLoading?.sceneCosts?(await import('../../tools/perf/scene_costs.mjs')).sceneCosts:null;
    let costs;
    let scene=onLoading?.scene?(await import('./scene_strip.mjs')).sceneStrip(device,target,onLoading.list,onLoading.pass,onLoading.drawCount):null;
    const pixels=640*480,bytes=pixels*4;
    const out=device.createBuffer({size:(layers?.slots??2)*bytes,usage:GPUBufferUsage.COPY_DST|GPUBufferUsage.MAP_READ});
    let clears=0,captured=false,draws=0,presents=0,scissored=0;
    const history=[];
    const bound=mainMenuRun(rt.guest,layout.regions.heap);
    let lastDraws=0,frames=0,first=0,totalDraws=0,retry=false,minVisible=pixels,minBins=4096,maxBin=0;
    const colors=new Uint32Array(4096);
    let submitted,runStart=0,runMs=0,waitMs=0;
    async function readback() {
      await out.mapAsync(GPUMapMode.READ);
      const data=new Uint32Array(out.getMappedRange());
      colors.fill(0);
      let visible=0;
      for (let i=0;i<pixels;i++) {
        if (data[i]!==data[i+pixels]) throw Error('menu swap mismatch '+i);
        const pixel=data[i];
        if (pixel&0xffffff) visible++;
        colors[((pixel>>>12)&0xf00)|((pixel>>>8)&0xf0)|((pixel>>>4)&0xf)]++;
      }
      layers?.check(data,frames,draws,rt);
      out.unmap();
      const colorBins=colors.filter(n=>n>0).length,largestBin=Math.max(...colors);
      if (!visible || colorBins<=1 || largestBin>=pixels-1000) throw Error('blank menu '+presents);
      minVisible=Math.min(visible,minVisible);
      minBins=Math.min(colorBins,minBins);
      maxBin=Math.max(largestBin,maxBin);
      Object.assign(result,{visible,colorBins,largestBin,checked:pixels});
      if (result.scene?.back) {
        result.scene.present={visible,colorBins,largestBin,checked:pixels,draws:lastDraws,presents};
      } else if (result.loading) {
        const readbackUs=onLoading.sample().atUs-submitted.atUs;
        result.loading.frames.push({draws,visible,strips:result.loading.strips,...submitted,readbackUs});
      }
    }
    target.clear=(...args)=>{
      const status=clear(...args);
      if (!status) scene?.clear(...args);
      if (!status && args[0]===7 && !args[4]) clears++;
      return status;
    };
    target.drawIndexed=packet=>{
      layers?.before(out,frames+1,draws,packet);
      const status=drawIndexed(packet);
      if (!status) {
        scene?.fixed(packet);
        newGame?.race?.draw(packet);
        if (result.loading && !result.scene?.back && packet.strip && !packet.color) {
          result.loading.strips++;
          result.loading.firstStrip??=[packet.primitives,packet.indexSize,packet.normalOnly,packet.mipFilter,
            !!packet.lighting?.second,packet.image?.layout.levels.length];
        }
        route?.draw?.(frames+1,packet);
        layers?.after(out,frames+1,draws,packet);
        draws++;
        if (packet.scissor) scissored++;
      }
      return status;
    };
    target.present=()=>{
      // After the asynchronous readback the runtime retries this same COM
      // frame. Finish it exactly once without issuing a duplicate GPU copy.
      if (retry) {retry=false;return 0;}
      const status=present();
      if (status) return status;
      presents++;
      history.push([presents,draws,clears]);
      if (result.scene?.back) {
        if (!onLoading.presentScene || !draws) throw Error('unexpected scene presentation');
      } else if (result.loading) {
        if (!draws) throw Error('empty loading swap');
        result.loading.swaps++;
        // Timestamp before adding diagnostic copies. A retried Present
        // returns above, so no frame or arrival can be counted twice.
        const at=performance.now();
        submitted={...onLoading.sample(at),runUs:Math.round((runMs+at-runStart)*1000),
                   waitUs:Math.round(waitMs*1000)};
      } else {
        const ids=draws && clears && bound();
        if (!ids) {
          if (frames) throw Error('interrupted main menu at '+presents);
          draws=0;
          return 0;
        }
        result.bound=ids;
      }
      if (!frames) first=presents;
      frames++;
      lastDraws=draws;
      totalDraws+=draws;
      if (!result.loading) route?.present(rt,frames,draws);
      const images=[target.colorTexture(),canvas.getContext('webgpu').getCurrentTexture()];
      if (sequence && result.scene?.back) {
        const at=performance.now();
        const row={...onLoading.sample(at),runUs:Math.round((runMs+at-runStart)*1000),
          waitUs:Math.round(waitMs*1000),draws,presents,programs:target.programStats()};
        const sample=costs?.finish();
        if (sample) row.costs=sample;
        sequence.capture(images,row);
        captured=true;
        return 0;
      }
      const enc=device.createCommandEncoder();
      images.forEach((texture,i)=>enc.copyTextureToBuffer({texture},
        {buffer:out,offset:i*bytes,bytesPerRow:2560},[640,480]));
      device.queue.submit([enc.finish()]);
      if (result.scene?.back) {
        captured=true;
        return 0;
      }
      if (newGame && !result.loading && frames>=count) throw Error('missing New Game callback');
      if (result.loading?scene || result.loading.swaps<(onLoading.assets?16:4):frames<count || (route && !route.result.returned)) {
        retry=true;
        return {pending:'io',ready:readback().then(()=>{draws=0;})};
      }
      // Stop on this exact call. A further host slice could advance a
      // second presentation or dispatch another thread before readback.
      captured=true;
      return {pending:'menu frame captured'};
    };
    try {
      const limit=sequence?1500000+Math.max(0,onLoading.sceneFrames-24)*65536:scene?150000:45000;
      for (let i=0;i<limit && !captured && presents<(onLoading?.scene?1024:240+count);i++) {
        if (result.loading) runStart=performance.now();
        let stop=(scene?.stepping || (sequence && result.scene?.back))?rt.step(65536):rt.run({limit:2048,blockBudget:65536});
        // Keep the same per-import budget and scheduler. Between scene
        // swaps, time uninterrupted execution once instead of twice per
        // import. Never advance past Present, a yield or an error.
        if (sequence && result.scene?.back && !scene) {
          while (!captured && stop.handled && i+1<limit) {
            i++;
            stop=rt.step(65536);
          }
        }
        if (result.loading) runMs+=performance.now()-runStart;
        if (captured && result.scene?.back) {
          if (sequence) {
            if (newGame?.race) {
              newGame.scenePresent(rt,presents-result.loading.start-result.loading.swaps);
              result.scene.race=newGame.race.result;
            }
            const finishAt=newGame?.race?.result[onLoading.raceClosed?'closedAt':'confirmedAt'];
            const complete=sequence.returned(stop,finishAt && finishAt+(onLoading.hudFrames??0)===scenePresents+1);
            scenePresents++;
            if (!complete) {
              const full=sequence.flushIfFull();
              if (full) await full;
              // Restore the renderer after inspecting the complete first draw stream.
              scene?.close();
              scene=null;
              if (measure) {
                costs??=measure(newGame.driver,target);
                costs.begin(scenePresents+1);
              }
              captured=false;
              draws=0;
              continue;
            }
            result.scene.sequence=await sequence.finish();
            const rows=result.scene.sequence.rows;
            result.scene.present=rows[0];
            for (const row of rows) {
              if (onLoading.sceneTiming && !row.checked) continue;
              minVisible=Math.min(minVisible,row.visible);
              minBins=Math.min(minBins,row.colorBins);
              maxBin=Math.max(maxBin,row.largestBin);
            }
            const {checked,visible,colorBins,largestBin}=rows.at(-1);
            Object.assign(result,{checked,visible,colorBins,largestBin});
            result.scene.runUs=Math.round(runMs*1000);
            result.scene.waitUs=Math.round(waitMs*1000);
            break;
          }
          if (!stop.handled || stop.eax!==0 || stop.symbol!=='@com!IDirect3DDevice9#17.Present' ||
              stop.next!==0x6d22f1) throw Error('scene Present did not return '+JSON.stringify(stop));
          await readback();
          result.scene.present.returnPC=stop.next;
          result.scene.runUs=Math.round(runMs*1000);
          result.scene.waitUs=Math.round(waitMs*1000);
          break;
        }
        if (scene?.submitted) {
          result.scene=await scene.finish(stop);
          if (!result.scene || onLoading.presentScene && result.scene.back) continue;
          result.scene.waitUs=Math.round(waitMs*1000);
          result.scene.runUs=Math.round(runMs*1000);
          captured=true;
          break;
        }
        if (stop.handled || stop.blocked) continue;
        if (newGame?.result.entry && !result.loading) {
          if (stop.reason!=='budget' || stop.pc!==newGame.result.entry || retry) throw Error('unexpected New Game stop');
          if (onLoading) {
            onLoading.start();
            result.loading={start:presents,strips:0,swaps:0,frames:[]};
            newGame.continueRun({noWorldFX:onLoading.assets});
            continue;
          }
          captured=true;
          break;
        }
        if (captured && stop.reason==='menu frame captured') break;
        if (stop.reason==='io') {
          // Includes diagnostic readbacks, timer sleeps and asset reads.
          // This measures worker suspension, not network latency.
          if (!result.loading) {await stop.ready;continue;}
          // Snapshot before yielding. Pending reads may finish before a
          // timer or a GPU operation wakes the scheduler. Count once.
          const files=new Set(pending.values());
          const sole=files.size===1?files.values().next().value:null;
          const key=!files.size?'none':files.size>1?'multiple':
            /^Data\/Oblivion(?: - [\w -]+\.bsa|\.esm)$/i.test(sole)?sole:'other';
          const start=performance.now();
          await stop.ready;
          const spent=performance.now()-start;
          waitMs+=spent;
          waitByFile.set(key,(waitByFile.get(key)??0)+spent);
        } else if (!['budget','call-budget'].includes(stop.reason))
          throw Error('menu '+stop.reason+' @'+stop.pc.toString(16)+' '+stop.symbol+' presents='+presents+' draws='+draws+' history='+JSON.stringify(history.slice(-6)));
      }
      if (!captured) throw Error('missing menu Present '+presents+' draws='+draws);
      if (newGame) {
        if (result.loading && !onLoading.scene) await readback();
        result.newGame=onLoading?.assets?
          {...newGame.result,worldFXUnavailable:newGame.result.worldFXUnavailable.length}:newGame.result;
        draws=lastDraws;
      } else {
        await readback();
        if (route) result.options=route.result;
      }
      // Present on the main thread can race a mesh read on a worker.
      // Drain only reads already issued, without advancing the guest PC.
      if (result.loading) {
        result.loading.pendingReads=pending.size;
        result.loading.pendingAtWaitUs=Object.fromEntries(
          [...waitByFile].map(([name,ms])=>[name,Math.round(ms*1000)]));
        while (pending.size) await Promise.all(pending.keys());
      }
      Object.assign(result,layers?.result,{presents,clears,draws,scissored,first,frames,totalDraws,
        minVisible,minBins,maxBin,checkedTotal:(frames-(onLoading?.sceneTiming?onLoading.sceneFrames-2:0))*pixels,
        graphUnavailable:graph.events.length,
        pages:Object.fromEntries([...extra].map(([k,v])=>[k,[...v].sort((a,b)=>a-b)]))});
    } finally {
      scene?.close();
      costs?.stop();
      sequence?.close();
      Object.assign(target,{present,clear,drawIndexed});
      out.destroy();
    }
  }
  return {provider:graph.provider,route,run,result,mount:tracked};
}
