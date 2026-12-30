import {test} from 'node:test';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
import {readSavePlugins,compareSavePlugins} from '../../web/mods/save.mjs';
import {restoreSaves} from '../../web/vfs/save_store.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';
import {downloadBackup,prepareRestore} from '../../web/vfs/player_backup.mjs';
import {playerSaves,listSaveExports,readSaveExport} from '../../web/vfs/save_export.mjs';
import {prepareBackup} from '../../web/mods/backups.mjs';
import {inspectBackup} from '../../web/mods/restore.mjs';
import {profileFingerprint} from '../../web/vfs/mod_profile.mjs';
import {planInsert,saveCapacity} from '../../web/vfs/save_insert.mjs';

const master='Oblivion.esm',width=256,height=192;
function fixture(names,location='Testing',player='A') {
  const bstr=text=>Buffer.concat([Buffer.of(text.length),Buffer.from(text,'latin1')]);
  const header=Buffer.concat([Buffer.alloc(42),bstr(player+'\0'),Buffer.of(1,0),bstr(location+'\0')]);
  const end=header.length+36+width*height*3;
  const bytes=Buffer.concat([header,Buffer.alloc(end-header.length),Buffer.of(names.length),
    ...names.map(bstr),Buffer.alloc(4)]);
  bytes.write('TES4SAVEGAME');
  bytes[13]=125;
  bytes.writeUInt32LE(end-38,34);
  bytes.writeUInt32LE(width*height*3+8,header.length+24);
  bytes.writeUInt32LE(width,header.length+28);
  bytes.writeUInt32LE(height,header.length+32);
  return {end,bytes};
}
test('read variable-length header and 255 plugin slots without loading screenshot or entire save',async()=>{
  const names=[master,...Array.from({length:254},(_,i)=>String(i).padStart(251,'a')+'.esp')];
  const {bytes,end}=fixture(names,'x'.repeat(254),'y'.repeat(254));
  const reads=[];
  const file={size:bytes.length,name:'old.BAK',slice(start,stop) {
    reads.push([start,stop]);
    return new Blob([bytes.subarray(start,stop)]);
  }};
  assert.deepEqual(await readSavePlugins(file),names);
  assert.deepEqual(reads,[[0,592],[end,end+1],[end+1,bytes.length]]);
  assert.ok(reads.every(([a,b])=>b-a<=65536));
  const normal=new File([fixture([master,'Check.esp']).bytes],'quicksave.ESS');
  assert.deepEqual(await readSavePlugins(normal),[master,'Check.esp']);
});

test('reject malformed headers, out-of-bounds sizes, unsafe names and partial name tables',async()=>{
  const read=(bytes,name='test.ess')=>readSavePlugins(new File([bytes],name));
  const {bytes,end}=fixture([master,'A.esp']);
  for (const offset of [0,13,34,42,44,end-4-width*height*3,end,end+1]) {
    const damaged=Buffer.from(bytes);
    damaged[offset]^=255;
    await assert.rejects(read(damaged));
  }
  for (const length of [12,14,42,54,end,end+5,bytes.length-1]) await assert.rejects(read(bytes.subarray(0,length)));
  for (const names of [[],['A.esp'],[master,'x.esp','X.ESP'],[master,'A.DLL'],[master,'../A.esp'],
    [master,'a\\b.esp'],[master,'NUL.ESP'],[master,'#a.esp'],[master,'a\0.esp'],[master,'é.esp']])
    await assert.rejects(read(fixture(names).bytes));
  await assert.rejects(read(bytes,'test.exe'));
});

test('added or missing plugins do not imply relative order changed',()=>{
  const names=[master,'A.esp','B.esp','C.esp'];
  assert.equal(compareSavePlugins(names,names.map(x=>x.toUpperCase())).matches,true);
  const diff=compareSavePlugins(names,[master,'Extra.esp','B.esp','C.esp']);
  assert.deepEqual(diff,{matches:false,missing:['A.esp'],extra:['Extra.esp'],reordered:false});
  assert.equal(compareSavePlugins(names,[master,'C.esp','B.esp']).reordered,true);
});

async function destination(id='unit') {
  const gameProfile='tes4-1.0.228-cb6aa2fb',config={gameProfile,id,saveNamespace:id};
  const ordered=[{name:master,sha256:'b'.repeat(64),masters:[]}],packages=[{id:'base',digest:'c'.repeat(64)}];
  const fingerprint=await profileFingerprint(config,packages,ordered);
  return {saveKey:'m0:'+id+':'+fingerprint,saveContext:JSON.stringify([gameProfile,id,id,fingerprint]),
    lock:{fingerprint,config,ordered,packages}};
}
const preview=await destination(),{fingerprint}=preview.lock;
const name='ReOblivion-saves-'+preview.saveKey;
const path=saveDir+'\\QuickSave.ess';
async function journalFixture(profile=preview,names=[master]) {
  const journal={rows:[],load(){return [];},replace(row){this.rows=[structuredClone(row)];}};
  const {saves}=await restoreSaves(journal,profile.saveContext);
  async function write(names=[master]) {
    const bytes=fixture(names).bytes;
    bytes[38]=journal.rows.length?(journal.rows[0].revision+1):1;
    const writer=saves.create(path);
    assert.ok(writer.write(0,bytes));
    await writer.prepare();
    writer.close();
    return bytes;
  }
  const first=await write(names);
  saves.rotate(path,saveDir+'\\QuickSave.bak');
  const next=await write(names);
  const name='ReOblivion-saves-'+profile.saveKey;
  const storage={opened:0,closed:0,databases:async()=>[{name,version:1}],open(database) {
    assert.equal(database,name);
    this.opened++;
    const request={result:{version:1,close:()=>{this.closed++;},transaction:(table,mode)=>{
      assert.equal(table,'slots');
      assert.equal(mode,'readonly');
      const store={keyPath:'key',getAllKeys:()=>({result:journal.rows.map(r=>r.key)}),
        get:key=>({result:structuredClone(journal.rows.find(r=>r.key===key))})};
      const tx={objectStore:()=>store};
      queueMicrotask(()=>tx.oncomplete());
      return tx;
    }}};
    queueMicrotask(()=>request.onsuccess());
    return request;
  }};
  return {write,first,next,storage,journal};
}

test('export verified ESS and rotated previous generation without retaining save bytes or changing storage',async()=>{
  const {first,next,storage,journal}=await journalFixture();
  const before=structuredClone(journal.rows);
  const entries=await listSaveExports(preview,storage);
  assert.deepEqual(entries.map(e=>[e.part,e.revision]),[['latest',2],['previous',1]]);
  assert.ok(entries.every(e=>!('bytes' in e)));
  const stems=new Set();
  for (const [i,entry] of entries.entries()) {
    const {bytes,stem,sidecar}=await prepareBackup(preview,entry,storage);
    assert.deepEqual([...bytes],[...(i?first:next)]);
    assert.equal(sidecar.sha256,createHash('sha256').update(bytes).digest('hex'));
    assert.equal(sidecar.file,stem+'.ess');
    assert.equal(sidecar.leaf,'QuickSave.ess');
    assert.equal(sidecar.fingerprint,fingerprint);
    assert.deepEqual(sidecar.savePlugins,[master]);
    assert.ok(!JSON.stringify(sidecar).includes('TES4SAVEGAME'));
    stems.add(stem);
  }
  assert.equal(stems.size,2);
  assert.deepEqual(journal.rows,before);
  assert.equal(storage.opened,storage.closed);
});

test('a changed generation, plugin mismatch, stale context or wrong leaf cannot be silently exported',async()=>{
  const {write,storage,journal}=await journalFixture();
  const [old,backup]=await listSaveExports(preview,storage);
  await write([master,'Absent.esp']);
  for (const entry of [old,backup]) await assert.rejects(readSaveExport(preview,entry,storage),/changed/);
  const [current]=await listSaveExports(preview,storage);
  await assert.rejects(prepareBackup(preview,current,storage),/plugin names/);
  const row=journal.rows[0];
  row.latest.context='another game';
  assert.ok((await listSaveExports(preview,storage))[0].invalid);
  row.latest.context=preview.saveContext;
  row.latest.leaf='Other.ess';
  assert.ok((await listSaveExports(preview,storage))[0].invalid);
  row.key='../bad.ess';
  assert.ok((await listSaveExports(preview,storage))[0].invalid);
  assert.equal(storage.opened,storage.closed);
});

test('corrupt latest is quarantined while an intact earlier ESS stays independently downloadable',async()=>{
  const {storage,journal,first}=await journalFixture();
  const [old]=await listSaveExports(preview,storage);
  journal.rows[0].latest.bytes[125]^=1;
  const [invalid,previous]=await listSaveExports(preview,storage);
  assert.equal(invalid.invalid,true);
  await assert.rejects(prepareBackup(preview,old,storage),/verification/);
  assert.deepEqual([...(await prepareBackup(preview,previous,storage)).bytes],[...first]);
  journal.rows[0].previous.sha256='d'.repeat(64);
  assert.ok((await listSaveExports(preview,storage)).every(e=>e.invalid));
});

test('missing, deleted and unsupported databases never initialize a slot store',async()=>{
  let opened=0,aborted=0;
  const missing={databases:async()=>[{name:'other',version:1}],open(){opened++;}};
  assert.deepEqual(await listSaveExports(preview,missing),[]);
  await assert.rejects(listSaveExports({...preview,saveKey:'other'},missing),/profile/);
  await assert.rejects(listSaveExports({...preview,saveContext:'other'},missing),/profile/);
  await assert.rejects(listSaveExports(preview,{...missing,databases:async()=>[{name,version:2}]}),/version/);
  assert.equal(opened,0);
  const deleted={databases:async()=>[{name,version:1}],open() {
    const req={error:Error('aborted'),transaction:{abort(){aborted++;req.onerror();}}};
    queueMicrotask(()=>req.onupgradeneeded());
    return req;
  }};
  await assert.rejects(listSaveExports(preview,deleted),/aborted/);
  assert.equal(aborted,1);
});

async function exportedPair() {
  const {storage,next,journal}=await journalFixture();
  const [entry]=await listSaveExports(preview,storage);
  const {stem,bytes,sidecar}=await prepareBackup(preview,entry,storage);
  const files=(changes={},data=bytes)=>[new File([data],stem+'.ess'),
    new File([JSON.stringify({...sidecar,...changes})],stem+'.json')];
  return {storage,next,journal,sidecar,files};
}
const empty={databases:async()=>[],open(){assert.fail('unexpected write');}};

test('restore accepts only the intact export pair and matching package and plugin lock',async()=>{
  const {files,next,sidecar}=await exportedPair();
  const target=await destination('new');
  const check=(pair,profile=target)=>inspectBackup(profile,pair,'',empty);
  const ok=await check(files().reverse());
  assert.deepEqual([ok.source,ok.destination,ok.leaf,ok.revision],['unit','new','QuickSave.ess',2]);
  assert.equal((await check(files({backupLeaf:undefined}))).leaf,ok.leaf);
  await assert.rejects(ok.commit(),/confirm/);
  await assert.rejects(ok.commit({confirmed:'yes'}),/confirm/);
  await assert.rejects(check(files().slice(0,1)),/both files/);
  await assert.rejects(check([files()[0],new File(['{'],'a.json')]),/JSON/);
  await assert.rejects(check([new File([next],'renamed.ess'),files()[1]]),/original filenames/);
  const changes=[{schema:'other'},{file:'other.ess'},{leaf:'Other.ess'},{leaf:'../QuickSave.ess'},
    {backupLeaf:'other.bak'},{revision:3},{modifiedMs:0},{size:0},{sha256:'0'.repeat(64)},
    {fingerprint:'0'.repeat(64)},{savePlugins:[master,'missing.esp']},
    {plugins:[{...sidecar.plugins[0],masters:['other.esm']}]},
    {plugins:[{...sidecar.plugins[0],sha256:'0'.repeat(64)}]},
    {packages:[]},{profile:{...sidecar.profile,gameProfile:'different'}}];
  for (const change of changes) await assert.rejects(check(files(change)));
  await assert.rejects(check(files(),{...target,lock:{...target.lock,fingerprint}}),/fingerprint/);
  await assert.rejects(check(files(),{...target,saveKey:preview.saveKey}),/profile/);
  next[120]^=1;
  await assert.rejects(check(files({},next)),/checksum/);
  const pair=files(),plan=await check(pair);
  pair[0].arrayBuffer=async()=>Uint8Array.from(next).buffer;
  await assert.rejects(plan.commit({confirmed:true}),/changed/);
  await assert.rejects(plan.commit({confirmed:true}),/confirm/);
});

test('restore rejects occupied slots, unsafe aliases, broken journals and aggregate volume overflow',async()=>{
  const {files,storage,sidecar,journal}=await exportedPair();
  const plan=alias=>inspectBackup(preview,files(),alias,storage);
  for (const alias of ['','quicksave','QUICKSAVE']) await assert.rejects(plan(alias),/already exists/);
  for (const alias of [' ','../slot','slot.ess','CON','LPT1','X ','x'.repeat(49)]) await assert.rejects(plan(alias));
  assert.equal((await plan('Recovered 2')).leaf,'Recovered 2.ess');
  const large={...sidecar,leaf:'Large.ess',size:saveCapacity-sidecar.size};
  await assert.rejects(planInsert(preview,large,storage),/64 MiB/);
  assert.equal(typeof await planInsert(preview,{...large,size:large.size-sidecar.size},storage),'function');
  journal.rows[0].latest.bytes[52]^=1;
  await assert.rejects(plan('New'),/damaged/);
  assert.equal(storage.opened,storage.closed);
});

test('regular player exports both generations as standalone, renameable backups',async()=>{
  const {storage,first,next,journal}=await journalFixture(playerSaves,[master,'Check.esp']);
  const before=structuredClone(journal.rows);
  const entries=await listSaveExports(playerSaves,storage);
  assert.equal(entries.length,2);
  for (const [i,entry] of entries.entries()) {
    const file=await downloadBackup(entry,storage);
    assert.match(file.name,/\.reoblivion$/);
    const bytes=new Uint8Array(await file.arrayBuffer());
    assert.deepEqual(Buffer.from(bytes.slice(-entry.size)),i?first:next);
    const plan=await prepareRestore(new File([file],'my copy (1).reoblivion'),storage);
    assert.equal(plan.leaf,'Restored 1.ess');
    bytes[0]^=1;
    await assert.rejects(prepareRestore(new File([bytes],file.name),empty),/version/);
    bytes[0]^=1;
    bytes[bytes.length-5]^=1;
    await assert.rejects(prepareRestore(new File([bytes],file.name),empty),/damaged/);
    await assert.rejects(prepareRestore(file.slice(0,10),empty));
  }
  assert.deepEqual(journal.rows,before);
  await assert.rejects(listSaveExports({...playerSaves},storage),/profile/);
  await assert.rejects(prepareRestore(new File([next],'unverified.ess'),empty));
});

test('regular player rejects a mismatched plugin list and a stale selection',async()=>{
  const {storage,write}=await journalFixture(playerSaves,[master,'Check.esp']);
  const [entry]=await listSaveExports(playerSaves,storage);
  await write([master]);
  await assert.rejects(downloadBackup(entry,storage),/changed/);
  const [replacement]=await listSaveExports(playerSaves,storage);
  await assert.rejects(downloadBackup(replacement,storage),/different game files/);
});
