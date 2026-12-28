import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {testPlugin} from '../host/test_plugin.mjs';
import {scanModDirectory,verifyModDirectory} from '../../web/vfs/mod_directory.mjs';
import {previewModLayers,resolveModProfile} from '../../web/vfs/mod_profile.mjs';
import {restoreSaves} from '../../web/vfs/save_store.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';
import {readFiles} from '../../web/vfs/read_files.mjs';

const hasher=()=>createHash('sha256');
const path='Data/Textures/Sign.dds';
const master=Buffer.from(testPlugin().bytes.slice(0,38));
master.writeUInt32LE(18,4);
master.writeUInt32LE(1,8);
function plugin(required='Oblivion.esm') {
  assert.equal(required.length,12);
  const b=Buffer.from(testPlugin().bytes);
  b.write(required,44);
  return b;
}
function source(records) {
  return {files:Object.entries(records).map(([path,data])=>({
    path,bytes:data.length,sha256:hasher().update(data).digest('hex')
  })),async readAt(path,offset,size) { return records[path].slice(offset,offset+size); }};
}
const base=source({'Data/Oblivion.esm':master,[path]:Buffer.from('original'),'Data/Test.bsa':Buffer.from('base')});
async function pack(id,records) {
  const list=Object.entries(records).map(([name,data])=>{
    const file=new File([data],name.split('/').at(-1),{lastModified:1700000000000});
    Object.defineProperty(file,'webkitRelativePath',{value:id+'/Data/'+name});
    return file;
  });
  return verifyModDirectory(scanModDirectory(id,list),{createHash:hasher});
}
const resolve=(installed,packagesLowToHigh,pluginsEarlyToLate=['Oblivion.esm'],generation=1,extra={})=>
  resolveModProfile({base,installed,generation,profile:{id:'lab',packagesLowToHigh,pluginsEarlyToLate,...extra}});
const read=async (mount,h)=>Buffer.from(await mount.readAt(h,0,10)).toString();

test('resource and plugin order vary independently, old handles and base survive rollback',async()=>{
  const red=await pack('red',{'Textures/Sign.dds':'red','Red.esp':plugin()});
  const blue=await pack('blue',{'Textures/SIGN.DDS':'blue','Blue.esp':plugin()});
  const installed=[red,blue],packages=['red','blue'],plugins=['Blue.esp','Red.esp','Oblivion.esm'];
  const a=await resolve(installed,packages,plugins);
  const h=a.mount.open(path);
  assert.deepEqual(a.lock.conflicts,[{key:path.toLowerCase(),path:'Data/Textures/SIGN.DDS',
    providers:['base','red','blue'],winner:'blue'}]);
  assert.deepEqual(a.pluginPlan.ordered.map(p=>p.name),['Oblivion.esm','Blue.esp','Red.esp']);
  assert.equal(a.lock.ordered[1].modifiedMs-a.lock.ordered[0].modifiedMs,120000);
  assert.equal(a.lock.ordered[1].sha256,hasher().update(plugin()).digest('hex'));
  assert.doesNotThrow(()=>readFiles(new Uint8Array(131072),a));
  assert.throws(()=>a.lock.ordered[1].masters.push('other.esp'));
  assert.throws(()=>a.lock.config.packagesLowToHigh.reverse());
  const b=await resolve(installed,packages.toReversed(),plugins,2);
  assert.equal(await read(b.mount,b.mount.open(path)),'red');
  assert.deepEqual(b.lock.ordered,a.lock.ordered);
  const c=await resolve(installed,packages,['Red.esp','Oblivion.esm','Blue.esp'],3);
  assert.deepEqual(c.lock.ordered.map(p=>p.name),['Oblivion.esm','Red.esp','Blue.esp']);
  assert.deepEqual(c.lock.conflicts,a.lock.conflicts);
  const d=await resolve(installed,[],undefined,4,{id:'vanilla'});
  assert.equal(await read(d.mount,d.mount.open(path)),'original');
  assert.equal(await read(a.mount,h),'blue');
  assert.equal(new Set([a,b,c,d].map(r=>r.saveKey)).size,4);
  const restored=await resolve(installed.toReversed(),packages,plugins,5);
  assert.deepEqual(restored.lock,a.lock);
  assert.equal(restored.saveKey,a.saveKey);
  assert.equal(restored.mount.generation,5);
});

test('same-name plugin has one winner, preflight identifies installed providers of a missing dependency',async()=>{
  const addon=await pack('addon',{'Addon.esp':plugin('Required.esp'),'Shared.esp':'broken'});
  const deps=await pack('deps',{'Required.esp':plugin(),'SHARED.esp':plugin()});
  const installed=[addon,deps],early=['Oblivion.esm','Addon.esp','Required.esp','Shared.esp'];
  const preview=previewModLayers({base,installed,packagesLowToHigh:['addon'],generation:6});
  assert.deepEqual(preview.plugins.find(p=>p.name==='Required.esp'),
    {provider:'deps',name:'Required.esp',enabledPackage:false,visible:false});
  await assert.rejects(resolve(installed,['addon'],early.slice(0,2)),/addon.esp -> required.esp/);
  const plan=await resolve(installed,['addon','deps'],early);
  assert.deepEqual(plan.lock.ordered.map(p=>p.name),['Oblivion.esm','Required.esp','Addon.esp','SHARED.esp']);
  assert.deepEqual(plan.plugins.filter(p=>p.name.toLowerCase()==='shared.esp').map(p=>p.visible),[false,true]);
  await assert.rejects(resolve(installed,['deps','addon'],early),/missing TES4/);
});

test('unsupported profiles, unverified layers, protected archives and cycles never activate',async()=>{
  const mod=await pack('mod',{'Test.bsa':'unknown'});
  const cycle=await pack('cycle',{'Required.esp':plugin('Required.esp')});
  await assert.rejects(resolve([mod],['mod']),/protected base/);
  await assert.rejects(resolve([{...mod}],[]),/unverified/);
  await assert.rejects(resolve([mod,mod],[]),/duplicate/);
  await assert.rejects(resolve([],['missing']),/missing package/);
  await assert.rejects(resolve([cycle],['cycle','cycle']),/duplicate/);
  await assert.rejects(resolve([cycle],['cycle'],['Oblivion.esm','Required.esp']),/cycle/);
  await assert.rejects(resolve([cycle],['cycle'],undefined,1,{id:'vanilla'}),/read only/);
  for (const extra of [{id:'../escape'},{allowNativePlugins:true},{schema:2},{archivePolicy:'forced'},
    {gameProfile:'unverified'},{autoExecute:'run'},{saveNamespace:'a'.repeat(49)}])
    await assert.rejects(resolve([],[],undefined,1,extra),/unsupported/);
});

test('file order is stable and same-size replacement cannot open the previous save',async()=>{
  const records={'Textures/Sign.dds':'red','Meshes/A.nif':'model'};
  const make=async files=>resolve([await pack('sign',files)],['sign']);
  const a=await make(records),same=await make(Object.fromEntries(Object.entries(records).reverse()));
  const b=await make({...records,'Textures/Sign.dds':'new'});
  assert.deepEqual(a.lock,same.lock);
  assert.notEqual(a.saveContext,b.saveContext);
  assert.notEqual(a.saveKey,b.saveKey);
  const store={rows:[],load(){return structuredClone(this.rows);},replace(row){this.rows=[structuredClone(row)];}};
  const db=await restoreSaves(store,a.saveContext);
  const slot=saveDir+'\\autosave.ess',writer=db.saves.create(slot);
  writer.write(0,Buffer.from('TES4SAVEGAME-original'));
  await writer.prepare();
  writer.close();
  await assert.rejects(restoreSaves(store,b.saveContext),/incompatible context/);
  const old=await restoreSaves(store,same.saveContext);
  assert.equal(Buffer.from(old.saves.read(slot)).toString(),'TES4SAVEGAME-original');
});

test('real original installation and selected ESP only read the 764-byte master header',
  {skip:!process.env.REOBLIVION_IMAGE},async()=>{
    const {imageProfile}=await import('../../tools/profile_source.mjs');
    const {readFile}=await import('node:fs/promises');
    const reads=[];
    const {mount}=await imageProfile(process.env.REOBLIVION_IMAGE,{onRead:r=>reads.push(r)});
    const lock=JSON.parse(await readFile(new URL('../../profiles/tes4-1.0.228-cb6aa2fb/inputs.lock.json',import.meta.url)));
    const original={files:Object.values(lock.files).filter(r=>r.role==='playerAssets'),
      async readAt(path,offset,size) {
        const h=mount.open(path);
        try {return await mount.readAt(h,offset,size);} finally {mount.close(h);}
      }};
    const installed=[await pack('custom',{'Test.esp':plugin()})];
    const result=await resolveModProfile({base:original,installed,generation:11,
      profile:{id:'test',packagesLowToHigh:['custom'],pluginsEarlyToLate:['Test.esp','Oblivion.esm']}});
    assert.deepEqual(result.lock.ordered.map(p=>p.provider),['base','custom']);
    assert.deepEqual(reads.map(r=>[r.name,r.offset,r.size]),
      [['Data/Oblivion.esm',0,20],['Data/Oblivion.esm',20,744]]);
  });
