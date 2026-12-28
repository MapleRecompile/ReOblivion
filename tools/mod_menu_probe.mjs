// Read-only M1 probe. Never write the supplied installation or any guest
// state. Use the ordinary menu and audio paths with a simulated display.
import {createHash} from 'node:crypto';
import {readFile} from 'node:fs/promises';
import {strict as assert} from 'node:assert';
import {textureModes,textureExperiment,verifyTextureExperiment} from './mod_texture_probe.mjs';
import {imageProfile} from './profile_source.mjs';
import {mockDisplay,localShaders} from './display_fixture.mjs';
import {unavailableBink} from './bink_fixture.mjs';
import {activeMenuSnapshot} from './hud_snapshot.mjs';
import {createRuntime} from '../web/host/runtime.mjs';
import {auditModResources} from '../web/vfs/mod_resources.mjs';
import {scanModDirectory,verifyModDirectory} from '../web/vfs/mod_directory.mjs';
import {fatMillis} from '../web/vfs/search.mjs';
import {resolveModProfile} from '../web/vfs/mod_profile.mjs';

const input=process.env.REOBLIVION_IMAGE;
if (!input) throw Error('set REOBLIVION_IMAGE');
const root=new URL('../',import.meta.url),game='tes4-1.0.228-cb6aa2fb';
const json=async name=>JSON.parse(await readFile(new URL(name+'.json',root)));
const imports=await json('profiles/'+game+'/imports'),{layout}=await json('generated/post/initializers/initializers');
const {files}=await json('profiles/'+game+'/inputs.lock');
const {mount}=await imageProfile(input);
const base={files:Object.values(files).filter(f=>f.role==='playerAssets'),async readAt(path,pos,size) {
  const h=mount.open(path);
  try {return await mount.readAt(h,pos,size);} finally {mount.close(h);}
}};
const hash=data=>createHash('sha256').update(data).digest('hex');
const raw=await readFile(new URL('build/post/oblivion.wasm',root)),wasmSha256=hash(raw);
assert.equal(wasmSha256,(await json('build/post/objects')).wasm.sha256);
const binary=await WebAssembly.compile(raw);
const menu='Data/Menus/Options/Main_Menu.xml',title='Data/Music/Special/tes4title.mp3';
const archive='Data/Oblivion - Misc.bsa',selection={paths:[menu,title],archives:[archive]};
const baseMount=mount;
const archiveMs=fatMillis(mount.stat(archive).fatTime);
const original=(await auditModResources(mount,selection)).snapshot().resources[0].members[0];
assert.equal(original.compressed,false);
const xml=await base.readAt(archive,original.offset,original.bytes);
const marker=Buffer.from('<width> 748 </width>');
const at=Buffer.from(xml).indexOf(marker);
assert.ok(at>=0);
function variant(width) {
  const data=xml.slice();
  const replacement=Buffer.from('<width> '+width+' </width>');
  assert.equal(replacement.length,marker.length);
  data.set(replacement,at);
  return data;
}
// Same silent MPEG frame fixture as tests/host/media_graph.test.mjs.
// Inspect the packet handed to the decoder; never produce audio or save it.
const silence=new Uint8Array(627*300);
for (let at=0;at<silence.length;at+=627) silence.set([255,251,178,4],at);
async function layer(id,path,data,lastModified) {
  const file=new File([data],path.split('/').at(-1),{lastModified});
  Object.defineProperty(file,'webkitRelativePath',{value:id+'/'+path});
  return verifyModDirectory(scanModDirectory(id,[file]),{createHash:()=>createHash('sha256')});
}

async function run(mode,generation) {
  const installed=[];
  if (mode==='music') installed.push(await layer('silence',title,silence,Date.UTC(2020,0,1)));
  const delta={old:-2000,equal:0,new:2000}[mode];
  if (delta!==undefined) installed.push(await layer('narrow',menu,variant(548),archiveMs+delta));
  if (mode==='forward' || mode==='reverse') {
    installed.push(await layer('narrow',menu,variant(548),archiveMs+2000));
    installed.push(await layer('wide',menu,variant(648),archiveMs+2000));
    if (mode==='reverse') installed.reverse();
  }
  const texture=textureModes.includes(mode)?await textureExperiment({
    mode,baseMount,layer,selection,xml,menu,archiveMs,installed}):undefined;
  const {mount,pluginPlan,lock}=await resolveModProfile({base,installed,generation,profile:{
    id:'probe',packagesLowToHigh:installed.map(p=>p.id),pluginsEarlyToLate:['Oblivion.esm']}});
  const audit=await auditModResources(mount,texture?.selection??selection);
  const {exports:w}=await WebAssembly.instantiate(binary);
  const audio={packets:0,bytes:0,runs:0};
  const soundProfile={lateVoiceReturnVA:0x6962ae,emit(){},music(event) {
    if (event.type==='open') audio.opened=event.size;
    if (event.type==='run') audio.runs++;
    if (event.type==='data') {
      const {bytes}=event;
      if (!audio.packets) audio.firstPacket={bytes:bytes.length,sha256:hash(bytes),
        matchesSilentFixture:hash(bytes)===hash(silence.subarray(0,bytes.length))};
      audio.packets++;
      audio.bytes+=bytes.length;
    }
  }};
  const rt=createRuntime(w,{layout,imports,profile:{mount:audit.mount,pluginPlan},
    graphicsProfile:{bc:true,cube:true},soundProfile,services:[unavailableBink(w,imports).provider]});
  const {target}=mockDisplay({menu:true});
  target.shaders=await localShaders();
  texture?.attach(target);
  const draw=target.drawIndexed;
  let draws=0,presents=0,controls,stop;
  const worldX=[];
  target.drawIndexed=packet=>{
    draws++;
    if (audio.runs) texture?.draw(packet);
    const image=packet.image?.layout;
    if (audio.runs && packet.primitives===2 && image?.width===512 && image.height===128)
      worldX.push(packet.world[12]);
    return draw(packet);
  };
  target.present=()=>{
    presents++;
    if (draws && audio.runs)
      controls=activeMenuSnapshot(rt).find(row=>row.menuId===1044)?.bound;
    if (!controls) {worldX.length=0;texture?.clear();}
    draws=0;
    return 0;
  };
  rt.attachDisplay(target);
  for (let step=0;step<30000000 && presents<400 && !controls;step++) {
    const result=rt.poll(65536);
    if (result.reason==='io') await result.ready;
    else if (!result.handled && !result.blocked && result.reason!=='budget') {
      stop={reason:result.reason,symbol:result.symbol,site:result.site,detail:result.detail};
      break;
    }
  }
  return {mode,fingerprint:lock.fingerprint,packagesLowToHigh:lock.config.packagesLowToHigh,
    presents,controls,worldX,stop,audio,texture:texture?.snapshot(),...audit.snapshot()};
}

const modes=process.argv.slice(2);
const scenarios=['base','music','old','equal','new','forward','reverse'];
if (!modes.length) modes.push(...scenarios);
if (modes.length===1 && modes[0]==='--textures') modes.splice(0,1,...textureModes);
const results=[];
for (const mode of modes) {
  assert.ok(scenarios.includes(mode) || textureModes.includes(mode));
  const row=await run(mode,results.length+1);
  results.push(row);
  console.error(mode,row.controls?.length??row.stop??'limit',row.worldX);
  const [xml,music]=row.resources;
  const narrow=mode==='new' || mode==='reverse',wide=mode==='forward';
  assert.equal(row.stop,undefined);
  assert.deepEqual(row.controls,[2,3,4,5,6,7,8]);
  if (row.texture) verifyTextureExperiment(row);
  else {
    assert.deepEqual(row.worldX,narrow?[-271,-276]:wide?[-321,-326]:[-371,-376]);
    assert.equal(xml.members[0].overlapBytes,narrow || wide?0:original.bytes);
    if (xml.loose) {
      assert.equal(xml.loose.provider,wide?'wide':'narrow');
      assert.ok(xml.listings>0);
      assert.equal(xml.loose.exact,narrow || wide?1:0);
      assert.equal(xml.loose.reads,xml.loose.exact);
    } else assert.ok(mode==='base' || mode==='music');
  }
  assert.equal(music.loose.provider,mode==='music'?'silence':'base');
  assert.equal(row.audio.opened,music.loose.bytes);
  assert.ok(row.audio.runs && row.audio.firstPacket.bytes>0 && music.loose.reads>0);
  assert.equal(row.audio.firstPacket.matchesSilentFixture,mode==='music');
  assert.equal(row.audio.firstPacket.sha256,mode==='music'?
    '9eef33e918f9b93b98787b7d2ff15ef9e5e15e19e87a9b2f94630b55ea60a5d0':
    'd58d79af8afdd2c5c3f1ca202b802eaa7a78dbeab5888102147cfc4e98649c09');
}
console.log(JSON.stringify({game,wasmSha256,probe:'tools/mod_menu_probe.mjs',
  display:'mock D3D drawIndexed world[12], 512x128 quads',audio:'compressed packets, no decode',
  archiveFatTime:mount.stat(archive).fatTime,results},null,2));
