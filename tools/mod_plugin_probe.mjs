// Local M2 experiment. No guest writes or injected callbacks.
import {strict as assert} from 'node:assert';
import {probeInputs,layer} from './mod_probe_inputs.mjs';
import {pluginFixture,expectedGlobals} from './mod_plugin_fixture.mjs';
import {mockDisplay,localShaders} from './display_fixture.mjs';
import {unavailableBink} from './bink_fixture.mjs';
import {activeMenuSnapshot} from './hud_snapshot.mjs';
import {createRuntime} from '../web/host/runtime.mjs';
import {resolveModProfile} from '../web/vfs/mod_profile.mjs';
import {globalsFromGroup,checkGlobals} from '../tests/host/form_records.mjs';

const {game,base,layout,imports,wasmSha256,binary}=await probeInputs();
const [a,b]=['Alpha','Bravo'].map(pluginFixture);
const installed=await Promise.all([a,b].map(p=>layer(p.id,'Data/'+p.name,p.bytes,Date.UTC(2020,0,1))));
const cases={base:[],single:[a],forward:[a,b],reverse:[b,a],rollback:[a],disabled:[]};
const handler=0xad76b4;
async function run(mode,generation) {
  const enabled=cases[mode];
  assert.ok(Array.isArray(enabled));
  const {mount,pluginPlan,lock}=await resolveModProfile({base,installed,generation,profile:{
    id:'probe',packagesLowToHigh:mode==='base'?[]:['alpha','bravo'],
    pluginsEarlyToLate:['Oblivion.esm',...enabled.map(p=>p.name)]}});
  const pluginReads=[],group=new Uint8Array(31954-28041);
  let copied=0,head,master,controls,presents=0;
  const observed={...mount,async readAt(h,pos,size) {
    const path=mount.info(h).path;
    const data=await mount.readAt(h,pos,size);
    if (!master && path.toLowerCase()==='data/oblivion.esm') {
      // Capture the original table from completed reads. Verify the guest
      // after the loader has moved on to later groups in Oblivion.esm.
      const start=28041+copied,end=Math.min(31954,pos+data.length);
      if (pos<=start && start<end) {
        group.set(data.subarray(start-pos,end-pos),copied);
        copied+=end-start;
      }
      if (copied===group.length && pos>=65536) {
        master=globalsFromGroup(group);
        head=get(handler)+0x74;
        assert.equal(checkGlobals(master,rt.guest,get,head),66);
      }
    }
    if (/\.esp$/i.test(path)) pluginReads.push([path,pos,data.length]);
    return data;
  }};
  const {exports:w}=await WebAssembly.instantiate(binary);
  const rt=createRuntime(w,{layout,imports,profile:{mount:observed,pluginPlan},
    graphicsProfile:{bc:true,cube:true},soundProfile:{lateVoiceReturnVA:0x6962ae,emit(){},music(){}},
    services:[unavailableBink(w,imports).provider]});
  const get=p=>rt.view.getUint32(p,true);
  const {target}=mockDisplay({menu:true});
  target.shaders=await localShaders();
  target.present=()=>{
    presents++;
    if (head) controls=activeMenuSnapshot(rt).find(row=>row.menuId===1044)?.bound;
    return 0;
  };
  rt.attachDisplay(target);
  // 1.0.228: observed EDI == [00AD76B4] at the first CLAS dispatch
  // (00448D0A) on both vanilla and reverse-order startup.
  let polls=0;
  if (locate) {
    while (polls++<2000000 && w.pc()!==0x448d0a) {
      const r=rt.poll(copied?1:65536);
      if (r.reason==='io') await r.ready;
      else if (!r.handled && !r.blocked && r.reason!=='budget') throw Error(JSON.stringify(r));
    }
    assert.equal(w.pc(),0x448d0a);
    assert.equal(get(rt.registers[6]+12),0xcf06);
    assert.equal(rt.registers[7],get(handler));
    assert.equal(copied,group.length);
    const globals=checkGlobals(globalsFromGroup(group),rt.guest,get,get(handler)+0x74);
    assert.equal(globals,66);
    return {mode,handler,pc:w.pc(),masterGlobals:globals};
  }
  while (polls<120000000 && presents<400 && !controls) {
    polls++;
    const r=rt.poll(65536);
    if (r.reason==='io') await r.ready;
    else if (!r.handled && !r.blocked && r.reason!=='budget') throw Error(JSON.stringify(r));
  }
  assert.deepEqual(controls,[2,3,4,5,6,7,8]);
  assert.equal(head,get(handler)+0x74);
  const expected=expectedGlobals(master,enabled);
  const total=checkGlobals(expected,rt.guest,get,head);
  const chosen=[];
  for (let node=head;node;node=get(node+4)) {
    const form=get(node),id=get(form+12);
    if (id===0x14d24 || id>0xffffff) {
      const ptr=get(form+24),n=get(form+28)&65535;
      chosen.push({id:'0x'+id.toString(16).padStart(8,'0'),
        name:Buffer.from(rt.guest.subarray(ptr,ptr+n)).toString('ascii'),value:rt.view.getFloat32(form+36,true)});
    }
  }
  assert.equal(chosen.length,enabled.length+1);
  const {calls}=rt.stats();
  const tlsCalls=Object.fromEntries(['GetLastError','TlsGetValue','SetLastError'].map(name=>
    [name,calls['kernel32.dll!'+name]]));
  return {mode,generation,fingerprint:lock.fingerprint,packagesLowToHigh:lock.config.packagesLowToHigh,
    plugins:lock.ordered.map(({name,modifiedMs,sha256})=>({name,modifiedMs,sha256})),
    pluginReads,masterGlobals:master.size,loadedGlobals:total,chosen,controls,presents,polls,tlsCalls};
}

const modes=process.argv.slice(2);
const locate=modes[0]==='--locate';
if (locate) modes.shift();
if (!modes.length) modes.push(...(locate?['base','reverse']:Object.keys(cases)));
const results=[];
for (const mode of modes) {
  const row=await run(mode,results.length+1);
  results.push(row);
  if (!locate) console.error(mode,row.loadedGlobals,row.polls,row.chosen.map(r=>r.value));
}
const find=mode=>results.find(r=>r.mode===mode);
if (!locate && find('single') && find('rollback')) {
  assert.equal(find('single').fingerprint,find('rollback').fingerprint);
  assert.deepEqual(find('single').chosen,find('rollback').chosen);
}
if (!locate && find('forward') && find('reverse'))
  assert.notEqual(find('forward').fingerprint,find('reverse').fingerprint);
console.log(JSON.stringify({game,wasmSha256,probe:'tools/mod_plugin_probe.mjs',results},null,2));
