import {assets} from '../../web/play-assets.mjs';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';
import {openSaveStore} from '../../web/vfs/save_store.mjs';
import {display} from '../../web/gpu/display.mjs';
import {probeGraphics} from '../../web/gpu/probe.mjs';
import {shaderCompiler} from '../../web/gpu/shaders.mjs';
import {trackDisplayMemory} from './scene_memory.mjs';
import {sewerReturns} from '../../tools/exterior_return.mjs';
import {crossWater} from '../../tools/exterior_walk.mjs';
import {escapeWalk} from '../../tools/escape_input.mjs';
import {testPlugin} from './test_plugin.mjs';
import {saveScene} from './save_scene.mjs';
import '/vendor/d9wg.js';

function gate(path,source,restart=false,cross=false,returns=0,memory,warm=false,restored,extent) {
  let waited=0;
  const snapshots=new Map();
  // The warmed test replays the same gate from an independent save store.
  const store=restored?.saveKey??(warm?'exterior-acceptance-warm':'exterior-acceptance');
  let firstScene,context,sceneRun=0;
  const checks=[];
  const extension=returns?sewerReturns(returns):cross?crossWater():undefined;
  const detour=escapeWalk(path,true,false,()=>firstScene!==undefined,restart,extension,extent),leg=detour.record;
  const restoredSamples=restored?[]:undefined;
  const progress=restored?sample=>{
    if (sample.items) restoredSamples.push(sample);
  }:undefined;
  return {
    restart,cross,returns,source,memory,
    options:restart?{detour}:{passage:true,restoreDungeon:true,fromSanctum:true,fromSewer:true,detour,progress},
    async open(plan) {
      if (restored) {
        const {config,ordered}=restored.lock;
        if (restart || warm || plan!==JSON.stringify([config.gameProfile,ordered.map(p=>[p.key,p.provider])]))
          throw Error('unexpected restored plugin plan');
        context=restored.saveContext;
        return openSaveStore(store,context);
      }
      context=plan;
      if (restart) return openSaveStore(store,context);
      const rows=await fetch('/checkpoint').then(r=>r.json());
      for (const row of rows) for (const part of [row.latest,row.previous])
        if (part) part.bytes=Uint8Array.fromBase64(part.bytes);
      // Only seed a new database in this throwaway Chrome profile.
      await new Promise((resolve,reject)=>{
        const request=indexedDB.open('ReOblivion-saves-'+store,1);
        let fresh=false;
        request.onupgradeneeded=()=>{
          fresh=true;
          const slots=request.result.createObjectStore('slots',{keyPath:'key'});
          for (const row of rows) slots.add(row);
        };
        request.onerror=()=>reject(request.error);
        request.onsuccess=()=>{
          request.result.close();
          if (fresh) resolve();else reject(Error('existing exterior database'));
        };
      });
      return openSaveStore(store,context);
    },
    check(db,before) {
      if (db.recovered.length || before.join()!==(restored?'1,1':restart?'5,13':'4,13') ||
          db.saves.list().length!==2 || db.saves.stats().files!==(restored?2:4))
        throw Error('wrong sewer gate checkpoint');
    },
    wait(ms) {waited+=ms;},
    checkpoint(n,programs,frame) {
      snapshots.set(frame,{received:source.stats().received,waited});
      if (returns && n===(leg.crossing?.doors.at(-1)?.hud??leg.exterior?.end)+40) {
        snapshots.get(frame).gpu=memory();
        checks.push(fetch('/progress',{method:'POST',body:'1 '+n+' 100 2'}));
      }
      // A single multi-pass draw can still belong to the black loading
      // fade. Require a run of world frames before starting the walk.
      sceneRun=n>leg.hud && programs>1?sceneRun+1:0;
      if (restart?n>100 && sceneRun>0:sceneRun>=3) firstScene??=n;
      return n===100 || n===firstScene+8 || n===firstScene+32 ||
        !!extension && n===firstScene+52 || !!returns && n===leg.crossing?.doors.at(-1)?.hud+40;
    },
    progress(frame,loading=false) {
      fetch('/progress',{method:'POST',body:(loading?'0 ':'1 ')+frame+' '+(leg.changes.at(-1)?.mq??0)+' '+Number(leg.hud!==undefined)});
    },
    async finish({before,after,rows,times,origin,trace,menus,entry,soak,audio}) {
      const start=origin+leg.exterior.down-1;
      function phase(a,b) {
        const start=snapshots.get(origin+a),end=snapshots.get(origin+b);
        return {first:a,last:b,ms:Math.round(times[origin+b-1]-times[origin+a-1]),
          waitMs:Math.round(end.waited-start.waited),bytes:end.received-start.received};
      }
      const step=leg.exterior;
      if (returns) {
        await Promise.all(checks);
        for (const sample of leg.crossing.samples) sample.gpu=snapshots.get(origin+sample.n).gpu;
      }
      function travel() {
        const {start:{n:a},end:b}=leg.crossing;
        const demand=[],intervals=[];
        for (let i=origin+a;i<origin+b;i++) {
          intervals.push(Math.round((times[i]-times[i-1])*1000));
          demand.push(snapshots.get(i+1).received-snapshots.get(i).received);
        }
        return {phase:phase(a,b),intervals,demand};
      }
      const db=await openSaveStore(store,context);
      const digests={},sizes={};
      try {
        if (db.recovered.length || db.revisions().join()!==after.join()) throw Error('save recovery on reopen');
        if (restored && db.saves.stats().files!==3) throw Error('wrong restored save rotation');
        const names=['autosave.ess','autosave.bak','quicksave.ess'];
        if (!restored) names.push('quicksave.bak');
        for (const name of names) {
          const bytes=db.saves.read(saveDir+'\\'+name);
          sizes[name]=bytes.length;
          digests[name]=new Uint8Array(await crypto.subtle.digest('SHA-256',bytes)).toHex();
        }
      } finally {db.close();}
      return {before,after,origin,entry,menus,leg,firstScene,soak,restoredSamples,digests,sizes,frames:rows.length,saveIO:trace.saveIO,opens:trace.saveOpens,
        phases:{...(restart?{restored:phase(0,firstScene)}:
          {loading:phase(leg.click,leg.hud),scene:phase(leg.hud,firstScene)}),
          settle:phase(firstScene,step.down),walk:phase(step.down,step.end)},
        ...(cross?{travel:travel()}:{}),
        ...(returns?{rotations:trace.saveRotation,transitions:leg.crossing.doors.map(d=>phase(d.down,d.hud+40))}:{}),
        walkPrograms:rows.slice(start+1,origin+step.end).map(r=>r.programs),
        images:rows.filter(r=>r.checked),intervals:times.slice(start+1,origin+step.end).map((t,i)=>Math.round((t-times[start+i])*1000)),
        plays:audio.filter(e=>e.type==='play' && e.active && e.volume>-10000).map(({n,frames,channels,rate,loop})=>({n,frames,channels,rate,loop}))};
    }
  };
}

async function run(graphics,device) {
  const config=await fetch('/profile').then(r=>r.json());
  const canvas=new OffscreenCanvas(1,1),target=display(device,canvas,{batch:true});
  const memory=config.returns || config.soakSeconds?trackDisplayMemory(target):undefined;
  target.shaders=shaderCompiler(globalThis.D3D9ShaderPipeline,device);
  const source=config.ioWorker?
    (await import('../../web/worker-assets.mjs')).workerAssets(config.files,config.assetVersion,config.pace,
      2048,undefined,config.ioWindow,config.persistent===true || !!config.packed,config.packed):
    config.pace?
    (await import('../../web/play-pacing.mjs')).pacedAssets(config.files,fetch,2048,config.assetVersion,{profile:config.pace}):
    assets(config.files);
  try {
    const {instance,wasmSha256}=config.packed?await source.loadEngine():
      await WebAssembly.instantiateStreaming(fetch('/probe.wasm'),{});
    if (config.packed && wasmSha256!==config.expectedEngine) throw Error('unexpected packed engine');
    return await runMounted(graphics,device,config,instance,canvas,target,memory,source);
  }
  finally {source.close?.();}
}

async function runMounted(graphics,device,config,instance,canvas,target,memory,source) {
  const plugin=testPlugin();
  const restored=config.restoreTrial?
    await (await import('./backup_resume.mjs')).restoredMount(source,config.restoreTrial):undefined;
  const mount=restored?.mount??mountReadOnly([{id:'base',source},plugin.layer],1);
  const result=await saveScene(instance.exports,{...config,restored:true,player:true,gate:true},
    mount,plugin,graphics,device,canvas,target,[],gate(config.path,source,config.restart,config.cross,config.returns,memory,config.warm,restored,config.extent));
  if (config.preview) {
    const texture=target.colorTexture(),{width,height}=texture;
    const rgba=await target.readTarget({texture,width,height,mip:0});
    for (let i=0;i<rgba.length;i+=4) {
      const b=rgba[i];rgba[i]=rgba[i+2];rgba[i+2]=b;rgba[i+3]=255;
    }
    const copy=new OffscreenCanvas(width,height);
    copy.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(rgba.buffer,rgba.byteOffset,rgba.byteLength),width,height),0,0);
    result.preview=new Uint8Array(await (await copy.convertToBlob()).arrayBuffer()).toBase64();
  }
  // Drain background writes after measuring the scene, never on a frame boundary.
  if (config.persistent || config.packed) await source.flushPages();
  return {...result,assets:source.stats(),fallback:graphics.fallback};
}

try {
  postMessage({result:await probeGraphics(navigator.gpu,run)});
} catch (e) {postMessage({error:String(e).slice(0,1000),stack:e.stack?.slice(0,600)});}
