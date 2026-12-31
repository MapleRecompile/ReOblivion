import {saveDir} from '../web/vfs/profile.mjs';
import {hostCalls} from './perf/host_calls.mjs';
import {pageReuse} from './perf/page_reuse.mjs';
import {menuSnapshot,mainMenuRun,activeMenuSnapshot} from './hud_snapshot.mjs';
import {mockDisplay} from './display_fixture.mjs';
import {createHash} from 'node:crypto';
import {isDeepStrictEqual} from 'node:util';
import {performance} from 'node:perf_hooks';
import {previewPlugins} from '../web/vfs/plugins.mjs';
import {saveTrace} from './save_trace.mjs';
import {imageProfile} from './profile_source.mjs';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createRuntime} from '../web/host/runtime.mjs';

const dir=new URL('../profiles/tes4-1.0.228-cb6aa2fb/',import.meta.url);
const file=async name=>JSON.parse(await readFile(new URL(name+'.json',dir)));
const binary=await readFile(join(process.argv[2]??'build/refined','oblivion.wasm'));
const stamps=[];
const start=performance.now();
function mark(stage) { stamps.push({stage,ms:Math.round((performance.now()-start)*100)/100}); }
const {instance}=await WebAssembly.instantiate(binary,{});
let w=instance.exports;
mark('instantiate');
const readStats={};
const pitVoiceReads=process.argv.includes('--follow-ambush')?[]:null;
let pitFrame;
const forms=process.argv.includes('--trace-forms');
const passage=process.argv.includes('--trace-passage');
const resume=process.argv.includes('--trace-continue');
const dialogue=(!resume && passage) || process.argv.includes('--trace-dialogue')?
  (await import('./dialogue_input.mjs')).emperorDialogue(process.argv.includes('--trace-progress')?row=>console.error(JSON.stringify(row)):undefined):null;
const retreat=!!dialogue || process.argv.includes('--trace-retreat');
const escort=passage || retreat || process.argv.includes('--trace-escort');
const worldRun=process.argv.includes('--trace-new-game');
const noWorldFX=process.argv.includes('--no-world-fx');
const replay=process.argv.includes('--replay-strip');
const traceScene=process.argv.includes('--trace-scene');
const linkScene=process.argv.includes('--link-scene');
const profileScene=process.argv.includes('--profile-scene');
const followScene=process.argv.includes('--follow-scene');
if (followScene && (!linkScene || profileScene)) throw Error('--follow-scene needs --link-scene without profiling');
if (profileScene && !linkScene) throw Error('--profile-scene needs --link-scene');
if (linkScene && !traceScene) throw Error('--link-scene needs --trace-scene');
if (traceScene && (!worldRun || replay)) throw Error('--trace-scene needs --trace-new-game without --replay-strip');
if (noWorldFX && !worldRun) throw Error('--no-world-fx needs --trace-new-game');
if (escort && (noWorldFX || process.argv.includes('--unregistered-graph'))) throw Error('--trace-escort requires music and effects');
if (worldRun && (!forms || (!escort && !process.argv.includes('--unregistered-graph')) || process.argv.includes('--menu-run')))
  throw Error('--trace-new-game needs --trace-forms --unregistered-graph without --menu-run');
const menuRun=worldRun || process.argv.includes('--menu-run');
if (menuRun && !forms) throw Error('--menu-run requires --trace-forms');
if (forms && !process.env.REOBLIVION_IMAGE) throw Error('--trace-forms requires REOBLIVION_IMAGE');
const plugin=forms?(await import('../tests/host/test_plugin.mjs')).testPlugin():null;
const pages=forms?pageReuse():null;
const profile=process.env.REOBLIVION_IMAGE?await imageProfile(process.env.REOBLIVION_IMAGE,{
  layers:plugin?[plugin.layer]:[],
  onRead({name,offset,size}) {
    pages?.read({name,offset,size});
    if (pitVoiceReads && pitFrame!==undefined && /^data\/oblivion - voices[12]\.bsa$/i.test(name))
      pitVoiceReads.push({n:pitFrame,name,offset,size});
    const row=readStats[name]??={reads:0,bytes:0,max:0};
    row.reads++;
    row.bytes+=size;
    row.max=Math.max(row.max,size);
    if (forms && name.toLowerCase()==='data/oblivion.esm' && size) {
      row.end=Math.max(row.end??0,offset+size);
    }
  }
}):undefined;
if (forms || process.argv.includes('--master'))
  profile.pluginPlan=await previewPlugins(profile.mount,plugin?[plugin.name,'Oblivion.esm']:['Oblivion.esm']);
// Opt-in restart fixture only. The parent owns the temporary database.
let saveProbe;
if (process.env.REOBLIVION_SAVE_PROBE) {
  if (!forms || !process.argv.includes('--trace-done')) throw Error('save probe needs --trace-done');
  const {openProbe}=await import('./save_probe.mjs');
  saveProbe=await openProbe(process.env.REOBLIVION_SAVE_PROBE,profile.pluginPlan);
  profile.saves=saveProbe.saves;
}
const imports=await file('imports');
const layout=process.argv[3]?JSON.parse(await readFile(process.argv[3])).layout:await file('layout');
const sha=value=>createHash('sha256').update(value).digest('hex');
const build={profile:dir.pathname.split('/').at(-2),wasmSha256:sha(binary),
  layoutSha256:sha(JSON.stringify(layout)),importsSha256:sha(JSON.stringify(imports)),
  cpuBytes:w.cpu_bytes(),entry:new DataView(w.memory.buffer,w.module_table(),12).getUint32(8,true)};
if (process.argv.includes('--trace-indirect')) {
  const {traceIndirect}=await import('./analyze/indirect.mjs');
  const playerBlocks=process.argv.includes('--player-blocks');
  const path=playerBlocks?'player/aot-gaps.json':'aot-gaps.json';
  const audit=JSON.parse(await readFile(new URL('../analysis/'+build.profile+'/'+path,import.meta.url)));
  let supplement;
  if (playerBlocks) {
    const {verifiedMenu}=await import('../web/host/menu_settings.mjs');
    const text=await readFile(join(process.argv[2],'menu_blocks_local.mjs'),'utf8');
    supplement=await verifiedMenu(w,text,()=>runtime.timestamp());
    build.supplementSha256=audit.supplementSha256;
  }
  const probe=traceIndirect(w,audit,build.wasmSha256,{supplement});
  w=probe.driver;
  build.indirectEdges=probe.sample;
}
mark('profile');
const services=[];
if (process.argv.includes('--unregistered-graph')) {
  if (!forms) throw Error('--unregistered-graph requires --trace-forms');
  const {unavailableGraph}=await import('./graph_fixture.mjs');
  const {provider,events}=unavailableGraph(new Uint8Array(w.memory.buffer,w.guest(),w.capacity()),layout,
    followScene?()=>build.sceneSwaps??0:undefined);
  services.push(provider);
  build.graphUnavailable=events;
}
if (forms || process.argv.includes('--diagnose-intro')) {
  const {unavailableBink}=await import('./bink_fixture.mjs');
  const {provider,events}=unavailableBink(w,imports);
  services.push(provider);
  build.binkUnavailable=events;
}
const traceDone=process.argv.includes('--trace-done');
const controls=process.argv.includes('--trace-player')?await import('./player_input.mjs'):null;
if (passage && (!saveProbe || process.argv.includes('--trace-dialogue') ||
    (!resume && saveProbe.saves.list().length))) throw Error('--trace-passage requires a private save probe, empty for New Game');
const inventory=process.argv.includes('--trace-inventory')?(await import('./inventory_input.mjs')).inventoryRoute():null;
const perspective=process.argv.includes('--trace-perspective')?(await import('./perspective_input.mjs')).perspectiveRoute():null;
const contact=process.argv.includes('--trace-contact')?(await import('./contact_input.mjs')).contactRoute():null;
const pickup=process.argv.includes('--trace-pickup')?(await import('./pickup_input.mjs')).pickupRoute():null;
const followAmbush=process.argv.includes('--follow-ambush');
const continuous=process.argv.includes('--continuous-gear');
const pitExtra=continuous?(await import('./passage_input.mjs')).livePitExtra:0;
if (continuous && (!passage || resume || !process.argv.includes('--pit-gear') || process.argv.includes('--save-gear')))
  throw Error('--continuous-gear requires New Game and --pit-gear');
const walk=process.argv.includes('--walk-passage')?
  (await import('./passage_walk.mjs')).passageWalk({follow:followAmbush,continuous}):null;
if (followAmbush && !walk) throw Error('--follow-ambush requires --walk-passage');
if (walk && !(passage && (resume || continuous))) throw Error('--walk-passage requires --trace-passage --trace-continue');
if (walk) build.passageWalk=walk.route;
if (process.argv.includes('--pit-combat')) {
  if (!followAmbush) throw Error('--pit-combat requires --follow-ambush');
  walk.combat=(await import('./pit_input.mjs')).pitCombat(pitExtra);
  build.pitCombat=walk.combat.record;
}
if (process.argv.includes('--pit-loot')) {
  if (!walk?.combat) throw Error('--pit-loot requires --pit-combat');
  walk.loot=(await import('./pit_loot.mjs')).pitLoot(pitExtra);
  build.pitLoot=walk.loot.record;
}
if (process.argv.includes('--pit-gear')) {
  if (!walk?.loot) throw Error('--pit-gear requires --pit-loot');
  walk.gear=(await import('./pit_gear.mjs')).pitGear(pitExtra);
  build.pitGear=walk.gear.record;
}
const restoreDungeon=process.argv.includes('--restore-dungeon');
const fromHall=process.argv.includes('--from-hall');
const fromSewer=process.argv.includes('--from-sewer');
const fromSanctum=fromSewer || process.argv.includes('--from-sanctum');
const fromSign=process.argv.includes('--from-sign');
const fromSubterrane=fromSign || process.argv.includes('--from-subterrane');
const fromChest=process.argv.includes('--from-chest');
const fromTripwire=fromChest || process.argv.includes('--from-tripwire');
const fromCavern=fromTripwire || process.argv.includes('--from-cavern');
if (fromSanctum && (!restoreDungeon || fromSubterrane || fromCavern || fromHall || process.argv.includes('--magic-walk')))
  throw Error('expected Sanctum Continue');
if (fromSubterrane && (!restoreDungeon || fromCavern || fromHall || process.argv.includes('--magic-walk')))
  throw Error('expected Imperial Subterrane Continue');
if (fromTripwire && (process.argv.includes('--from-cavern') || process.argv.includes('--sneak-walk')))
  throw Error('incompatible cavern checkpoint');
if (fromCavern && (!restoreDungeon || fromHall || process.argv.includes('--magic-walk')))
  throw Error('expected Natural Caverns Continue');
if (fromHall && (!restoreDungeon || process.argv.includes('--magic-walk'))) throw Error('expected lower hall Continue');
const sneakPath=process.argv.includes('--sneak-walk')?JSON.parse(process.env.REOBLIVION_SNEAK_PATH):null;
const sneak=sneakPath?(await import('./sneak_input.mjs')).sneakWalk(sneakPath.slice(0,10)):null;
const saveChest=process.argv.includes('--save-chest');
const liveChest=process.argv.includes('--loot-chest');
const lootChest=saveChest || liveChest;
if (saveChest && (continuous || liveChest)) throw Error('--save-chest requires a restored run without --loot-chest');
const pushLogs=lootChest || process.argv.includes('--push-logs');
const saveSubterrane=process.argv.includes('--save-subterrane');
const leaveCamp=saveSubterrane || process.argv.includes('--enter-subterrane');
const camp=leaveCamp || process.argv.includes('--camp-walk')?
  (await import('./camp_input.mjs')).campWalk(JSON.parse(process.env.REOBLIVION_CAMP_PATH),leaveCamp,saveSubterrane,process.argv.includes('--heal-camp'),continuous,
    continuous && process.env.REOBLIVION_RETURN_PATH?JSON.parse(process.env.REOBLIVION_RETURN_PATH):undefined):null;
if (camp && (continuous ? !liveChest || saveSubterrane : !fromChest))
  throw Error('camp requires a restored or live chest without a continuous save');
if (camp) build.camp=camp.record;
const saveSign=process.argv.includes('--save-sign');
const chooseSign=saveSign || process.argv.includes('--choose-sign');
const meetEmperor=chooseSign || process.argv.includes('--meet-emperor');
const ambush=meetEmperor || process.argv.includes('--ambush-walk')?
  (await import('./ambush_input.mjs')).ambushWalk(JSON.parse(process.env.REOBLIVION_AMBUSH_PATH),meetEmperor,chooseSign,saveSign):null;
if (ambush && (continuous ? !leaveCamp || saveSign : !fromSubterrane || fromSign))
  throw Error('ambush requires a live Subterrane arrival or checkpoint');
if (ambush) build.ambush=ambush.record;
const exitKey=process.argv.includes('--exit-key');
const chooseClass=exitKey || process.argv.includes('--choose-class');
const defend=chooseClass || process.argv.includes('--defend-sanctum');
const amulet=defend || process.argv.includes('--amulet-walk')?
  (await import('./amulet_input.mjs')).amuletWalk(JSON.parse(process.env.REOBLIVION_AMULET_PATH),defend,chooseClass,exitKey):null;
if (amulet && !fromSanctum) throw Error('amulet needs Sanctum checkpoint');
if (amulet) build.amulet=amulet.record;
const saveSewer=process.argv.includes('--save-sewer');
const sewer=saveSewer || process.argv.includes('--sewer-walk')?
  (await import('./sewer_input.mjs')).sewerWalk(JSON.parse(process.env.REOBLIVION_SEWER_PATH),saveSewer):null;
if (sewer && (!fromSanctum || amulet || fromSewer)) throw Error('sewer needs exit key checkpoint');
if (sewer) build.sewer=sewer.record;
const restoreExterior=process.argv.includes('--restore-exterior');
if (restoreExterior && (!passage || !resume || restoreDungeon || walk || retreat ||
    ['--leave-sewer','--escape-walk','--restore-gear'].some(flag=>process.argv.includes(flag))))
  throw Error('--restore-exterior requires an independent passage Continue');
const leaveSewer=process.argv.includes('--leave-sewer');
const cross=process.argv.includes('--cross-water');
const returns=process.argv.includes('--sewer-returns')?Number(process.argv[process.argv.indexOf('--sewer-returns')+1]):0;
if (process.argv.includes('--sewer-returns') && (!returns || cross)) throw Error('invalid return mode');
if ((cross || returns) && !restoreExterior) throw Error('outdoor travel needs --restore-exterior');
const saveGate=process.argv.includes('--save-gate');
if (saveGate && (leaveSewer || restoreExterior)) throw Error('save before leaving the sewer');
const escapeWalk=restoreExterior || leaveSewer || saveGate || process.argv.includes('--escape-walk')?
  (await import('./escape_input.mjs')).escapeWalk(restoreExterior?null:JSON.parse(process.env.REOBLIVION_ESCAPE_PATH),
    leaveSewer,saveGate,restoreExterior?n=>n>100:undefined,restoreExterior,
    returns?(await import('./exterior_return.mjs')).sewerReturns(returns):
    cross?(await import('./exterior_walk.mjs')).crossWater():undefined):null;
if (escapeWalk && !fromSewer && !restoreExterior) throw Error('escape needs the ladder checkpoint');
if (escapeWalk) build.escape=escapeWalk.record;
const saveSanctum=process.argv.includes('--save-sanctum');
const enterSanctum=saveSanctum || process.argv.includes('--enter-sanctum');
const sanctum=enterSanctum || process.argv.includes('--sanctum-walk')?
  (await import('./sanctum_input.mjs')).sanctumWalk(JSON.parse(process.env.REOBLIVION_SANCTUM_PATH),enterSanctum,saveSanctum):null;
if (sanctum && !fromSign) throw Error('Sanctum approach requires birthsign checkpoint');
if (sanctum) build.sanctum=sanctum.record;
const detour=pushLogs || process.argv.includes('--fire-walk')?
  (await import('./fire_input.mjs')).fireWalk(JSON.parse(process.env.REOBLIVION_FIRE_PATH),pushLogs,saveChest,lootChest):null;
if (fromChest && (detour || process.argv.includes('--from-tripwire'))) throw Error('conflicting chest checkpoint');
if (detour && !fromTripwire && !(continuous && process.argv.includes('--tripwire-walk')))
  throw Error('fire walk requires a restored or live tripwire crossing');
if (detour) build.fire=detour.record;
const saveTripwire=process.argv.includes('--save-tripwire');
if (saveTripwire || process.argv.includes('--tripwire-walk')) {
  if (!sneak) throw Error('expected sneak walk');
  sneak.tripwire=(await import('./tripwire_input.mjs')).tripwireWalk(sneakPath,saveTripwire,continuous);
  build.tripwire=sneak.tripwire.record;
}
if (sneak && !fromCavern && !(continuous && process.argv.includes('--cavern-walk')))
  throw Error('sneak walk requires --from-cavern or continuous cavern entry');
if (continuous && saveTripwire) throw Error('unexpected --save-tripwire in continuous route');
if (sneak) build.sneak=sneak.record;
const saveCavern=process.argv.includes('--save-cavern');
const cavern=process.argv.includes('--cavern-walk')?
  (await import('./cavern_input.mjs')).cavernWalk(JSON.parse(process.env.REOBLIVION_CAVERN_PATH),saveCavern,continuous):null;
if (saveCavern && !cavern) throw Error('--save-cavern requires --cavern-walk');
if (cavern && !fromHall && !(continuous && process.argv.includes('--hall-walk')))
  throw Error('cavern walk requires --from-hall or continuous lower hall');
if (continuous && saveCavern) throw Error('unexpected --save-cavern in continuous route');
if (cavern) build.cavern=cavern.record;
const magic=process.argv.includes('--magic-walk')?(await import('./magic_input.mjs')).magicWalk(continuous && process.argv.includes('--zombie-walk')):null;
if (magic && !restoreDungeon && !(continuous && process.argv.includes('--enter-dungeon')))
  throw Error('--magic-walk requires --restore-dungeon or continuous dungeon entry');
if (magic) build.magic=magic.record;
const hall=process.argv.includes('--hall-walk');
const saveHall=process.argv.includes('--save-hall');
if (saveHall && continuous) throw Error('unexpected --save-hall in continuous route');
if (saveHall && !hall) throw Error('--save-hall requires --hall-walk');
if (hall && !process.argv.includes('--zombie-walk')) throw Error('--hall-walk requires --zombie-walk');
if (process.argv.includes('--zombie-walk')) {
  if (!magic) throw Error('--zombie-walk requires --magic-walk');
  magic.zombie=(await import('./zombie_input.mjs')).zombieWalk(hall,saveHall,continuous);
  build.zombie=magic.zombie.record;
}
const restoreGear=process.argv.includes('--restore-gear');
if (restoreDungeon && (!passage || !resume || walk || restoreGear)) throw Error('expected passive dungeon Continue');
const saveGear=process.argv.includes('--save-gear');
if ((saveGear && !walk?.gear) || (restoreGear && (!passage || !resume || walk)))
  throw Error('expected --save-gear with --pit-gear or --restore-gear with passive Continue');
const gearCheck=saveGear || restoreGear?(await import('./gear_checkpoint.mjs')).gearCheckpoint(restoreGear):null;
if (gearCheck) build.gearCheck=gearCheck.record;
const thief=process.argv.includes('--take-thief')?(await import('./thief_input.mjs')).searchThief():null;
const saveDungeon=process.argv.includes('--save-dungeon');
if (saveDungeon && !process.argv.includes('--enter-dungeon')) throw Error('--save-dungeon requires --enter-dungeon');
const dungeon=process.argv.includes('--enter-dungeon');
const shaman=process.argv.includes('--search-shaman')?(await import('./shaman_input.mjs')).searchShaman(continuous?4400:dungeon?1850:1500):null;
if (shaman && !thief) throw Error('--search-shaman requires --take-thief');
if (shaman) build.shaman=shaman.record;
const breach=process.argv.includes('--walk-breach')?(await import('./breach_input.mjs')).breachWalk(thief,shaman,continuous?2400:825):null;
if (thief && !breach) throw Error('--take-thief requires --walk-breach');
if (thief) build.thief=thief.record;
if (continuous && breach && (!dungeon || saveDungeon)) throw Error('expected --enter-dungeon without --save-dungeon');
if (breach && !restoreGear && !continuous) throw Error('--walk-breach requires --restore-gear');
if (breach) build.breach=breach.record;
if (dungeon) {
  if (!shaman) throw Error('--enter-dungeon requires --search-shaman');
  breach.dungeon=(await import('./dungeon_input.mjs')).enterDungeon(saveDungeon,continuous && !!magic);
  build.dungeon=breach.dungeon.record;
}
if (pitVoiceReads) build.pitVoiceReads=pitVoiceReads;
const gate=continuous?(await import('./continuous_input.mjs')).continuousGear({dialogue,walk,breach,magic,cavern,sneak,detour,camp,ambush,
  chestState:camp?(await import('./chest_input.mjs')).chestState:undefined,
  trapState:detour?(await import('./tripwire_input.mjs')).trapState:undefined,
  progress:process.argv.includes('--trace-progress')?row=>console.error(JSON.stringify(row)):undefined
}):escort || process.argv.includes('--trace-gate')?(await import('./gate_input.mjs')).gateRoute(undefined,{
  chestState:fromChest?(await import('./chest_input.mjs')).chestState:undefined,
  detour:escapeWalk??sewer??amulet??sanctum??ambush??camp??detour,trapState:fromTripwire && !fromChest?(await import('./tripwire_input.mjs')).trapState:undefined,
  escort,retreat,dialogue,passage:passage && !restoreExterior,walk,gearCheck,breach,
  restoreDungeon,fromHall,fromCavern,fromTripwire,fromSubterrane,fromSign,fromSanctum,fromSewer,cavern,sneak,magic,progress:process.argv.includes('--trace-progress')?row=>console.error(JSON.stringify(row)):undefined
}):null;
const quick=process.argv.includes('--trace-quicksave');
const actions=[inventory,perspective,contact,pickup,gate].filter(Boolean);
if (actions.length && (!controls || quick || actions.length>1))
  throw Error('use --trace-player with only one of inventory, perspective, contact, pickup, gate or quicksave');
const player=controls?.playerRoute({resume,quick,action:actions[0]});
if (quick && !(player && saveProbe)) throw Error('--trace-quicksave needs --trace-player and save probe');
if (player && !traceDone) throw Error('--trace-player needs --trace-done');
if (player) {build.player=player.samples;build.playerPolls=player.polls;build.quest=player.quest;}
if (continuous) build.continuous=gate.record;
if (gate?.passage) build.passage=gate.passage;
const sceneLimit=returns?7000:cross?2800:escort?Math.max(gate.end,amulet?.duration??0)+240:player?480:120;
const traceRace=traceDone || process.argv.includes('--trace-race');
if (traceRace && !followScene) throw Error('--trace-race needs --follow-scene');
if (resume && !saveProbe?.saves.list().length) throw Error('Continue needs an existing save probe');
const race=traceRace && !resume?(await import('./race_input.mjs')).raceRoute(w,layout.regions.heap,traceDone):null;
if (race) build.race=race.result;
const menuDriver=process.argv.includes('--step-menu')?{...w,run_watched:undefined}:w;
const newGame=worldRun?(await import('./new_game_input.mjs')).newGameRoute(menuDriver,layout.regions.heap,race,{resume}):null;
if (newGame) {
  if (!gate || noWorldFX) services.push(newGame.provider);
  build.newGame=newGame.result;
}
const profileContainer=process.argv.includes('--profile-container');
if (profileContainer && !breach) throw Error('--profile-container requires --walk-breach');
let windowStart,waitMs=0,waits=0,slices=0;
const sampler=profileScene || profileContainer?(await import('./perf/scene_blocks.mjs')).sceneBlocks(w):null;
let sampling,sceneCalls;
const driver=sampler?{...w,run:n=>sampling?sampler.run(n):newGame.driver.run(n)}:newGame?.driver??w;
if (escort) {
  const music=build.music={events:[],packets:0,bytes:0};
  gate.soundProfile.music=({type,id,bytes,size})=>{
    if (bytes) {music.packets++;music.bytes+=bytes.length;}
    else if (type!=='volume') music.events.push({n:build.sceneSwaps??0,type,id,size});
  };
}
const runtime=createRuntime(driver,{profile,layout,imports,mark,services,soundProfile:gate?.soundProfile,graphicsProfile:forms?{bc:true,cube:process.argv.includes('--trace-cubes')}:undefined});
let tableProbe;
if (process.argv.includes('--scan-vtables')) {
  const {liveTables}=await import('./analyze/live_tables.mjs');
  const audit=JSON.parse(await readFile(new URL('../analysis/tes4-1.0.228-cb6aa2fb/aot-gaps.json',import.meta.url)));
  tableProbe=liveTables(runtime,audit,build.wasmSha256);
}
if (forms || process.argv.includes('--mock-renderer')) {
  const pairs=[];
  if (traceScene) for (const name of ['program-pair','scene-pass-pair']) {
    const url=new URL('../reports/tes4-1.0.228-cb6aa2fb/'+name+'.json',import.meta.url);
    pairs.push(JSON.parse(await readFile(url)));
  }
  const {programLayout,packConstants}=traceScene?await import('../web/gpu/programmable.mjs'):{};
  const programs=traceScene?(await import('./trace_program.mjs')).tracePrograms(sha):null;
  if (programs) build.programCache=programs.stats;
  const currentCell=restoreExterior || restoreDungeon || breach?.dungeon?()=>{
    const player=readWord(0xad51d4),cell=player && readWord(player+0x40);
    return cell && readWord(cell+12);
  }:undefined;
  const {target}=mockDisplay({menu:forms,world:worldRun,replay,currentCell,sceneSwaps:()=>build.sceneSwaps,
    cross,returning:!!returns,leavingSewer:()=>restoreExterior || leaveSewer && !!escapeWalk.record.result,fromCavern,fromSubterrane,fromSanctum,fromSewer:fromSewer || restoreExterior});
  if (forms) {
    build.testPlugin=plugin.name;
    build.presents=0;
    const frame=build.frames={colorClears:0,depthStencilClears:0,draws:0,scissored:0};
    // Diagnostic-only black pixels. Never mistake a trace for GPU proof.
    if (process.argv.includes('--trace-done')) target.readTarget=async view=>{
      const {width,height,format,mip}=view;
      (build.simulatedReadbacks??=[]).push({width,height,format,mip});
      return new Uint8Array(width*height*4);
    };
    const {clear,drawIndexed}=target;
    let lastDraw=0;
    const bound=menuRun?mainMenuRun(runtime.guest,layout.regions.heap):null;
    if (bound) frame.run={count:0,draws:0};
    frame.menu=[];
    target.clear=(...args)=>{
      const [flags,color,z,stencil,surface]=args;
      if (surface) {
        const sp=runtime.registers[4],count=readWord(sp+8),rect=readWord(sp+12);
        const {width,height,mip,opaque,texture}=surface;
        const entry={site:readWord(sp),flags,color,z,stencil,width,height,mip,opaque,
          format:texture.layout.format,count,rect:count===1?[0,4,8,12].map(i=>readWord(rect+i)):null};
        frame.offscreenClears=(frame.offscreenClears??0)+1;
        frame.firstOffscreen??=entry;
        frame.lastOffscreen=entry;
        if (leaveSewer && escapeWalk.record.result && flags===7 && (width!==640 || height!==480))
          build.escape.exteriorTarget??=entry;
      }
      if (traceDone && flags===2) {
        const sp=runtime.registers[4],rect=readWord(sp+12);
        build.firstDepthOnly??={site:readWord(sp),count:readWord(sp+8),flags,color,z,stencil,
          offscreen:!!surface,rect:rect?[0,4,8,12].map(i=>readWord(rect+i)):null};
      }
      if (returns || leaveSewer && escapeWalk.record.result) {
        const id=currentCell();
        const item={id,flags,color,offscreen:!!surface,swap:build.sceneSwaps};
        build.escape.lastClear=item;
        if (id===0x5e3d && !surface && flags===1) build.escape.firstSky??=item;
      }
      const result=clear(...args);
      if (sewer && !surface && flags===1 && color===0x223129 && currentCell()===0x272f2) {
        build.sewer.firstFog??=build.sceneSwaps-player.quest.controlsAt+1;
        build.sewer.fogClears=(build.sewer.fogClears??0)+1;
      }
      if (enterSanctum && !surface && flags===1 && color===0x131c1c && currentCell()===0x22282) {
        build.sanctum.firstFog??=build.sceneSwaps-player.quest.controlsAt+1;
        build.sanctum.fogClears=(build.sanctum.fogClears??0)+1;
      }
      if (leaveCamp && (!continuous || build.continuous.campAt!==undefined && build.continuous.ambushAt===undefined) &&
          !surface && flags===1 && color===0x131c1c) {
        build.camp.firstFog??=build.sceneSwaps-player.quest.controlsAt+1-(build.continuous?.campAt??0);
        build.camp.fogClears=(build.camp.fogClears??0)+1;
      }
      if (build.cavern && (!continuous || build.continuous.cavernAt!==undefined && build.continuous.sneakAt===undefined) &&
          !surface && flags===1 && color===0x171814) {
        build.cavern.firstFog??=build.sceneSwaps-player.quest.controlsAt+1-(build.continuous?.cavernAt??0);
        build.cavern.fogClears=(build.cavern.fogClears??0)+1;
      }
      if (build.dungeon && (!continuous || build.continuous.wallAt!==undefined && build.continuous.magicAt===undefined) &&
          !surface && flags===1 && color===0x181a15) {
        build.dungeon.firstFog??=build.sceneSwaps-player.quest.controlsAt+1-(build.continuous?.wallAt??0);
        build.dungeon.fogClears=(build.dungeon.fogClears??0)+1;
      }
      if (args[0]&1) frame.colorClears++;
      else frame.depthStencilClears++;
      return result;
    };
    target.drawProgrammable=packet=>{
      const {stride,start,offset,indexSize,base,primitives,viewport,cull,compare,write,mask}=packet;
      build.frames.programStrip={stride,start,offset,indexSize,base,primitives,viewport,cull,compare,write,mask,
        offscreen:!!packet.color,images:packet.images.map(({image,s,u,v,mip,min,mag})=>image===null?{index:s.index,unbound:s.type}:({
          index:s.index,format:image.layout.format,width:image.layout.width,height:image.layout.height,
          lod:image.lod,u,v,mip,min,mag}))};
      if (replay) {
        // Private pipe to accept_program_pair. Never put guest data in the trace report.
        if (packet.streams || base || offset || start || indexSize!==2 || primitives!==109) throw Error('unexpected strip');
        const encode=data=>Buffer.from(data).toString('base64');
        const indices=packet.indices.shadow.slice(0,(primitives+2)*2);
        const count=1+Math.max(...new Uint16Array(indices.buffer));
        const vertices=packet.vertices.shadow.slice(0,count*stride);
        if (count>45 || vertices.length!==count*stride) throw Error('invalid vertex extent');
        const banks=Object.fromEntries(['vs','ps'].map(stage=>[stage,
          Object.fromEntries(Object.entries(packet.constants[stage]).map(([k,v])=>[k,encode(v)]))]));
        const images=packet.images.map(({image})=>({count:image.layout.levels.length,
          data:encode(image.texture.shadow)}));
        replayStrip={vertices:encode(vertices),indices:encode(indices),banks,images,scissor:packet.scissor,
          hashes:[sha(packet.vs.words),sha(packet.ps.words)]};
      }
      if (traceScene) {
        // The default requires a recorded browser link. In discovery mode,
        // keep CPU-only links separate until they can be verified on WebGPU.
        const scene=frame.simulated??={draws:0,primitives:0};
        const stages=['vs','ps'];
        const hashes=stages.map(k=>programs.digest(packet[k].words));
        const pair=pairs.find(row=>stages.every((k,i)=>hashes[i]===row.records[k].sha256));
        if (!pair && !linkScene) {
          scene.nextHashes=hashes;
          return {pending:'unverified shader pair'};
        }
        const translator=target.shaders.translator;
        try {
          const pixel=programs.pixel(translator,packet.ps,packet.alphaTest,packet.lodBias,packet.cubeMask);
          if (packet.cubeMask) scene.boundCubes??={mask:packet.cubeMask,version:packet.ps.words[0],hashes};
          const layout=programLayout(translator,packet.vs,pixel,packet.elements,packet.streams??[{slot:0,stride}],packet);
          const vertex=programs.vertex(translator,packet.vs,layout);
          if (!linkScene && (packet.blend || !isDeepStrictEqual(layout,pair.layout) || !packet.color ||
              indexSize!==2 || !write || mask!==7))
            return {pending:'unverified program layout or state'};
          for (const k of stages) {
            const ref=(k==='ps'?pixel.result:vertex).reflection;
            packConstants(new Uint8Array(ref.uniformBytes),ref,packet.constants[k],viewport[2],viewport[3],
                          k==='ps'?packet.alphaTest:null,packet.images);
          }
        } catch (error) {
          scene.nextHashes=hashes;
          return {pending:'program link: '+error.message};
        }
        for (const {image,s} of packet.images) if (image===null) {
          const unbound=scene.unbound??={};
          const key=s.type+'/'+s.index;
          unbound[key]=(unbound[key]??0)+1;
        }
        if (!packet.color) {
          scene.backBuffer=(scene.backBuffer??0)+1;
          scene.firstBackBuffer??={...frame.programStrip,draw:scene.draws+1,strip:packet.strip,depth:packet.depth};
        }
        if (!packet.depth) {
          scene.noDepth=(scene.noDepth??0)+1;
          scene.firstNoDepth??={...frame.programStrip,draw:scene.draws+1,strip:packet.strip};
        } else if (compare!==4) {
          const tests=scene.depthTests??={};
          tests[compare]=(tests[compare]??0)+1;
        }
        if (packet.blend) {
          scene.blended=(scene.blended??0)+1;
          scene.firstBlend??={...packet.blend,write,mask,base,primitives,draw:scene.draws+1};
        }
        if (!packet.strip) {
          scene.lists=(scene.lists??0)+1;
          scene.firstList??={primitives,stride,indexSize};
        }
        if (packet.alphaTest) {
          scene.alphaDraws=(scene.alphaDraws??0)+1;
          scene.firstAlpha??={...packet.alphaTest,primitives};
        }
        if (pair) {
          const counts=scene.pairs??={};
          const key=pair.records.vs.index+'/'+pair.records.ps.index;
          counts[key]=(counts[key]??0)+1;
        } else {
          const links=scene.cpuLinks??=[];
          let row=links.find(r=>r.vs===hashes[0] && r.ps===hashes[1]);
          if (!row) {
            if (links.length>=128) return {pending:'scene program limit'};
            row={vs:hashes[0],ps:hashes[1],first:scene.draws+1,draws:0,primitives:0};
            links.push(row);
          }
          row.draws++;
          row.primitives+=primitives;
        }
        scene.draws++;
        scene.primitives+=primitives;
        frame.draws++;
        return 0;
      }
      return {pending:'programmable strip needs WebGPU'};
    };
    target.drawIndexed=packet=>{
      if (resume && packet.blend) {
        const counts=build.fixedBlendCounts??={};
        const key=packet.blend.src+'/'+packet.blend.dst;
        counts[key]=(counts[key]??0)+1;
      }
      const result=drawIndexed(packet);
      if (result===0 && packet.alphaTest && build.camp && (!continuous || build.continuous.campAt!==undefined && build.continuous.ambushAt===undefined)) {
        const counts=build.camp.fixedAlpha??={};
        const key=packet.alphaTest.func+'/'+packet.alphaTest.reference;
        counts[key]=(counts[key]??0)+1;
      }
      if (result===0) {
        frame.draws++;
        race?.draw(packet);
        player?.draw(packet);
        if (packet.color) {
          frame.offscreenDraws=(frame.offscreenDraws??0)+1;
          const {width,height,mip,opaque}=packet.color;
          frame.firstOffscreenDraw??={width,height,mip,opaque,primitives:packet.primitives,
            indexSize:packet.indexSize,strip:packet.strip,viewport:packet.viewport};
        }
        if (packet.nullStage) frame.nullStageDraws=(frame.nullStageDraws??0)+1;
        if (packet.strip) {
          frame.strips=(frame.strips??0)+1;
          frame.firstStrip??={primitives:packet.primitives,indexSize:packet.indexSize,
            normalOnly:packet.normalOnly,mipFilter:packet.mipFilter,secondLight:!!packet.lighting?.second,
            mipLevels:packet.image?.layout.levels.length};
        }
        if (packet.scissor) frame.scissored++;
      }
      return result;
    };
    target.present=()=>{
      if (build.graphUnavailable?.length && frame.menu.length<12)
        frame.menu.push([build.presents+1,frame.draws-lastDraw,frame.colorClears]);
      const draws=frame.draws-lastDraw;
      lastDraw=frame.draws;
      build.presents++;
      pages.present();
      if (followScene && frame.simulated?.backBuffer) {
        const index=build.sceneSwaps=(build.sceneSwaps??0)+1;
        if (player) {
          if (restoreGear && index<=120) gearCheck.loading(runtime,index);
          player.present(runtime,index);
          if (exitKey && amulet.record.save && !amulet.record.beforeSave) {
            const middle=amulet.record.beforeSave={saveStats:runtime.saves.stats()};
            captureSlots(middle);
          }
          if (saveTripwire && index===player.quest.controlsAt+sneak.duration) {
            const middle=build.tripwire.beforeSave={saveStats:runtime.saves.stats()};
            captureSlots(middle);
          }
          if (profileContainer && !build.containerProfile) {
            const {activate,container}=breach.record;
            if (activate && !sampling) {
              sceneCalls=runtime.stats().calls;
              sampling=true;
              windowStart=performance.now();
            }
            if (container && sampling) {
              sampling=false;
              build.containerProfile={ms:performance.now()-windowStart,waitMs,waits,slices,
                activate,container,draws,...sampler.snapshot(),calls:hostCalls(sceneCalls,runtime.stats().calls)};
            }
          }
          if (build.continuous?.wallAt!==undefined) pitFrame=undefined;
          else if (pitVoiceReads && gate.stages.at(-1)?.cg>=28) pitFrame=index-player.quest.controlsAt-(build.continuous?.pitAt??0);
          if (tableProbe && passage) {
            const stage=gate.stages.at(-1);
            tableProbe.passage(stage?.cg,stage?.mq,player.samples.at(-1)?.menus,build.pitCombat,build.pitLoot);
          }
          if (index===player.stopFrame()) {
            build.playerResult=controls.playerSummary(player);
            return {pending:'player route collected'};
          }
          if (index===sceneLimit) return {pending:'player timeout'};
        }
        if (tableProbe && [1,60,100].includes(index)) tableProbe.sample('scene-'+index);
        if (race) {
          newGame.scenePresent(runtime,index);
          if (index===(traceDone?sceneLimit:24)) return {pending:traceDone?'race done collected':'race input collected'};
        }
        const steps=build.sceneSteps??=[];
        if (index===1 || index%10===0) {
          const {startVA,endVA}=layout.regions.heap;
          const candidates=new Map();
          const menus=player?.quest.controlsAt?activeMenuSnapshot(runtime,candidates):
            menuSnapshot(runtime.guest,[{base:Number(startVA),size:Number(endVA)-Number(startVA)}],false,candidates);
          steps.push({index,draws,programs:frame.simulated.draws,graph:build.graphUnavailable?.length??0,
            menus:menus.map(m=>m.menuId),candidates:[...candidates.values()]});
        }
        if (index===sceneLimit) return {pending:'scene swap limit'};
        return 0;
      }
      if (profileScene && frame.simulated?.backBuffer) {
        if (!sampling) {
          sampling=true;
          sceneCalls=runtime.stats().calls;
        } else if (frame.simulated.backBuffer===13) {
          build.sceneProfile={...sampler.snapshot(),calls:hostCalls(sceneCalls,runtime.stats().calls),
            intervals:12,draws:frame.simulated.draws};
          return {pending:'scene profile collected'};
        }
      }
      if (bound && frame.colorClears && !newGame?.result.entry) {
        const run=frame.run;
        if (draws && bound()) {
          if (!run.count) run.first=build.presents;
          run.draws+=draws;
          run.count++;
          newGame?.present(runtime,run.count,draws);
          // The native fade waits on elapsed time. A fast mock display
          // may still be waiting for the second reply at swap 120.
          const cap=newGame?240:120;
          if (run.count===cap) return {pending:cap+' menu presentations'};
        } else if (run.count) return {pending:'menu continuity broken'};
      }
      return build.presents>=(menuRun?360:180)?{pending:'trace presentation limit'}:0;
    };
  }
  if (forms || process.argv.includes('--d9wg')) {
    const {localShaders}=await import('./display_fixture.mjs');
    target.shaders=await localShaders();
    build.translator='v86';
  }
  runtime.attachDisplay(target);
  build.mockDisplay=true;
}
const pools=[];
let failedReservations=0;
const history=new Array(128);
let serial=0;
const readWord=p=>p>=65536 && p+4<=runtime.guest.length ? runtime.view.getUint32(p,true) : undefined;
// At 00478DB6, ESP has advanced past the nine CreateTexture arguments
// and the return address. The image conversion has already queried its
// source, even if the next GetSurfaceLevel call never reaches a host stub.
function traceTexture(r) {
  if (!r.handled || (r.next!==0x478db6 && !r.eax)) return;
  const get=readWord,sp=r.esp;
  const event={thread:r.thread,site:r.site,next:r.next,result:r.eax,
    width:get(sp+8),height:get(sp+12),levels:get(sp+16),usage:get(sp+20),
    format:get(sp+24),pool:get(sp+28)};
  if (r.next===0x478db6) {
    const frame=sp+40,caller=get(frame+0x84);
    Object.assign(event,{caller,source:get(frame+0x28),destination:get(get(sp+32))});
    if (caller===0x541c1f) {
      const texture=get(frame+0x108),renderer=get(texture+0x10c),table=get(renderer);
      Object.assign(event,{texture,type:get(texture),renderer,table,getter:get(table+0x14)});
    }
  }
  const log=build.surfaceReads??=[];
  if (log.length===32) log.shift();
  log.push(event);
}
const traceSave=traceDone?saveTrace(build,runtime.guest,readWord,returns):null;
let stop,initialCalls,replayStrip;
let sliceLimit=forms?45000:8192;
for (let slice=0;slice<sliceLimit;slice++) {
  try {
    stop=runtime.run({limit:2048,blockBudget:forms?65536:4096,observe(r){
      if (player) player.observe(runtime,r);
      if (r.symbol==='@com!IDirect3DDevice9#23.CreateTexture') traceTexture(r);
      if (traceSave && r.symbol?.startsWith('kernel32.dll!')) traceSave(r);
      if (traceDone && r.symbol==='@com!IDirect3D9#10.CheckDeviceFormat' && readWord(r.esp+24)===5) {
        const calls=build.cubeFormats??=[];
        if (calls.length<40) calls.push([r.site,readWord(r.esp+20),readWord(r.esp+28),r.eax]);
      }
      if (traceDone && r.symbol==='@com!IDirect3DDevice9#25.CreateCubeTexture') {
        const [edge,levels,usage,format,pool]=[8,12,16,20,24].map(i=>readWord(r.esp+i));
        const request={edge,levels,usage,format,pool,site:r.site,result:r.eax};
        build.firstCube??=request;
        if (usage&1) build.renderCube??=request;
      }
      if (r.symbol==='@com!IDirectSound8#4.GetCaps') {
        const desc=runtime.view.getUint32(r.esp+8,true);
        if (desc>=65536 && desc<=runtime.guest.length-4) r.size=runtime.view.getUint32(desc,true);
      }
      if (r.symbol==='kernel32.dll!VirtualAlloc') {
        r.args=[1,2,3,4].map(i=>runtime.view.getUint32(r.esp+4*i,true));
        if (r.site===0x402323) {
          if (!r.eax) failedReservations++;
          else pools.push({base:r.eax,size:r.args[1]});
        }
      }
      history[serial++%history.length]=r;
    }});
  } catch (e) {
    process.exitCode=1;
    const pc=w.pc()>>>0;
    stop={reason:e.message,pc,symbol:imports.find(i=>Number(i.stubVA)===pc)?.name,
      site:w.last()>>>0,esp:runtime.registers[4],registers:[...runtime.registers]};
    break;
  }
  if (newGame?.result.entry && build.startPresent===undefined) {
    if (stop.pc!==newGame.result.entry || stop.reason!=='budget') throw Error('New Game stop mismatch');
    // Charge the loading trace separately from startup and dialog input.
    // This transition is observed only once. Keep the presentation cap.
    sliceLimit=slice+1+(continuous && cavern?1440000:passage?720000:dialogue?520000:retreat?360000:escort?240000:75000);
    build.startPresent=build.presents;
    initialCalls=runtime.stats().calls;
    tableProbe?.sample('menu');
    pages.startDemand();
    newGame.continueRun({noWorldFX});
  }
  if (profileContainer && sampling) slices++;
  if (stop.reason==='io') {
    const begin=profileContainer && sampling?performance.now():null;
    await stop.ready;
    if (begin!==null) {waitMs+=performance.now()-begin;waits++;}
    continue;
  }
  if (!['budget','call-budget'].includes(stop.reason)) break;
  await new Promise(resolve=>setImmediate(resolve));
}
mark('stop');
if (tableProbe) {
  tableProbe.sample('stop');
  build.liveTables=tableProbe.summary();
}
if (initialCalls) build.loadingCalls=hostCalls(initialCalls,runtime.stats().calls);
if (forms) {
  build.pageReuse=pages.snapshot();
  if (leaveSewer && escapeWalk.record.exterior && stop.reason==='player route collected') {
    const {click,hud}=escapeWalk.record;
    const offset=build.pageReuse.firstUse.intervals.length-build.sceneSwaps+player.quest.controlsAt;
    escapeWalk.record.doorRanges=pages.firstRanges(offset+click+1,offset+hud);
  }
  if (sewer && sewer.record.hatch && stop.reason==='player route collected') {
    const {hatch,changes}=sewer.record;
    const loading=changes.find(r=>r.n>hatch.down && r.menus.includes(1007));
    const hud=changes.find(r=>r.n>loading?.n && r.id===0x272f2 && r.menus.includes(1004) &&
      !r.menus.some(i=>[1001,1007,1008,1009,1011].includes(i)));
    const offset=build.pageReuse.firstUse.intervals.length-sewer.duration;
    if (hud) sewer.record.doorRanges=pages.firstRanges(offset+hatch.down,offset+hud.n);
  }
  if (leaveCamp && camp.record.travel && stop.reason==='player route collected') {
    const {down,travel}=camp.record;
    const loading=travel.find(r=>r.menus.includes(1007));
    const hud=travel.find(r=>r.n>loading?.n && r.id===0x22288 && r.menus.includes(1004) &&
      !r.menus.some(i=>[1001,1007,1008,1009,1011].includes(i)));
    const offset=build.pageReuse.firstUse.intervals.length-camp.duration-(ambush?ambush.duration+1:0);
    if (hud) camp.record.doorRanges=pages.firstRanges(offset+down,offset+hud.n);
  }
  if (cavern && stop.reason==='player route collected') {
    const {down,changes}=cavern.record;
    const loading=changes.find(r=>r.n>down && r.menus.includes(1007));
    const hud=changes.find(r=>r.n>loading?.n && r.id===0x380bd && r.menus.includes(1004) &&
      !r.menus.some(i=>[1001,1007,1008,1009,1011].includes(i)));
    const following=build.continuous?.sneakAt===undefined?0:
      (sneak.tripwire?.duration??sneak.duration)+1+(detour?detour.duration+1:0)+(camp?camp.duration+1:0)+(ambush?ambush.duration+1:0);
    const offset=build.pageReuse.firstUse.intervals.length-cavern.duration-following;
    if (hud) cavern.record.doorRanges=pages.firstRanges(offset+down,offset+hud.n);
  }
  for (const [name,row] of Object.entries(readStats))
    row.pages64KiB=build.pageReuse.files[name.toLowerCase()]??0;
  const {startVA,endVA}=layout.regions.heap;
  const candidates=followScene?new Map():undefined;
  const menus=menuSnapshot(runtime.guest,
    [{base:Number(startVA),size:Number(endVA)-Number(startVA)}],false,candidates);
  if (candidates) build.candidates=[...candidates.values()];
  build.hud=menus.filter(m=>m.menuId===1004);
  build.menus=menus.filter(m=>m.menuId!==1004);
}
const trail=Array.from({length:Math.min(serial,history.length)},(_,i)=>
  history[(Math.max(0,serial-history.length)+i)%history.length]);
if (stop.symbol==='@com!IDirect3DDevice9#82.DrawIndexedPrimitive') {
  const {render,stage,sampler,lights,declaration,streams,programs}=runtime.drawSnapshot();
  const elements=[];
  if (declaration) {
    const view=new DataView(declaration.buffer,declaration.byteOffset,declaration.byteLength);
    for (let i=0;i<declaration.length-8;i+=8)
      elements.push([view.getUint16(i,true),view.getUint16(i+2,true),...declaration.slice(i+4,i+8)]);
  }
  const shaders=Object.fromEntries(Object.entries(programs).map(([stage,row])=>[stage,row && {
    sha256:createHash('sha256').update(row.bytes).digest('hex'),
    inputs:row.reflection?.inputs,samplers:row.reflection?.samplers,uniformBytes:row.reflection?.uniformBytes
  }]));
  stop.draw={elements,streams,shaders,render:Object.fromEntries(render),stage:Object.fromEntries([...stage].filter(([k])=>k<64)),
    sampler:Object.fromEntries([...sampler].filter(([k])=>k<64)),
    lights:[...lights.values()].filter(l=>l.enabled).map(l=>l.type)};
}
stop.registers=[...runtime.registers];
stop.thread??=runtime.stats().threads?.active??1;
if (stop.site>=0x400000 && stop.site<0xb59000) stop.siteRva=stop.site-0x400000;
// Preserve the arguments of the observed GetSurfaceLevel failure. The
// original 00478E20 block pushes three arguments and a return address.
if (stop.reason==='invalid' && stop.pc===0 && stop.site===0x478e20) {
  const get=readWord;
  const sp=stop.esp;
  // The callee repurposes its first argument as the format. At 00541C1A
  // the original pointer was loaded from the caller's [esp+0x78].
  if (get(sp)===0x478e30 && get(sp+0x94)===0x541c1f) {
    const texture=get(sp+0x118),renderer=get(texture+0x10c);
    stop.surface={caller:get(sp+0x94),texture,type:get(texture),renderer,table:get(renderer),
      getter:get(get(renderer)+0x14),source:get(sp+4),level:get(sp+8),destination:get(sp+0x28),
      levels:get(sp+0x24),width:get(get(runtime.registers[5]+0x54)),height:get(get(runtime.registers[5]+0x58)),
      format:runtime.registers[7],
      copies:runtime.stats().calls['d3dx9_27.dll!D3DXLoadSurfaceFromSurface']??0};
  }
}
if (stop.reason==='unmapped') {
  // This short search can cross into an adjacent table. It identifies leads
  // only. The offline graph still requires evidence for the caller and bounds.
  stop.candidates=[];
  const seen=new Set();
  for (const index of [1,6,5,3,7]) {
    const ptr=runtime.registers[index];
    if (ptr<65536 || ptr+4>runtime.guest.length || seen.has(ptr)) continue;
    seen.add(ptr);
    const base=runtime.view.getUint32(ptr,true);
    if (base<0x9eb000 || base>=0xaa1580 || base%4) continue;
    for (let offset=0;offset<512 && base+offset+4<=0xaa1580;offset+=4) {
      if (runtime.view.getUint32(base+offset,true)===stop.pc)
        stop.candidates.push({ptr,base,offset});
    }
  }
}
if (dialogue) build.dialogue=dialogue.events;
if (gate && !build.playerResult) build.gate={states:gate.states,stages:gate.stages,audio:gate.audio,party:gate.party,back:gate.back};
if (pickup && !build.playerResult) build.pickup={states:pickup.states,keys:pickup.keys};
if (contact && !build.playerResult) build.contact={states:contact.states.slice(-6),keys:contact.keys};
if (perspective) build.perspective={states:perspective.states,keys:perspective.keys,wheel:perspective.wheel};
if (inventory) build.inventory={states:inventory.states,keys:inventory.keys};
function captureSlots(out) {
  out.saveProbe=saveProbe.summary();
  if (passage) {
    out.saveDigests={};
    for (const leaf of ['autosave.ess','quicksave.ess','autosave.bak','quicksave.bak']) {
      const bytes=runtime.saves.read(saveDir+'\\'+leaf);
      if (bytes) out.saveDigests[leaf]=sha(bytes);
    }
  }
  if (quick || passage) out.slots=runtime.saves.list().map(({path,bytes})=>({quick:/^quicksave\.ess$/i.test(path),bytes}));
}
if (traceDone) build.saveStats=runtime.saves.stats();
if (saveProbe) {
  captureSlots(build);
  saveProbe.close();
}
const stack=[];
for (let i=0;i<(stop.symbol==='user32.dll!CreateWindowExA'?13:8) && stop.esp+4*i+4<=runtime.guest.length;i++)
  stack.push(runtime.view.getUint32(stop.esp+4*i,true));
if (['kernel32.dll!MoveFileA','kernel32.dll!DeleteFileA','kernel32.dll!CopyFileA'].includes(stop.symbol)) {
  stop.paths=stack.slice(1,stop.symbol==='kernel32.dll!DeleteFileA'?2:3).map(p=>{
    const data=runtime.guest.subarray(p,p+260),end=data.indexOf(0);
    return end<1?undefined:new TextDecoder().decode(data.subarray(0,end));
  });
}
if (['kernel32.dll!GetFileAttributesExA','kernel32.dll!GetFileAttributesA','kernel32.dll!CreateFileA','kernel32.dll!FindFirstFileA',
     'kernel32.dll!GetFullPathNameA','kernel32.dll!CreateDirectoryA'].includes(stop.symbol)) {
  const data=runtime.guest.subarray(stack[1],stack[1]+260);
  const end=data.indexOf(0);
  if (end>0) stop.path=new TextDecoder().decode(data.subarray(0,end));
  if (stop.symbol==='kernel32.dll!CreateFileA') {
    const [, ,access,share,security,creation,flags,template]=stack;
    stop.open={access,share,security,creation,flags,template};
  }
}
// At the NiStream indirect call the return address adds one word to ESP.
// The type count is a uint16 at caller ESP+0x14. Inspect only that table.
if (stop.reason==='unmapped' && stack[0]===0x70f740 && stack.length>=7) {
  const count=stack[6]&65535,table=stop.registers[5],slot=stop.registers[0];
  if (slot<count && count<=1024 && table>=65536 && table+4*count<=runtime.guest.length &&
      runtime.view.getUint32(table+slot*4,true)===stop.pc)
    stop.streamFactories=Array.from({length:count},(_,i)=>runtime.view.getUint32(table+i*4,true));
}
if (stop.symbol==='ole32.dll!CoCreateInstance') {
  const guid=p=>{
    if (p<65536 || p+16>runtime.guest.length) return;
    const bytes=runtime.guest.subarray(p,p+16);
    return [[3,2,1,0],[5,4],[7,6],[8,9],[10,11,12,13,14,15]].map(
      indices=>indices.map(i=>bytes[i].toString(16).padStart(2,'0')).join('')).join('-');
  };
  stop.clsid=guid(stack[1]);
  stop.iid=guid(stack[4]);
}
if (stop.symbol==='advapi32.dll!RegOpenKeyExA') {
  const name=runtime.guest.subarray(stack[2],stack[2]+260);
  const end=name.indexOf(0);
  if (end>0) stop.subkey=new TextDecoder().decode(name.subarray(0,end));
}
if (stop.symbol?.includes('PrivateProfile')) {
  const read=p=>{
    const s=runtime.guest.subarray(p,p+260);
    const end=s.indexOf(0);
    return end<0?undefined:new TextDecoder().decode(s.subarray(0,end));
  };
  stop.ini=[1,2,stop.symbol.endsWith('IntA')?4:6].map(i=>read(stack[i]));
}
if (process.argv.includes('--replay-strip')) {
  if (!replayStrip) throw Error('strip unavailable: '+stop.reason);
  console.log(JSON.stringify({strip:build.frames.programStrip,wasmSha256:build.wasmSha256,...replayStrip}));
} else console.log(JSON.stringify({build,stamps,stop,stack,readStats,pools,failedReservations,guestBytes:layout.guestBytes,profileIniBytes:runtime.profileIni()?.length,...runtime.stats(),trail},
  (key,v)=>Number.isInteger(v)&&v>=65536?'0x'+v.toString(16):v,2));
