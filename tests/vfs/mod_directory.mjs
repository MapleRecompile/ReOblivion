import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {scanModDirectory,verifiedMod,verifyModDirectory} from '../../web/vfs/mod_directory.mjs';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';
import {fatMillis} from '../../web/vfs/search.mjs';

const stamp=Date.UTC(2024,11,31,23,59,59,900);
function item(path,data='file') {
  const file=new File([data],path.split('/').at(-1),{lastModified:stamp});
  Object.defineProperty(file,'webkitRelativePath',{value:path});
  return file;
}
const options={createHash:()=>createHash('sha256')};

test('scan one browser selection without reading bytes, support direct and wrapped Data',()=>{
  for (const root of ['Mod/','Mod/dATa/','Data/']) {
    const entries=['textures/Some/Logo.dds','Example.esp','meshes/item.nif','sound/item.wav','Menus/Test.xml']
      .map(name=>item(root+name));
    for (const file of entries) file.slice=()=>assert.fail('content read in preflight');
    const report=scanModDirectory('mod',[...entries,item(root.split('/')[0]+'/Readme.txt')]);
    assert.deepEqual(report.issues,[]);
    assert.equal(report.ready,true);
    assert.deepEqual(report.plugins,['Example.esp']);
    assert.equal(report.files.at(-1).path,'Data/textures/Some/Logo.dds');
    assert.equal(fatMillis(report.files[0].fatTime),stamp-1900);
    assert.equal(report.ignored.length,1);
    assert.throws(()=>report.files[0].path='Data/Oblivion.esm');
    assert.ok(!JSON.stringify(report).includes('webkitRelativePath'));
  }
});

test('unsafe or unsupported files block the whole directory, including files outside Data',async()=>{
  const good=item('Mod/Data/Textures/Ok.dds');
  for (const path of ['Mod/../Evil.esp','Mod/Data/../Ok.esp','Mod/C:/x.esp','Other/Ok.esp',
    'Mod/Data/Textures/NUL.dds','Mod/Data/Textures/Bad.dds.','Mod/Data/Textures/Bad.dds ',
    'Mod/Data/Textures/Bad.dds:stream','Mod/Data/Textures//Bad.dds','Mod/Data/Oblivion.ESM','Mod/Data/OBLIVION - Voices1.bsa',
    'Mod/Data/Textures/ok.DDS','Mod/Data/Textures/Ok.dds/nested.dds','Mod/d3d9.dll','Mod/setup.exe',
    'Mod/Data/Obse/Plugins/thing.ini','Mod/FOMOD/ModuleConfig.xml','Mod/setup.cmd','Mod/Data/test.asi',
    'Mod/Data/My Saves/auto.ess','Mod/Data/é.esp','Mod/Data/#Comment.esp','Mod/Other.esp']) {
    const report=scanModDirectory('mod',[good,item(path)]);
    assert.ok(report.issues.some(i=>i.path===path || i.reason.includes('collision')),path);
    assert.equal(report.ready,false);
    await assert.rejects(verifyModDirectory(report,options),/blocked/);
  }
  assert.equal(scanModDirectory('mod',[Object.assign(good,{link:true})]).ready,false);
  assert.equal(scanModDirectory('mod',[new File(['xx'],'foo.esp')]).ready,false);
  assert.throws(()=>scanModDirectory('base',[good]),/mod id/);
  assert.throws(()=>scanModDirectory('mod',[good,good],{maxFiles:1}),/too many/);
  assert.throws(()=>scanModDirectory('mod',[good],{maxBytes:3}),/byte limit/);
  await assert.rejects(verifyModDirectory({ready:true,files:[]},options),/blocked/);
});

test('SHA-256 and reads are bounded, copy out from File, reject invalid ranges and cancelled verification',async()=>{
  const bytes=Buffer.alloc(2*65536+3,12);
  const file=item('Pack/Textures/asset.dds',bytes),reads=[];
  const slice=file.slice.bind(file);
  file.slice=(start,end)=>{reads.push([start,end-start]);return slice(start,end);};
  const report=scanModDirectory('pack',[file]);
  await assert.rejects(verifyModDirectory(report,{...options,signal:AbortSignal.abort()}),{name:'AbortError'});
  assert.deepEqual(reads,[]);
  const layer=await verifyModDirectory(report,options);
  assert.deepEqual(reads,[[0,65536],[65536,65536],[131072,3]]);
  assert.equal(verifiedMod(layer),true);
  assert.equal(verifiedMod({...layer}),false);
  assert.equal(layer.source.files[0].sha256,createHash('sha256').update(bytes).digest('hex'));
  const view=mountReadOnly([layer],3);
  const path='data/textures/ASSET.dds';
  const h=view.open(path);
  const first=await view.readAt(h,65535,65539);
  assert.equal(first.length,65539);
  assert.deepEqual(reads.slice(-2),[[65535,65536],[131071,3]]);
  first.fill(0);
  assert.deepEqual([...await view.readAt(h,65535,1)],[12]);
  assert.equal((await view.readAt(h,131073,6)).length,2);
  for (const args of [[path,-1,1],[path,0,1.1],[path,131075,1],['Data/no.esp',0,1]])
    await assert.rejects(layer.source.readAt(...args),/invalid mod range/);
  view.close(h);
  file.slice=()=>new Blob([]);
  await assert.rejects(verifyModDirectory(report,options),/short mod read/);
});
