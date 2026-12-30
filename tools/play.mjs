// Local interactive diagnostic. Expose only the locked assets, in small ranges.
import {servePlayer} from './play_server.mjs';
import {readFile} from 'node:fs/promises';
import {existsSync} from 'node:fs';
import {join} from 'node:path';
import {interactiveBuild,playBuild} from './play_build.mjs';
import {playEngine} from './play_engine.mjs';
import {playPacks} from './play_packs.mjs';
import {fileURLToPath} from 'node:url';
import {imageProfile} from './profile_source.mjs';

// Old launchers passed a positional profile even for interactive play.
// Only the explicit transport benchmark may throttle the local server.
const [option,simulation]=process.argv.slice(3);
const profiles=['economy','balanced','balanced-audio','fast'];
if (option==='--simulate-budget' ? !profiles.includes(simulation) :
    option!==undefined && (!profiles.includes(option) || simulation!==undefined))
  throw Error('usage: node tools/play.mjs [port] [--simulate-budget economy|balanced|balanced-audio|fast]');
const budget=option==='--simulate-budget'?simulation:undefined;
const streamer=budget?(await import('./play_wasm_stream.mjs')).createPlayStream({
  profile:budget,onError:({kind,error})=>console.error('player stream',kind,error.message)
}):null;
const root=fileURLToPath(new URL('../',import.meta.url));
const profile=root+'profiles/tes4-1.0.228-cb6aa2fb/';
const {mount,assetVersion}=await imageProfile(process.env.REOBLIVION_IMAGE??root+'../retro-gaming-site/game/oblivion.img');
const files=Object.values(JSON.parse(await readFile(profile+'inputs.lock.json')).files).filter(x=>x.role==='playerAssets');
const dispatch=process.env.REOBLIVION_PLAY_DISPATCH;
const {layout,acquire,capture,sha,zones}=await interactiveBuild(root,dispatch);
const overlay=process.env.REOBLIVION_PLAY_SIDECAR;
const scripts=overlay===undefined?null:await (await import('./perf/compact_scripts.mjs'))
  .compactScripts(root,overlay,dispatch && sha,process.env.REOBLIVION_PLAY_BATCH,
    process.env.REOBLIVION_PLAY_LOCK_CACHE==='1');
if (scripts) console.error('Using verified compact scalar sidecar scripts');
const previous=process.env.REOBLIVION_PREVIOUS_DISPATCH;
const prior=previous===undefined?null:await playBuild(root,previous);
let reference=prior?.acquire;
if (process.env.REOBLIVION_ENGINE_PARENT) {
  const {expectedEngineParent}=await import('./perf/reference_build.mjs');
  const expected=expectedEngineParent(sha,prior?.sha);
  const parent=await playBuild(root,process.env.REOBLIVION_ENGINE_PARENT);
  if (parent.sha!==expected) throw Error('wrong engine parent');
  const {anchoredSource}=await import('./engine_anchors.mjs');
  reference=anchoredSource(parent.acquire,prior.acquire);
}
const engine=playEngine(acquire,root,reference);
async function mountPacks(directory) {
  const reports=root+'reports/tes4-1.0.228-cb6aa2fb/';
  for (const name of ['packs.json','packs-sound.json','packs-sound-compact.json','packs-sound-rice.json']) {
    const release=JSON.parse(await readFile(reports+name));
    if (existsSync(join(directory,'catalog',release.catalog+'.json')))
      return playPacks(directory,files,release);
  }
  throw Error('missing verified N0 catalog');
}
const packs=process.env.REOBLIVION_PACKS===undefined?null:await mountPacks(process.env.REOBLIVION_PACKS);
if (zones) console.error('Using verified '+zones+'-zone build',sha);
else if (dispatch) console.error('Pinned dispatch trial',sha);
const sharedMusic=process.env.REOBLIVION_PLAY_SHARED_MUSIC==='1';
const config=JSON.stringify({files,assetVersion,serverBudget:budget,modManager:true,packed:packs?.packed,
  backgroundPathing:process.env.REOBLIVION_PLAY_BACKGROUND_PATHING==='1'||undefined,
  sharedMusic:sharedMusic||undefined,
  musicResume:sharedMusic||process.env.REOBLIVION_PLAY_MUSIC_RESUME==='1'||undefined,
  musicTimer:sharedMusic||(process.env.REOBLIVION_PLAY_MUSIC_RESUME==='1' &&
              process.env.REOBLIVION_PLAY_MUSIC_TIMER==='1')||undefined,
  asyncMusicStart:process.env.REOBLIVION_PLAY_ASYNC_MUSIC==='1'||undefined,
  mergePasses:process.env.REOBLIVION_PLAY_MERGE_PASSES==='1'||undefined,
  batchPoll:process.env.REOBLIVION_PLAY_BATCH==='1'||undefined,
  imports:JSON.parse(await readFile(profile+'imports.json')),layout});
const routes=new Map([
  ['/',[root+'web/play.html','text/html; charset=utf-8']],
  ['/web/mods/manager.css',[root+'web/mods/manager.css','text/css; charset=utf-8']],
  ...['sha2.js','utils.js','_md.js','_u64.js'].map(name=>[
    '/vendor/'+name,[root+'tools/pack/worker/node_modules/@noble/hashes/'+name,'text/javascript']]),
  ['/vendor/d9wg.js',[root+'../v86/src/browser/glbridge/d3d9-webgpu/d3d9_shader_pipeline.js','text/javascript']]
]);
servePlayer({port:Number(process.argv[2]??8937),root,config,routes,engine,acquire,files,mount,
             assetVersion,capture,sharedMusic,packs,streamer,scripts});
