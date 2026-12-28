import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {testPlugin} from '../host/test_plugin.mjs';
import {explainModError,modSession,resolveModLaunch} from '../../web/mods/launch.mjs';

const options={createHash:()=>createHash('sha256')};
const bytes=Buffer.from(testPlugin().bytes.subarray(0,38));
bytes.writeUInt32LE(18,4);
bytes.writeUInt32LE(1,8);
const base={files:[{path:'Data/Oblivion.esm',bytes:38,sha256:options.createHash().update(bytes).digest('hex')}],
  async readAt(path,offset,size){return bytes.slice(offset,offset+size);}};
function entry(root,name,data=testPlugin().bytes) {
  const file=new File([data],name.split('/').at(-1),{lastModified:1700000000000});
  Object.defineProperty(file,'webkitRelativePath',{value:root+'/Data/'+name});
  return file;
}
const pack=(root,name)=>[entry(root,name),entry(root,'Textures/Test.dds',root)];

// Simulate a worker receiving bare File snapshots without webkitRelativePath.
function transfer(packet) {
  return {...packet,profile:structuredClone(packet.profile),packages:packet.packages.map(({id,entries})=>({
    id,entries:entries.map(({path,file})=>({path,file:new File([file],file.name,{lastModified:file.lastModified})}))
  }))};
}
test('launch snapshot reopens on another realm with independent priorities, same hash and namespace',async()=>{
  const ui=modSession({base,...options});
  const red=ui.add(pack('Red Sign','A.esp')),blue=ui.add(pack('Blue Sign','B.esp'));
  assert.equal(ui.plugins.length,0);
  assert.throws(()=>ui.launch(),/preview/);
  ui.setPackage(red.id,true);
  ui.setPackage(blue.id,true);
  ui.movePlugin('b.esp',-1);
  const first=await ui.preview();
  assert.deepEqual(first.lock.config.pluginsEarlyToLate,['Oblivion.esm','B.esp','A.esp']);
  assert.equal(first.lock.conflicts[0].winner,blue.id);
  const packet=transfer(ui.launch());
  const reopened=await resolveModLaunch(base,packet,options);
  assert.equal(reopened.saveKey,first.saveKey);
  assert.deepEqual(reopened.lock,first.lock);
  ui.movePackage(blue.id,-1);
  assert.throws(()=>ui.launch(),/preview/);
  assert.deepEqual(ui.plugins.map(p=>p.name),['B.esp','A.esp']);
  ui.setPlugin('b.esp',false);
  ui.id='new-game';
  const second=await ui.preview();
  assert.equal(second.lock.conflicts[0].winner,red.id);
  assert.deepEqual(second.lock.config.pluginsEarlyToLate,['Oblivion.esm','A.esp']);
  assert.notEqual(second.saveKey,first.saveKey);
  ui.remove(red.id);
  assert.equal(ui.plugins.length,1);
  ui.reset();
  const vanilla=await ui.preview();
  assert.equal(vanilla.lock.config.id,'vanilla');
  assert.deepEqual(vanilla.lock.config.packagesLowToHigh,[]);
  assert.deepEqual((await resolveModLaunch(base,ui.launch(),options)).lock,vanilla.lock);
});

test('no blocked files in a worker launch, reject a substituted File and invalidate stale previews',async()=>{
  const ui=modSession({base,...options});
  const bad=ui.add([entry('Unsafe','d3d9.dll')]);
  assert.throws(()=>ui.setPackage(bad.id,true),/blocked/);
  const pkg=ui.add(pack('Sign','Name.esp'));
  ui.setPackage(pkg.id,true);
  const pending=ui.preview();
  ui.id='lab2';
  await assert.rejects(pending,/selection changed/);
  await ui.preview();
  assert.deepEqual(ui.launch().packages.map(p=>p.id),[pkg.id]);
  const fake=transfer(ui.launch());
  fake.packages[0].entries[1].file=new File(['FAKE'],'Test.dds',{lastModified:1700000000000});
  await assert.rejects(resolveModLaunch(base,fake,options),/configuration changed/);
  const unsafe=transfer(ui.launch());
  unsafe.packages[0].entries[1].path='Sign/Data/../Test.dds';
  await assert.rejects(resolveModLaunch(base,unsafe,options),/blocked/);
  ui.setPackage(pkg.id,false);
  assert.throws(()=>ui.launch(),/preview/);
});

test('missing master hints distinguish absent, blocked, disabled package and disabled plugin',async()=>{
  const ui=modSession({base,...options});
  const child=Buffer.from(testPlugin().bytes);
  child.write('Required.esp',44);
  const mod=ui.add([entry('Overlay','Addon.esp',child)]);
  ui.setPackage(mod.id,true);
  async function expectHint(pattern) {
    await assert.rejects(ui.preview(),e=>{
      const text=explainModError(e,ui.packages);
      assert.match(text,/addon\.esp → required\.esp/);
      assert.match(text,pattern);
      return true;
    });
    assert.throws(()=>ui.launch(),/preview/);
  }
  await expectHint(/请添加/);
  ui.add([entry('Unsafe','Required.esp'),entry('Unsafe','Install.exe')]);
  await expectHint(/请添加/);
  const pack=ui.add([entry('Library','REQUIRED.esp')]);
  await expectHint(/可启用的资源包 · Library。$/);
  ui.setPackage(pack.id,true);
  ui.setPlugin('required.esp',false);
  await expectHint(/请在插件栏勾选/);
  ui.setPlugin('required.esp',true);
  const result=await ui.preview();
  assert.deepEqual(result.lock.ordered.map(p=>p.name),['Oblivion.esm','REQUIRED.esp','Addon.esp']);
});

test('local recipe restores duplicate folder names, priority and plugin choices independent of picker order',async()=>{
  const ui=modSession({base,...options});
  const red=pack('Sign','A.esp'),blue=[...pack('Sign','B.esp'),entry('Sign','Off.esp')];
  const a=ui.add(red),b=ui.add(blue);
  ui.add(pack('Unselected','No.esp'));
  ui.id='explorer';
  ui.setPackage(a.id,true);
  ui.setPackage(b.id,true);
  ui.setPlugin('off.esp',false);
  ui.movePackage(b.id,-1);
  assert.throws(()=>ui.exportConfig(),/preview/);
  const initial=await ui.preview();
  const text=ui.exportConfig();
  assert.doesNotMatch(text,/Unselected|Test\.dds|Off\.esp|Data\/|webkitRelativePath|modifiedMs|saveKey/);
  const next=modSession({base,...options});
  next.importConfig(text);
  assert.deepEqual(next.saved.packages.map(p=>[p.id,p.title]),[[b.id,'Sign'],[a.id,'Sign']]);
  assert.equal(next.id,'explorer');
  assert.throws(()=>next.restorePackage('unknown',red),/slot/);
  next.restorePackage(a.id,red.slice().reverse());
  next.restorePackage(b.id,[entry('Sign','Install.exe')]);
  assert.ok(next.pending);
  await assert.rejects(next.preview(),/全部目录/);
  assert.throws(()=>next.setPackage(a.id,false),/全部目录/);
  assert.throws(()=>next.launch(),/preview/);
  next.restorePackage(b.id,blue.slice().reverse());
  assert.equal(next.pending,false);
  assert.deepEqual(next.plugins.map(p=>[p.name,p.enabled]),[['A.esp',true],['B.esp',true],['Off.esp',false]]);
  const restored=await next.preview();
  assert.equal(restored.comparison.matches,true);
  assert.equal(restored.saveKey,initial.saveKey);
  assert.deepEqual(restored.lock,initial.lock);
  assert.equal(next.exportConfig(),text);
  assert.deepEqual((await resolveModLaunch(base,transfer(next.launch()),options)).lock,initial.lock);
  next.movePlugin('b.esp',-1);
  assert.throws(()=>next.exportConfig(),/preview/);
  assert.throws(()=>next.restorePackage(b.id,blue),/slot/);
  assert.equal((await next.preview()).comparison.matches,false);
  assert.throws(()=>next.launch(),/独立存档/);
});

test('file changes invalidate the old lock even with equal length and time and require confirmation',async()=>{
  const ui=modSession({base,...options});
  const p=ui.add(pack('Sign','A.esp'));
  ui.setPackage(p.id,true);
  const original=await ui.preview(),text=ui.exportConfig();
  ui.importConfig(text);
  ui.restorePackage(p.id,[entry('Sign','A.esp'),entry('Sign','Textures/Test.dds','Sigh')]);
  const current=await ui.preview();
  assert.deepEqual(current.comparison.changed.map(p=>p.id),[p.id]);
  assert.notEqual(current.saveKey,original.saveKey);
  assert.throws(()=>ui.launch(),/独立存档/);
  const worker=await resolveModLaunch(base,transfer(ui.launch({acceptChanged:true})),options);
  assert.equal(worker.saveKey,current.saveKey);
  assert.equal(JSON.parse(ui.exportConfig()).fingerprint,current.lock.fingerprint);
  ui.restorePackage(p.id,pack('Sign','B.esp'));
  assert.throws(()=>ui.launch({acceptChanged:true}),/preview/);
  assert.equal(ui.plugins[0].enabled,false);
  const renamed=await ui.preview();
  assert.deepEqual(renamed.comparison.inactive,['A.esp']);
  assert.throws(()=>ui.launch(),/独立存档/);
  ui.restorePackage(p.id,pack('Sign','A.esp'));
  assert.equal((await ui.preview()).saveKey,original.saveKey);
  assert.equal(ui.launch().fingerprint,original.lock.fingerprint);
  ui.reset();
  assert.equal(ui.saved,undefined);
  assert.equal((await ui.preview()).comparison,undefined);
});

test('invalid, oversized or unsafe JSON cannot reset an active selection, grant capabilities or change a launch',async()=>{
  const ui=modSession({base,...options});
  const p=ui.add(pack('Sign','A.esp'));
  ui.setPackage(p.id,true);
  await ui.preview();
  const current=ui.launch(),valid=JSON.parse(ui.exportConfig()),[slot]=valid.packages;
  for (const bad of ['null','{}','{',' '.repeat(1024*1024+1),...[
    {schema:2},{gameProfile:'unknown'},{allowNativePlugins:true},{saveKey:'other'},
    {id:'../x'},{id:'vanilla'},{baseDigest:'X'},{fingerprint:'x'},
    {packages:[slot,slot]},{packages:[{...slot,id:'base'}]},{packages:[{...slot,title:'C:\\Game'}]},
    {packages:[{...slot,title:'../Data'}]},{packages:[{...slot,path:'https://example.invalid'}]},
    {pluginsEarlyToLate:['Oblivion.esm','a.esp','A.ESP']},{pluginsEarlyToLate:['Oblivion.esm','A.dll']},
    {pluginsEarlyToLate:['Oblivion.esm','Data/A.esp']},{pluginsEarlyToLate:[]}
  ].map(patch=>JSON.stringify({...valid,...patch}))]) {
    assert.throws(()=>ui.importConfig(bad));
    assert.equal(ui.launch(),current);
  }
  const delayed=ui.preview();
  ui.importConfig(JSON.stringify(valid));
  await assert.rejects(delayed,/selection changed/);
  assert.throws(()=>ui.launch(),/preview/);
});

test('vanilla round trip requires no directory and ignores imported fingerprint as a save key',async()=>{
  const ui=modSession({base,...options});
  const first=await ui.preview();
  const text=ui.exportConfig();
  ui.importConfig(text);
  assert.equal(ui.pending,false);
  assert.equal((await ui.preview()).saveKey,first.saveKey);
  ui.importConfig(JSON.stringify({...JSON.parse(text),fingerprint:'0'.repeat(64)}));
  const next=await ui.preview();
  assert.equal(next.comparison.matches,false);
  assert.equal(next.saveKey,first.saveKey);
  assert.throws(()=>ui.launch(),/独立存档/);
  assert.equal(ui.launch({acceptChanged:true}).fingerprint,first.lock.fingerprint);
});

test('a save can request only visible plugins and requires a fresh preview before launch',async()=>{
  const ui=modSession({base,...options});
  const a=ui.add([entry('A','One.esp'),entry('A','Two.esp')]);
  const b=ui.add(pack('B','Other.esp'));
  ui.setPackage(a.id,true);
  const initial=await ui.preview();
  const before=ui.launch();
  assert.throws(()=>ui.selectSavePlugins(['Oblivion.esm','Other.esp']),/资源包/);
  assert.throws(()=>ui.selectSavePlugins(['Oblivion.esm','One.esp','ONE.ESP']),/重复/);
  assert.equal(ui.launch(),before);
  ui.setPackage(b.id,true);
  ui.setPlugin('one.esp',false);
  await ui.preview();
  ui.selectSavePlugins(['OBLIVION.ESM','TWO.ESP','one.esp']);
  assert.throws(()=>ui.launch(),/preview/);
  const next=await ui.preview();
  assert.deepEqual(next.lock.config.packagesLowToHigh,[a.id,b.id]);
  assert.deepEqual(next.lock.ordered.map(p=>p.name),['Oblivion.esm','Two.esp','One.esp']);
  assert.notEqual(next.saveKey,initial.saveKey);
  const reopened=await resolveModLaunch(base,transfer(ui.launch()),options);
  assert.equal(reopened.saveKey,next.saveKey);
  const saved=ui.exportConfig();
  ui.importConfig(saved);
  assert.throws(()=>ui.selectSavePlugins(['Oblivion.esm']),/目录/);
  ui.restorePackage(a.id,[entry('A','One.esp'),entry('A','Two.esp')]);
  ui.restorePackage(b.id,pack('B','Other.esp'));
  ui.selectSavePlugins(['Oblivion.esm']);
  await ui.preview();
  assert.throws(()=>ui.launch(),/指纹/);
});
