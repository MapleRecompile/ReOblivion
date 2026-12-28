import {test} from 'node:test';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
import {readSavePlugins,compareSavePlugins} from '../../web/mods/save.mjs';
import {restoreSaves} from '../../web/vfs/save_store.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';
import {listSaveExports,readSaveExport} from '../../web/vfs/save_export.mjs';
import {prepareBackup} from '../../web/mods/backups.mjs';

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

const fingerprint='a'.repeat(64),gameProfile='tes4-1.0.228-cb6aa2fb';
const preview={saveKey:'m0:unit:'+fingerprint,saveContext:JSON.stringify([gameProfile,'unit','unit',fingerprint]),
  lock:{fingerprint,config:{gameProfile,id:'unit',saveNamespace:'unit'},
    ordered:[{name:master,sha256:'b'.repeat(64),masters:[]}],packages:[{id:'base',digest:'c'.repeat(64)}]}};
const name='ReOblivion-saves-'+preview.saveKey;
const path=saveDir+'\\QuickSave.ess';
async function journalFixture() {
  const journal={rows:[],load(){return [];},replace(row){this.rows=[structuredClone(row)];}};
  const {saves}=await restoreSaves(journal,preview.saveContext);
  async function write(names=[master]) {
    const bytes=fixture(names).bytes;
    bytes[38]=journal.rows.length?(journal.rows[0].revision+1):1;
    const writer=saves.create(path);
    assert.ok(writer.write(0,bytes));
    await writer.prepare();
    writer.close();
    return bytes;
  }
  const first=await write();
  saves.rotate(path,saveDir+'\\QuickSave.bak');
  const next=await write();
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
  for (const entry of [old,backup]) await assert.rejects(readSaveExport(preview,entry,storage),/变化/);
  const [current]=await listSaveExports(preview,storage);
  await assert.rejects(prepareBackup(preview,current,storage),/插件名/);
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
  await assert.rejects(prepareBackup(preview,old,storage),/校验/);
  assert.deepEqual([...(await prepareBackup(preview,previous,storage)).bytes],[...first]);
  journal.rows[0].previous.sha256='d'.repeat(64);
  assert.ok((await listSaveExports(preview,storage)).every(e=>e.invalid));
});

test('missing, deleted and unsupported databases never initialize a slot store',async()=>{
  let opened=0,aborted=0;
  const missing={databases:async()=>[{name:'other',version:1}],open(){opened++;}};
  assert.deepEqual(await listSaveExports(preview,missing),[]);
  await assert.rejects(listSaveExports({...preview,saveKey:'other'},missing),/配置/);
  await assert.rejects(listSaveExports({...preview,saveContext:'other'},missing),/配置/);
  await assert.rejects(listSaveExports(preview,{...missing,databases:async()=>[{name,version:2}]}),/版本/);
  assert.equal(opened,0);
  const deleted={databases:async()=>[{name,version:1}],open() {
    const req={error:Error('aborted'),transaction:{abort(){aborted++;req.onerror();}}};
    queueMicrotask(()=>req.onupgradeneeded());
    return req;
  }};
  await assert.rejects(listSaveExports(preview,deleted),/aborted/);
  assert.equal(aborted,1);
});
