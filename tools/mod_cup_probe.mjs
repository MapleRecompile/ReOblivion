// Local-only guest verification of an ESP FULL override. Use the original
// interaction scripts, keep all Mod files and saves in memory, and inspect
// the game's live menu text. No GPU or browser is required.
import {strict as assert} from 'node:assert';
import {masterModes,masterPack,masterSession,verifyMaster} from './mod_master_fixture.mjs';
import {cup,readCup,renameCup,verifyCup} from './mod_cup_fixture.mjs';
import {probeInputs,layer} from './mod_probe_inputs.mjs';
import {mockDisplay,localShaders} from './display_fixture.mjs';
import {unavailableBink} from './bink_fixture.mjs';
import {activeMenuSnapshot} from './hud_snapshot.mjs';
import {newGameRoute} from './new_game_input.mjs';
import {raceRoute} from './race_input.mjs';
import {playerRoute,playerSummary} from './player_input.mjs';
import {inventoryState,trait} from './inventory_input.mjs';
import {pickupRoute} from './pickup_input.mjs';
import {createRuntime} from '../web/host/runtime.mjs';
import {resolveModProfile} from '../web/vfs/mod_profile.mjs';
import {saveVolume} from '../web/vfs/saves.mjs';

const {game,base,layout,imports,wasmSha256,binary}=await probeInputs();
const modes=process.argv.slice(2);
const cross=modes[0]==='--masters';
if (cross) modes.shift();
const pack=cross?await masterPack(base):null;
const patch=pack?.get('Vessel.esp');
// The fixture ends with the single 60-byte REFR, its first field is NAME.
const localReference=patch?.readUInt32LE(patch.length-60+26);
const original=cross?null:await readCup(base);
const first='Copper Cup',second='Lapis Cup';
const installed=cross?[]:await Promise.all([first,second].map(name=>
  layer(name.split(' ')[0].toLowerCase(),'Data/'+name+'.esp',renameCup(original,name),Date.UTC(2020,0,1))));
const cases={base:[],single:[first],forward:[first,second],reverse:[second,first],disabled:[]};
function texts({guest,view},menuId) {
  const word=p=>view.getUint32(p,true),root=word(word(0xabee6c)+4*(menuId-1001));
  if (!root) return [];
  const owner=word(root+0x44);
  assert.equal(word(owner+4),root);
  assert.equal(word(owner+32),menuId);
  const todo=[root],seen=new Set(todo),matches=[];
  for (const tile of todo) {
    for (let n=word(tile+0x34);n;n=word(n)) {
      const child=word(n+8);
      assert.ok(child && !seen.has(child) && seen.size<4096 && word(child+16)===tile);
      todo.push(child);
      seen.add(child);
    }
    for (let n=word(tile+0x18),i=0;n;n=word(n)) {
      assert.ok(++i<=256);
      const value=word(n+8),key=view.getUint16(value+0x18,true);
      if (key!==0xfaf && key!==0xfde) continue;
      const p=word(value+8);
      if (!p || p<65536 || p>=guest.length) continue;
      const bytes=guest.subarray(p,p+128),end=bytes.indexOf(0);
      if (end<0) continue;
      const text=String.fromCharCode(...bytes.subarray(0,end));
      if ([cup.name,first,second].includes(text)) {
        const parent=word(tile+16),at=t=>[0xfa8,0xfa1,0xfca,0xfcb].map(k=>trait(view,t,k));
        matches.push({menuId,key,text,tile:at(tile),parent:parent?at(parent):null});
      }
    }
  }
  return matches;
}

async function run(mode,generation) {
  const order=cases[mode];
  assert.ok(cross?masterModes.includes(mode):Array.isArray(order));
  const {mount,pluginPlan,lock}=cross?await masterSession(base,pack,mode):await resolveModProfile({base,installed,generation,profile:{
    id:'cup',packagesLowToHigh:mode==='base'?[]:installed.map(layer=>layer.id),
    pluginsEarlyToLate:['Oblivion.esm',...order.map(name=>name+'.esp')]}});
  const {exports:w}=await WebAssembly.instantiate(binary);
  const heap=layout.regions.heap;
  const race=raceRoute(w,heap,true),route=newGameRoute(w,heap,race);
  const form=cross && mode!=='detached'?(mode==='shifted'?0x02000800:0x01000800):cup.id;
  const action=pickupRoute({form}),player=playerRoute({action});
  const saves=saveVolume();
  const rt=createRuntime(route.driver,{layout,imports,profile:{mount,pluginPlan,saves},
    graphicsProfile:{bc:true,cube:true},soundProfile:{lateVoiceReturnVA:0x6962ae,emit(){},music(){}},
    services:[unavailableBink(w,imports).provider]});
  const {target}=mockDisplay({menu:true,world:true});
  target.shaders=await localShaders();
  let draws=0,menu=0,loading=false,presents=0,scene=false,frame=0,programs=0,elapsed;
  // Only the save-thumbnail readback uses black pixels in this mock.
  target.readTarget=async({width,height})=>new Uint8Array(width*height*4);
  target.drawProgrammable=packet=>{
    assert.ok(packet.vs && packet.ps && packet.primitives);
    programs++;
    if (loading && !packet.color) scene=true;
    return 0;
  };
  const draw=target.drawIndexed;
  target.drawIndexed=packet=>{
    const status=draw(packet);
    if (!status) {
      draws++;
      race.draw(packet);
      player.draw(packet);
      if ([105,178].includes(elapsed) && packet.colored)
        (elapsed===105?aimDraws:bagDraws).push([packet.primitives/2,packet.world[12],packet.world[14]]);
    }
    return status;
  };
  let hud,inventory;
  const aimDraws=[],bagDraws=[];
  target.present=()=>{
    presents++;
    if (presents%100===0) console.error(mode,'presents',presents,'scene',frame);
    if (scene) {
      ++frame;
      player.present(rt,frame);
      route.scenePresent(rt,frame);
      elapsed=frame-player.quest.controlsAt;
      if (elapsed===106) {
        const ids=player.samples.at(-1).menus;
        hud=ids.flatMap(id=>texts(rt,id));
      }
      if (elapsed===179) {
        assert.ok(inventoryState(rt).active);
        inventory=texts(rt,1002);
      }
      if ([140,142,160,162].includes(elapsed))
        rt.receiveInput({type:[140,160].includes(elapsed)?'keydown':'keyup',code:elapsed<150?'Tab':'F2'});
    } else if (!loading && draws && activeMenuSnapshot(rt).some(r=>r.menuId===1044 && r.bound.length===7)) {
      route.present(rt,++menu,draws);
    }
    draws=0;
    return 0;
  };
  rt.attachDisplay(target);
  let calls=0;
  while (calls<170000000 && presents<1000 && elapsed!==179) {
    calls++;
    const r=frame>=85?rt.step(65536):rt.poll(65536);
    if (frame>=85) player.observe(rt,r);
    if (!loading && route.result.entry) {
      assert.equal(r.pc,route.result.entry);
      loading=true;
      route.continueRun();
    }
    if (r.reason==='io') await r.ready;
    else if (!r.handled && !r.blocked && r.reason!=='budget') throw Error(JSON.stringify({r,frame,presents}));
  }
  assert.equal(elapsed,179);
  const {pickup}=playerSummary(player);
  return {mode,generation:mount.generation,fingerprint:lock.fingerprint,
    ...(cross?{requested:lock.config.pluginsEarlyToLate,localReference}:{}),
    plugins:lock.ordered.map(({name,modifiedMs,sha256})=>({name,modifiedMs,sha256})),
    presents,frame,programs,hud,aimDraws,inventory,bagDraws:bagDraws.filter(([n,x])=>x===-493),pickup};
}
if (!modes.length) modes.push(...(cross?masterModes:Object.keys(cases)));
const results=[];
for (const mode of modes) {
  const row=await run(mode,results.length+1);
  console.error(mode,cross?verifyMaster(row):verifyCup(row));
  results.push(row);
}
console.log(JSON.stringify({game,wasmSha256,probe:'tools/mod_cup_probe.mjs',sourceSha256:cup.sha256,results},null,2));
