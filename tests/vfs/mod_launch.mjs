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
