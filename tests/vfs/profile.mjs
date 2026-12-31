import {test} from 'node:test';
import assert from 'node:assert/strict';
import {profileServices,documents,userIni,saveDir,saveLeaf} from '../../web/vfs/profile.mjs';
import {guestLogs} from '../../web/vfs/logs.mjs';

function fixture(options) {
  const guest=new Uint8Array(0x20000);
  const services=profileServices(guest,options);
  const [kernel,shell]=services;
  function put(index,text) {
    const ptr=0x10000+index*512;
    guest.set(new TextEncoder().encode(text+'\0'),ptr);
    return ptr;
  }
  const dir=path=>kernel.call('CreateDirectoryA',[put(0,path),0]);
  const get=path=>kernel.call('GetPrivateProfileIntA',[put(0,'GENERAL'),
    put(1,'bUseMyGamesDirectory'),1,put(2,path)]);
  return {guest,put,shell,kernel,dir,get,saveOptions:services.saveOptions,snapshot:services.snapshot};
}
test('install INI and template are distinct, lookups respect the caller default',()=>{
  assert.equal(fixture().get('.\\Oblivion.ini').eax,1);
  const {get}=fixture({gameIni:'[General]\r\nbUseMyGamesDirectory=0\r\n'});
  assert.equal(get('OBLIVION.INI').eax,0);
  assert.ok(get('..\\Oblivion.ini').pending);
  assert.ok(get('Oblivion_default.ini').pending);
});
test('virtual profile folders and log cleanup stay within the selected roots',()=>{
  const {guest,put,shell,dir}=fixture();
  const out=0x18000;
  assert.equal(shell.call('SHGetFolderPathA',[0,5,0,0,out]).eax,0);
  assert.equal(new TextDecoder().decode(guest.slice(out,out+documents.length)),documents);
  assert.ok(shell.call('SHGetFolderPathA',[0,99,0,0,out]).pending);
  const path=documents+'\\My Games';
  assert.equal(dir(path+'\\Oblivion').error,3);
  assert.equal(dir(path+'\\').eax,1);
  assert.equal(dir(path).error,183);
  assert.equal(dir(path+'\\Oblivion').eax,1);
  assert.ok(dir(path+'\\..\\outside').pending);
  const name=path+'\\Oblivion\\Warnings.txt';
  const logs=guestLogs(guest,[[name,new Uint8Array(1)]]);
  assert.equal(logs.call('DeleteFileA',[put(0,'Warnings.txt')]).error,2);
  assert.equal(logs.call('DeleteFileA',[put(0,name)]).eax,1);
  assert.ok(logs.call('DeleteFileA',[put(0,userIni)]).pending);
});

test('copy is deferred until read completion, deduplicated, then isolated from the template',async()=>{
  let done,reads=0,closed=0;
  const bytes=Uint8Array.of(97,98,99);
  const mount={open:n=>{assert.equal(n,'Oblivion_default.ini');return 1;},
    info:()=>({bytes:3}),readAt(){ reads++; return new Promise(resolve=>done=resolve); },
    close(){ closed++; }};
  const {kernel,put,dir}=fixture({mount});
  const copy=()=>kernel.call('CopyFileA',[put(1,'Oblivion_default.ini'),put(2,userIni),1]);
  assert.equal(copy().error,3);
  dir(documents+'\\My Games');
  dir(documents+'\\My Games\\Oblivion');
  const request=copy();
  assert.equal(request.pending,'io');
  assert.equal(request.ready,copy().ready);
  assert.equal(reads,1);
  done(bytes);
  await request.ready;
  assert.equal(closed,1);
  assert.equal(copy().eax,1);
  assert.equal(copy().error,80);
  assert.equal(reads,1);
});
test('existing user INI prevents the initial copy and read failures are retryable',async()=>{
  const user=new Uint8Array([1]);
  const api=profileServices(new Uint8Array(0x20000),{existingIni:user});
  user.fill(0);
  assert.equal(api.snapshot()[0],1);
  let closed=0;
  const mount={open:()=>1,info:()=>({bytes:12}),readAt:async()=>new Uint8Array(1),
    close(){closed++;}};
  const {kernel,put,dir}=fixture({mount});
  dir(documents+'\\My Games');
  dir(documents+'\\My Games\\Oblivion');
  for (let i=1;i<=2;i++) {
    const r=kernel.call('CopyFileA',[put(1,'Oblivion_default.ini'),put(2,userIni),1]);
    await assert.rejects(r.ready,/incomplete/);
    assert.equal(closed,i);
  }
});
test('personal INI keeps its byte representation, handles case, fallback, quotes and truncation',()=>{
  const existingIni=new TextEncoder().encode('; Keep this\r\n[General]\r\nbUseMyGamesDirectory=0\r\nsOption="Example"\r\n');
  const {kernel,put,guest,get}=fixture({existingIni});
  assert.equal(get(userIni).eax,0);
  assert.equal(get('Oblivion.ini').eax,1);
  const read=(name,n)=>kernel.call('GetPrivateProfileStringA',[
    put(0,'GENERAL'),put(1,name),put(2,'Fallback  '),0x18000,n,put(3,userIni)]);
  assert.equal(read('sOPTION',4).eax,3);
  assert.equal(new TextDecoder().decode(guest.slice(0x18000,0x18004)),'Exa\0');
  assert.equal(read('missing',32).eax,8);
  assert.equal(new TextDecoder().decode(guest.slice(0x18000,0x18009)),'Fallback\0');
  assert.equal(existingIni[0],59);
});

test('archive invalidation follows separate game-root and mounted Data views',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const source=files=>({files:files.map(path=>({path,bytes:4})),readAt(){throw Error('metadata only');}});
  const base={id:'base',source:source(['Data/Oblivion.esm','Data/Test.bsa'])};
  const mod={id:'test',source:source(['Data/ArchiveInvalidation.txt'])};
  for (const [layers,expected] of [[[base],0xffffffff],[[base,mod],32]]) {
    const mount=mountReadOnly(layers,1);
    const {kernel,put}=fixture({mount});
    const attr=p=>kernel.call('GetFileAttributesA',[put(0,p)]);
    assert.equal(attr('archiveinvalidation.txt').error,2);
    assert.equal(attr('Data\\ArchiveInvalidation.txt').eax,expected);
    assert.equal(attr('Data\\Oblivion.esm').eax,32);
    assert.equal(attr('Test.bsa').error,2);
    assert.equal(attr('Data\\Test.bsa').eax,32);
    assert.ok(attr('Data\\..\\Other').pending);
    assert.equal(kernel.call('GetPrivateProfileIntA',
      [put(0,'DEFAULT'),put(1,'VERSION'),7,put(2,'BlendSettings.ini')]).eax,7);
  }
});

test('install mesh probes do not alias mod files or fetch data',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const layer=(id,path)=>({id,source:{files:[{path,bytes:8}],readAt(){throw Error('metadata only');}}});
  const mount=mountReadOnly([layer('base','Data/Oblivion.esm'),layer('mod','Data/Meshes/TestSphere.NIF')],1);
  const {kernel,put}=fixture({mount});
  const attr=p=>kernel.call('GetFileAttributesA',[put(0,p)]);
  assert.deepEqual(attr('Meshes\\TestSphere.NIF'),{eax:0xffffffff,error:3});
  assert.deepEqual(attr('./meshes/testsphere.nif'),{eax:0xffffffff,error:3});
  assert.equal(attr('Data/Meshes/TestSphere.NIF').eax,32);
  for (const p of ['Meshes/../test.nif','Meshes/file.dll','Meshes2/test.nif','Z:/Meshes/a.nif'])
    assert.ok(attr(p).pending);
});

test('FaceGen probes use exact mount paths without fetching mesh bodies',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const dir='Meshes/Characters/DarkElf/';
  const names=['EarsDarkElf.tri','HeadHuman.egm','HeadHuman.egt'];
  const layer=(id,paths)=>({id,source:{files:paths.map(path=>({path,bytes:8})),
    readAt(){throw Error('metadata only');}}});
  const mod=layer('mod',names.map(name=>'Data/'+dir+name));
  const base=layer('base',['Data/Oblivion.esm']);
  assert.throws(()=>mountReadOnly([base,layer('bad',[dir+names[0]])],1),/disallowed file/);
  const mount=mountReadOnly([base,mod],1);
  const {kernel,put}=fixture({mount});
  const attr=p=>kernel.call('GetFileAttributesA',[put(0,p)]);
  for (const name of names) {
    const path=dir+name;
    assert.deepEqual(attr('./'+path.toUpperCase()),{eax:0xffffffff,error:3});
    assert.equal(attr('Data/'+path).eax,32);
  }
  for (const p of [dir+'head.tri.bak',dir+'../head.egm','Z:/'+dir+'head.egt'])
    assert.ok(attr(p).pending);
});

test('bare and prefixed character texture probes leave fallback to the guest',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const name='Characters/DarkElf/EarsDarkElf_n.dds';
  const path='Data/Textures/'+name;
  const ears='facegen/ears/human/EarsHuman.dds';
  const source=(...paths)=>({files:paths.map(path=>({path,bytes:16})),
    readAt(){throw Error('metadata only');}});
  const mount=mountReadOnly([{id:'base',source:source('Data/Oblivion.esm')},
    {id:'mod',source:source(path,'Data/Textures/'+ears,'Data/Textures/Grey.dds')}],1);
  const {kernel,put}=fixture({mount});
  const attr=p=>kernel.call('GetFileAttributesA',[put(0,p)]);
  assert.deepEqual(attr('Grey.dds'),{eax:0xffffffff,error:2});
  assert.deepEqual(attr('Data/Textures/Grey.dds'),{eax:32});
  for (const p of [name,'./Textures/'+name.toUpperCase(),ears,'Textures/'+ears])
    assert.deepEqual(attr(p),{eax:0xffffffff,error:3});
  assert.deepEqual(attr('Data/'+name),{eax:0xffffffff,error:2});
  assert.deepEqual(attr(path),{eax:32});
  assert.deepEqual(attr('Data/Textures/'+ears),{eax:32});
  for (const p of ['Z:/'+name,'Characters/../head.dds',name+'.dll','unrelated/head.dds',
                   'facegen2/ears.dds','facegen/../ears.dds','facegen/ears.dll'])
    assert.ok(attr(p).pending);
});

test('directory probes keep install FX and Data/Sound separate',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const path='Data/Sound/fx/ui/menu/focus/example.wav';
  const mount=mountReadOnly([{id:'mod',source:{files:[{path,bytes:1}],
    readAt(){throw Error('metadata only');}}}],1);
  const {kernel,put}=fixture({mount});
  const attr=p=>kernel.call('GetFileAttributesA',[put(0,p)]);
  assert.deepEqual(attr('data\\sound\\fx\\ui\\menu\\focus\\'),{eax:16});
  assert.deepEqual(attr('Data/Sound/'),{eax:16});
  for (const p of ['FX/ui/menu/focus/','Sound/FX/ui/menu/focus/','./fx/ambient/fire_torchmounted_lp/'])
    assert.deepEqual(attr(p),{eax:0xffffffff,error:3});
  for (const p of ['fx/ui/menu/focus/example.wav','Sound/fx/ui/menu/focus/example.WAV',
                   'fx/ambient/amb_dungeondrip_lp_01.wav'])
    assert.deepEqual(attr(p),{eax:0xffffffff,error:3});
  assert.equal(attr(path).eax,32);
  for (const p of ['FX/../Data/Sound/','Z:/fx/ambient/','fx2/ambient/','fx/ambient/file.dll'])
    assert.ok(attr(p).pending);
  for (const p of [path+'/', 'Data/Sound/not-here/'])
    assert.deepEqual(attr(p),{eax:0xffffffff,error:3});
  for (const p of ['Data/Sound//','Data/../','Data//Sound/','Z:/Data/Sound/'])
    assert.ok(attr(p).pending);
});

test('guest profile writes invalidate reads and change only the first existing user setting',()=>{
  const raw='[Other]\nbGeneralSubtitles=8\n[GamePlay]\r\n;keep\r\nbGeneralSubtitles=0\r\nbGeneralSubtitles=2';
  const existingIni=new TextEncoder().encode(raw);
  const {kernel,put,snapshot}=fixture({existingIni});
  const args=[put(0,'gameplay'),put(1,'BGeneralSubtitles')];
  const read=()=>kernel.call('GetPrivateProfileIntA',[...args,9,put(3,userIni)]).eax;
  const write=(value,path=userIni)=>kernel.call('WritePrivateProfileStringA',
    [...args,value===null?0:put(2,value),put(3,path)]);
  assert.equal(kernel.words('WritePrivateProfileStringA'),4);
  assert.equal(read(),0);
  assert.deepEqual(write('1'),{eax:1});
  assert.equal(read(),1);
  assert.equal(new TextDecoder().decode(existingIni),raw);
  const saved=snapshot();
  assert.equal(new TextDecoder().decode(saved),raw.replace('=0','=1'));
  for (const r of [write('2','Oblivion_default.ini'),write('2','Oblivion.ini'),write(null),
                   write('1\r\nOther=3'),write('2','../Oblivion.ini')]) assert.ok(r.pending);
  assert.deepEqual(snapshot(),saved);
  saved.fill(0);
  assert.equal(read(),1);
  assert.deepEqual(write('0'),{eax:1});
  assert.deepEqual(snapshot(),existingIni);
});

test('durable writes resume once, failures preserve the previous personal INI',async()=>{
  const existingIni=new TextEncoder().encode('[Gameplay]\nbGeneralSubtitles=0');
  const writes=[];
  const {kernel,put,snapshot}=fixture({existingIni,async saveIni(bytes){
    writes.push(bytes);
    if (writes.length===1) throw new DOMException('full','QuotaExceededError');
  }});
  const args=[put(0,'Gameplay'),put(1,'bGeneralSubtitles'),put(2,'1'),put(3,userIni)];
  const write=(thread=1)=>kernel.call('WritePrivateProfileStringA',args,thread,{start:0x10000});
  const first=write();
  assert.equal(first.pending,'io');
  assert.equal(write().ready,first.ready);
  assert.deepEqual(write(2),{eax:0,error:32});
  await first.ready;
  assert.deepEqual(write(),{eax:0,error:112});
  assert.deepEqual(snapshot(),existingIni);
  await write().ready;
  assert.deepEqual(snapshot(),existingIni);
  assert.deepEqual(write(),{eax:1});
  assert.equal(writes.length,2);
  assert.deepEqual(snapshot(),writes[1]);
  writes[1].fill(0);
  assert.equal(snapshot().at(-1),49);
});

const grass=['Display','bDoTallGrassEffect'],water=['Water','bUseWaterReflections'];
const fade=['LOD','fLODFadeOutMultObjects'],other=['Display','iSize W'];
const videoIni='[Display]\r\nbDoTallGrassEffect=1\r\niSize W=640\r\n'+
  '[Water]\nbUseWaterReflections=1\n[LOD]\nfLODFadeOutMultObjects=5.5000';
function graphics(text=videoIni,options={}) {
  const existingIni=new TextEncoder().encode(text);
  const ctx=fixture({existingIni,reducedGraphics:true,...options});
  const {guest,put,kernel}=ctx;
  const args=([section,item])=>[put(0,section),put(1,item)];
  const int=(key,path=userIni)=>kernel.call('GetPrivateProfileIntA',[...args(key),27,put(2,path)]);
  const read=(key,path=userIni,n=64)=>{
    const r=kernel.call('GetPrivateProfileStringA',[...args(key),put(2,'default'),0x18000,n,put(3,path)]);
    return new TextDecoder().decode(guest.slice(0x18000,0x18000+r.eax));
  };
  const write=(key,value,thread=1,path=userIni)=>kernel.call('WritePrivateProfileStringA',
    [...args(key),put(2,value),put(3,path)],thread,{start:0x12000});
  return {...ctx,int,read,write,existingIni};
}

test('player upgrades legacy video defaults once and preserves subsequent menu choices',async()=>{
  const raw='[Display]\r\niSize W=800\r\niMultiSample=4\r\nbDrawShadows=0\r\n'+
    '[BlurShaderHDR]\r\nbDoHighDynamicRange=0\r\n[BlurShader]\r\nbUseBlurShader=1\r\n[Audio]\r\nfVolume=0.5\r\n';
  const options={defaultDisplay:true,reducedGraphics:false};
  const {int,snapshot,saveOptions}=graphics(raw,options);
  const grass=['Display','bShadowsOnGrass'],filter=['Display','iShadowFilter'];
  const hdr=['BlurShaderHDR','bDoHighDynamicRange'],msaa=['Display','iMultiSample'];
  assert.deepEqual([grass,filter,hdr,msaa,['Display','bDrawShadows'],['BlurShader','bUseBlurShader'],
    ['Display','iSize W']].map(k=>int(k).eax),[1,2,1,0,1,0,800]);
  await saveOptions([[...grass,'0'],[...filter,'1'],[...hdr,'0'],[...msaa,'4']]);
  const saved=new TextDecoder().decode(snapshot());
  assert.ok(saved.endsWith('[Audio]\r\nfVolume=0.5\r\n'));
  const next=graphics(saved,options);
  assert.deepEqual(next.snapshot(),snapshot());
  assert.deepEqual([grass,filter,hdr,msaa].map(k=>next.int(k).eax),[0,1,0,4]);
  assert.deepEqual(graphics(raw).snapshot(),new TextEncoder().encode(raw));
});

test('reduced graphics only caps existing personal keys without raising lower object distances',()=>{
  for (const reducedGraphics of [undefined,false,1,'true']) {
    const {int,read}=graphics(videoIni,{reducedGraphics});
    assert.equal(int(grass).eax,1);
    assert.equal(read(fade),'5.5000');
  }
  const {int,read,snapshot,existingIni}=graphics(videoIni,{gameIni:videoIni});
  assert.equal(int(['DISPLAY','bdotallgrasseffect']).eax,0);
  assert.equal(read(water),'0');
  assert.equal(read(fade),'3.0000');
  assert.equal(read(fade,userIni,3),'3.');
  assert.equal(int(grass,'Oblivion.ini').eax,1);
  assert.equal(read(fade,'Oblivion.ini'),'5.5000');
  assert.equal(int(other).eax,640);
  assert.deepEqual(snapshot(),existingIni);
  for(const [raw,expected] of [['1.2500','1.2500'],['"2.5"','2.5'],['3','3'],['"4"','3.0000'],
    ['invalid','invalid'],['','']])
    assert.equal(graphics(videoIni.replace('5.5000',raw)).read(fade),expected);
  const missing=graphics('[Water]\nbDoTallGrassEffect=8\n');
  assert.equal(missing.int(grass).eax,27);
  assert.equal(missing.int(['Water',grass[1]]).eax,8);
  assert.equal(missing.read(fade),'default');
  assert.ok(missing.write(fade,'1').pending);
});

const buildings=['LOD','bDisplayLODBuildings'],trees=['LOD','bDisplayLODTrees'];
const distanceIni=videoIni+'\r\nbDisplayLODBuildings=1\r\nbDisplayLODTrees=1\r\n';

test('short distance requires both switches and leaves lower object fade values alone',()=>{
  for(const [reducedGraphics,shortDistance] of [[false,true],[1,true],[true,1],[true,'true'],[true,false]]) {
    const {int,read,write,snapshot}=graphics(distanceIni,{reducedGraphics,shortDistance});
    assert.equal(read(fade),reducedGraphics===true?'3.0000':'5.5000');
    assert.equal(int(buildings).eax,1);
    assert.equal(int(trees).eax,1);
    assert.equal(write(trees,'0').eax,1);
    assert.equal(new TextDecoder().decode(snapshot()),distanceIni.replace('Trees=1','Trees=0'));
  }
  for(const [raw,expected] of [['0.5000','0.5000'],['"0.25"','0.25'],['1','1'],['2.5','1.0000']])
    assert.equal(graphics(videoIni.replace('5.5000',raw),{shortDistance:true}).read(fade),expected);
  const missing=graphics(videoIni,{shortDistance:true});
  assert.equal(missing.int(trees).eax,27);
  assert.equal(missing.read(buildings),'default');
  assert.ok(missing.write(trees,'1').pending);
});

test('short distance isolates all five session keys while other settings persist',async()=>{
  const writes=[];
  const {read,int,write,snapshot,existingIni}=graphics(distanceIni,{shortDistance:true,
    gameIni:distanceIni,saveIni:bytes=>writes.push(bytes)});
  const keys=[grass,water,buildings,trees];
  assert.equal(read(fade),'1.0000');
  assert.equal(int(['lod','BDISPLAYLODTREES']).eax,0);
  for(const key of keys) {
    assert.equal(int(key).eax,0);
    assert.equal(int(key,'Oblivion.ini').eax,1);
    assert.deepEqual(write(key,'2'),{eax:1});
  }
  assert.deepEqual(write(fade,'4.0'),{eax:1});
  assert.deepEqual(snapshot(),existingIni);
  const durable=()=>write(other,'1280');
  const pending=durable();
  assert.equal(pending.pending,'io');
  assert.deepEqual(write(buildings,'0',2),{eax:0,error:32});
  await pending.ready;
  assert.deepEqual(durable(),{eax:1});
  const expected=new TextEncoder().encode(distanceIni.replace('640','1280'));
  assert.deepEqual(writes,[expected]);
  assert.deepEqual(snapshot(),expected);
  assert.equal(read(fade),'4.0');
  for(const key of keys) assert.equal(int(key).eax,2);
});

test('session graphics edits survive unrelated writes without entering stored INI bytes',async()=>{
  const writes=[];
  const {int,read,write,snapshot,existingIni}=graphics(videoIni,{saveIni(bytes){
    writes.push(bytes);
    if(writes.length===1) throw new DOMException('full','QuotaExceededError');
  }});
  assert.deepEqual(write(grass,'1'),{eax:1});
  assert.deepEqual(write(water,'1'),{eax:1});
  assert.deepEqual(write(['lod','FLODFadeOutMultObjects'],' 4.1250 '),{eax:1});
  assert.equal(read(fade),'4.1250');
  assert.equal(int(grass).eax,1);
  assert.equal(int(water).eax,1);
  assert.deepEqual(snapshot(),existingIni);
  assert.equal(writes.length,0);
  const durable=()=>write(other,'1280');
  const first=durable();
  assert.equal(first.pending,'io');
  assert.deepEqual(write(fade,'1',2),{eax:0,error:32});
  await first.ready;
  assert.deepEqual(write(grass,'0'),{eax:0,error:32});
  assert.deepEqual(durable(),{eax:0,error:112});
  assert.deepEqual(snapshot(),existingIni);
  assert.equal(read(fade),'4.1250');
  await durable().ready;
  assert.deepEqual(durable(),{eax:1});
  assert.equal(int(other).eax,1280);
  assert.equal(int(grass).eax,1);
  assert.equal(read(fade),'4.1250');
  const expected=new TextEncoder().encode(videoIni.replace('640','1280'));
  assert.deepEqual(writes,[expected,expected]);
  assert.deepEqual(snapshot(),expected);
  assert.deepEqual(write(fade,'2.0000'),{eax:1});
  assert.equal(read(fade),'2.0000');
  assert.deepEqual(snapshot(),expected);
  assert.equal(new TextDecoder().decode(existingIni),videoIni);
});

test('temporary graphics writes honor validation and the cumulative 1 MiB limit',()=>{
  const text=videoIni+'\n;'+'x'.repeat(1048576-videoIni.length-4);
  const {write,read,int}=graphics(text);
  assert.deepEqual(write(grass,'100'),{eax:1});
  assert.deepEqual(write(water,'11'),{eax:0,error:112});
  assert.deepEqual(write(other,'1024'),{eax:0,error:112});
  assert.equal(read(water),'0');
  assert.equal(int(other).eax,640);
  for (const r of [write(grass,'0\nOther=1'),write(grass,'1'.repeat(260)),
    write(grass,'0',1,'Oblivion.ini')]) assert.ok(r.pending);
  assert.equal(int(grass).eax,100);
  assert.deepEqual(write(grass,'1'),{eax:1});
  assert.deepEqual(write(other,'1024'),{eax:1});
  assert.equal(int(other).eax,1024);
  assert.equal(int(grass).eax,1);
  assert.deepEqual(write(grass,''),{eax:1});
  assert.equal(read(grass),'');
  assert.ok(int(grass).pending);
});

test('a successful template copy starts a fresh session view using the original template bytes',async()=>{
  const bytes=new TextEncoder().encode(videoIni);
  const mount={open:()=>1,info:()=>({bytes:bytes.length}),readAt:async()=>bytes,close(){}};
  const {kernel,put,dir,read,write,snapshot}=graphics(videoIni,{mount});
  dir(documents+'\\My Games');
  dir(documents+'\\My Games\\Oblivion');
  assert.equal(write(fade,'4.5').eax,1);
  const copy=flag=>kernel.call('CopyFileA',[put(0,'Oblivion_default.ini'),put(1,userIni),flag]);
  assert.equal(copy(1).error,80);
  assert.equal(read(fade),'4.5');
  await copy(0).ready;
  assert.equal(read(fade),'4.5');
  assert.equal(copy(0).eax,1);
  assert.equal(read(fade),'3.0000');
  assert.deepEqual(snapshot(),bytes);
  assert.equal(new TextDecoder().decode(bytes),videoIni);
});

test('fresh player autosave queries stay within the Saves directory and never probe a mod',()=>{
  const {kernel,put,dir}=fixture({mount:{has(){throw Error('unexpected asset lookup');}}});
  const attr=p=>kernel.call('GetFileAttributesA',[put(0,p)]);
  const path=saveDir+'\\autosave.ess';
  assert.deepEqual(attr(path),{eax:0xffffffff,error:3});
  for (const folder of [documents+'\\My Games',documents+'\\My Games\\Oblivion',saveDir])
    assert.equal(dir(folder).eax,1);
  assert.deepEqual(attr(saveDir),{eax:16});
  for (const leaf of ['autosave.ess','AutoSave.BAK','Save 1 - Player.ESS']) {
    const p=saveDir.toUpperCase().replaceAll('\\','/')+'/'+leaf;
    assert.equal(saveLeaf(p),leaf);
    assert.deepEqual(attr(p),{eax:0xffffffff,error:2});
  }
  for (const p of ['autosave.ess',path.replace('Player','Other'),path.replace('Saves','Saves2'),
    ...['../autosave.ess','tmp/a.ess','sub\\a.ess','x:meta.ess','CON.ess','auto.esp','*.ess','a.ess/'].map(n=>saveDir+'/'+n)]) {
    assert.equal(saveLeaf(p),undefined);
    assert.ok(attr(p).pending,p);
  }
});

test('sewer exit texture directory probes do not expose mod directories at the install root',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const path='Data/Textures/Landscape/LOD/test.dds';
  const mount=mountReadOnly([{id:'mod',source:{files:[{path,bytes:8}],
    readAt(){throw Error('metadata only');}}}],1);
  const {kernel,put}=fixture({mount});
  const attr=p=>kernel.call('GetFileAttributesA',[put(0,p)]);
  for (const name of ['Textures\\','./Textures/Landscape/','tExtures/Landscape/LOD/']) {
    assert.deepEqual(attr(name),{eax:0xffffffff,error:3});
    assert.deepEqual(attr('Data/'+name.replace('./','')),{eax:16});
  }
  assert.deepEqual(attr(path),{eax:32});
  assert.deepEqual(attr(path+'/'),{eax:0xffffffff,error:3});
  for (const name of ['Textures2/','Textures/../Data/','Textures//','Z:/Textures/'])
    assert.ok(attr(name).pending);
});

test('DistantLOD lookup leaves archive fallback and mod precedence to the guest',async()=>{
  const {mountReadOnly}=await import('../../web/vfs/readonly.mjs');
  const path='DistantLOD/Tamriel_7_20.lod';
  const mount=mountReadOnly([{id:'mod',source:{files:[{path:'Data/'+path,bytes:24}],
    readAt(){throw Error('metadata only');}}}],1);
  const {kernel,put}=fixture({mount});
  const attr=p=>kernel.call('GetFileAttributesA',[put(0,p)]);
  for (const name of ['DistantLOD\\',path,'./distantlod/Tamriel_-7_20.LOD'])
    assert.deepEqual(attr(name),{eax:0xffffffff,error:3});
  assert.deepEqual(attr('Data/DistantLOD/'),{eax:16});
  assert.deepEqual(attr('Data/'+path),{eax:32});
  for (const name of ['Z:/'+path,path+'.dll','DistantLOD/sub/test.lod','DistantLOD/../a.lod'])
    assert.ok(attr(name).pending);
});

test('background pathfinding is independent of graphics and never overwrites the personal setting',async()=>{
  const key=['pathfinding','bBackgroundPATHING'];
  const template=distanceIni+'\r\n[PathFinding]\r\nbBackgroundPathing=0\r\n';
  for(const backgroundPathing of [false,1,'true',undefined])
    assert.equal(graphics(template,{backgroundPathing}).int(key).eax,0);
  assert.equal(graphics(distanceIni,{backgroundPathing:true}).int(key).eax,27);
  for(const reducedGraphics of [true,false]) {
    const writes=[];
    const {read,int,write,snapshot,existingIni}=graphics(template,{
      backgroundPathing:true,reducedGraphics,shortDistance:true,
      gameIni:template,saveIni:bytes=>writes.push(bytes)});
    assert.equal(int(key).eax,1);
    assert.equal(read(key),'1');
    assert.equal(int(key,'Oblivion.ini').eax,0);
    assert.equal(read(fade),reducedGraphics?'1.0000':'5.5000');
    assert.deepEqual(write(key,'0'),{eax:1});
    assert.equal(int(key).eax,0);
    assert.deepEqual(write(key,'1'),{eax:1});
    assert.deepEqual(snapshot(),existingIni);
    const save=()=>write(other,'1280');
    await save().ready;
    assert.deepEqual(save(),{eax:1});
    assert.deepEqual(writes,[new TextEncoder().encode(template.replace('640','1280'))]);
    assert.equal(int(key).eax,1);
    assert.deepEqual(snapshot(),writes[0]);
  }
});

test('reduced lighting changes just three existing personal keys for one session',async()=>{
  const light=[['Display','bDoCanopyShadowPass'],['Display','bDoSpecularPass'],['Water','bUseWaterDepth']];
  const text=distanceIni.replace('[Display]','[Display]\nbDoCanopyShadowPass=1\nbDoSpecularPass=1')
    .replace('[Water]','[Water]\nbUseWaterDepth=1\nbUseWaterShader=1')+'bDisplayLODLand=1\n';
  for(const reducedLighting of [false,undefined,'1',1]) {
    const {int}=graphics(text,{reducedLighting,shortDistance:true});
    for(const k of light) assert.equal(int(k).eax,1);
  }
  for(const reducedGraphics of [false,true]) {
    const writes=[];
    const {int,read,write,snapshot,existingIni}=graphics(text,{reducedGraphics,reducedLighting:true,
      gameIni:text,shortDistance:true,saveIni:bytes=>writes.push(bytes)});
    assert.equal(read(fade),reducedGraphics?'1.0000':'5.5000');
    assert.equal(int(grass).eax,reducedGraphics?0:1);
    assert.equal(int(['Water','bUseWaterShader']).eax,1);
    assert.equal(int(['LOD','bDisplayLODLand']).eax,1);
    for(const k of light) {
      assert.equal(int(k).eax,0);
      assert.equal(int(k,'Oblivion.ini').eax,1);
      assert.deepEqual(write(k,'2'),{eax:1});
    }
    assert.deepEqual(snapshot(),existingIni);
    await write(other,'1280').ready;
    assert.deepEqual(write(other,'1280'),{eax:1});
    assert.deepEqual(writes,[new TextEncoder().encode(text.replace('640','1280'))]);
    for(const k of light) assert.equal(read(k),'2');
  }
  const missing=graphics(distanceIni,{reducedLighting:true});
  for(const k of light) assert.equal(missing.int(k).eax,27);
});

test('first-run slider and control writes insert missing keys once in the correct section',()=>{
  const raw='[GamePlay]\r\n;notes\r\n[Controls]\nForward=0011FFFF';
  const {kernel,put,snapshot}=fixture({existingIni:new TextEncoder().encode(raw)});
  const write=(section,key,value)=>kernel.call('WritePrivateProfileStringA',
    [put(0,section),put(1,key),put(2,value),put(3,userIni)]);
  assert.equal(write('GamePlay','fDifficulty','0.02').eax,1);
  assert.equal(write('Gameplay','fdifficulty','0.04').eax,1);
  assert.equal(write('Controls','Ready Weapon','0021FFFF').eax,1);
  assert.ok(write('Bad','Unknown','1').pending);
  assert.equal(new TextDecoder().decode(snapshot()),
    '[GamePlay]\r\nfDifficulty=0.04\r\n;notes\r\n[Controls]\nReady Weapon=0021FFFF\nForward=0011FFFF');
});

test('menu edits commit together, exclude temporary overrides and survive a failed save',async()=>{
  const raw='[Display]\niSize W=640\niSize H=480\nbDoCanopyShadowPass=1\n';
  const writes=[];
  let fail=true;
  const services=profileServices(new Uint8Array(0x20000),{
    existingIni:new TextEncoder().encode(raw),reducedLighting:true,
    saveIni:async bytes=>{if (fail) throw Error('stale profile revision');writes.push(bytes);}
  });
  const edits=[['Display','iSize W','800'],['Display','iSize H','600'],
    ['Display','fGamma','0.736000'],['Display','bDoCanopyShadowPass','0']];
  await assert.rejects(services.saveOptions(edits),/stale/);
  assert.equal(new TextDecoder().decode(services.snapshot()),raw);
  fail=false;
  await services.saveOptions(edits);
  await services.saveOptions(edits);
  assert.equal(writes.length,1);
  assert.deepEqual(services.snapshot(),writes[0]);
  assert.equal(new TextDecoder().decode(writes[0]),
    '[Display]\nfGamma=0.736000\niSize W=800\niSize H=600\nbDoCanopyShadowPass=1\n');
});

test('Video menu changes to short distance overrides stay readable for the current session',async()=>{
  const {read,saveOptions,existingIni,snapshot}=graphics(distanceIni,{shortDistance:true});
  await saveOptions([['LOD','fLODFadeOutMultObjects','1.140000'],['LOD','bDisplayLODTrees','1']]);
  assert.equal(read(fade),'1.140000');
  assert.equal(read(trees),'1');
  assert.deepEqual(snapshot(),existingIni);
});
