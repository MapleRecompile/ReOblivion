import {test} from 'node:test';
import assert from 'node:assert/strict';
import {restoreSaves} from '../../web/vfs/save_store.mjs';
import {readFiles} from '../../web/vfs/read_files.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';

const path=saveDir+'\\autosave.ess',context='installation:original-plugin-order';
const encode=s=>new TextEncoder().encode(s);
const data=n=>encode('TES4SAVEGAME'+n);
function storage() {
  return {
    rows:[],
    load(){return structuredClone(this.rows);},
    get(key){return this.load().find(row=>row.key===key);},
    replace(row,expected,from) {
      if (this.failure) throw this.failure;
      const key=from?.leaf.toLowerCase()??row.key;
      if (from) {
        assert.equal(this.get(key).latest.checksum,from.checksum);
        assert.equal(this.get(row.key),undefined);
      }
      this.rows=this.rows.filter(old=>old.key!==key);
      if (row.latest) this.rows.push(structuredClone(row));
    }
  };
}
async function write(state,bytes,error) {
  const guest=new Uint8Array(0x20000),p=65536,buf=p+512;
  const {call,stats}=readFiles(guest,state);
  guest.set(encode(path+'\0'),p);
  const h=call('CreateFileA',[p,0x40000000,3,0,2,128,0]).eax;
  guest.set(bytes,buf);
  assert.equal(call('WriteFile',[h,buf,bytes.length,p+480,0]).eax,1);
  const old=state.saves.read(path);
  const close=()=>call('CloseHandle',[h],1,{start:0x18000,end:0x18008});
  const pending=close();
  assert.equal(pending.pending,'io');
  assert.equal(close().ready,pending.ready);
  assert.equal(call('CloseHandle',[h],2).error,32);
  assert.equal(call('WriteFile',[h,buf,1,p+480,0]).error,32);
  await pending.ready;
  assert.deepEqual(state.saves.read(path),old);
  assert.deepEqual(close(),error?{eax:0,error}:{eax:1});
  assert.equal(close().error,6);
  assert.equal(stats().handles,0);
  assert.equal(state.saves.stats().writers,0);
  assert.deepEqual(state.saves.read(path),error?old:bytes);
}

test('save journal survives replacement, interruption and quota failure',async()=>{
  const db=storage(),state=await restoreSaves(db,context);
  await write(state,data(1));
  const interrupted=state.saves.create(path);
  interrupted.write(0,data(2));
  assert.deepEqual((await restoreSaves(db,context)).saves.read(path),data(1));
  interrupted.abort();
  db.failure=Object.assign(Error('quota'),{name:'QuotaExceededError'});
  await write(state,data(2),112);
  db.failure=Error('denied');
  await write(state,data(2),5);
  db.failure=null;
  await write(state,encode('TES4'),5);
  assert.deepEqual(state.revisions(),[1]);
  await write(state,data(2));
  const fresh=await restoreSaves(db,context);
  assert.deepEqual(fresh.revisions(),[2]);
  assert.deepEqual(fresh.saves.read(path),data(2));
  await assert.rejects(restoreSaves(db,'other-plugin-order'),/incompatible/);
});

test('damaged payload or metadata falls back to previous generation without overwriting either copy',async()=>{
  const db=storage(),state=await restoreSaves(db,context);
  await write(state,data(1));
  await write(state,data(2));
  const original=db.load();
  for (const damage of [
    record=>record.bytes[12]^=1,
    record=>record.bytes=record.bytes.slice(0,-1),
    record=>record.modifiedMs++,
    record=>record.checksum='bad'
  ]) {
    db.rows=structuredClone(original);
    damage(db.rows[0].latest);
    const damaged=db.load();
    const fallback=await restoreSaves(db,context);
    assert.deepEqual(fallback.recovered,['autosave.ess']);
    assert.deepEqual(fallback.saves.read(path),data(1));
    await write(fallback,data(3),5);
    assert.deepEqual(db.rows,damaged);
  }
  db.rows[0].previous.bytes[12]^=1;
  await assert.rejects(restoreSaves(db,context),/invalid save/);
});

test('game backup rotation is isolated, pins the prior generation and survives the next launch',async()=>{
  const db=storage(),state=await restoreSaves(db,context);
  const backup=saveDir+'\\autosave.bak',guest=new Uint8Array(0x20000);
  const {call,words}=readFiles(guest,state);
  const put=(p,s)=>{guest.set(encode(s+'\0'),p);return p;};
  const move=(src=path,dest=backup)=>call('MoveFileA',[put(65536,src),put(66048,dest)]);
  const del=dest=>call('DeleteFileA',[put(65536,dest)]);
  assert.equal(words('MoveFileA'),2);
  assert.equal(move().error,2);
  await write(state,data(1));
  assert.ok(move(path,saveDir+'\\other.bak').pending);
  assert.ok(move(path,'Data\\autosave.bak').pending);
  assert.ok(move(path,saveDir+'\\..\\autosave.bak').pending);
  assert.ok(del(path).pending);
  assert.equal(del('Warnings.txt').error,2);
  const h=call('CreateFileA',[put(65536,path),0x80000000,3,0,3,128,0]).eax;
  assert.equal(move().error,32);
  assert.equal(call('CloseHandle',[h]).eax,1);
  assert.deepEqual(move(path.toUpperCase()),{eax:1});
  assert.equal(state.saves.stat(path),undefined);
  assert.deepEqual(state.saves.read(backup),data(1));
  assert.deepEqual(state.saves.list(),[]);
  assert.equal(del(backup).error,32);
  const interrupted=await restoreSaves(db,context);
  assert.deepEqual(interrupted.saves.read(path),data(1));
  assert.equal(interrupted.saves.stat(backup),undefined);
  // The CRT closes an empty file, then reopens it for the real write.
  assert.ok(state.saves.create(path).close());
  assert.equal(state.saves.stat(path).bytes,0);
  await write(state,data(2));
  const reopened=await restoreSaves(db,context);
  assert.deepEqual(reopened.revisions(),[2]);
  assert.deepEqual(reopened.saves.read(path),data(2));
  assert.deepEqual(reopened.saves.read(backup),data(1));
  assert.deepEqual(reopened.saves.list().map(r=>r.path),['autosave.ess']);
  assert.equal(move().error,183);
  assert.equal(del(backup).eax,1);
  assert.equal(move().eax,1);
  await write(state,data(3));
  const third=await restoreSaves(db,context);
  assert.deepEqual(third.saves.read(path),data(3));
  assert.deepEqual(third.saves.read(backup),data(2));
  assert.equal(third.saves.stats().used,data(2).length+data(3).length);
  db.rows[0].latest.bytes[12]^=1;
  const fallback=await restoreSaves(db,context);
  assert.deepEqual(fallback.recovered,['autosave.ess']);
  assert.deepEqual(fallback.saves.read(path),data(2));
});

test('a failed rotated commit restores the old name without publishing partial bytes',async()=>{
  const db=storage(),state=await restoreSaves(db,context);
  const backup=saveDir+'\\autosave.bak';
  await write(state,data(1));
  const {saves}=state;
  assert.equal(saves.rotate(path,backup),0);
  const writer=saves.create(path);
  writer.write(0,data(2));
  db.failure=Object.assign(Error('quota'),{name:'QuotaExceededError'});
  await assert.rejects(writer.prepare(),/quota/);
  writer.abort();
  assert.deepEqual(saves.read(path),data(1));
  assert.equal(saves.stat(backup),undefined);
  assert.deepEqual((await restoreSaves(db,context)).saves.read(path),data(1));
  assert.equal(saves.rotate(path,backup),0);
  const overflow=saves.create(path);
  assert.equal(overflow.write(64*1024*1024,data(2)),false);
  assert.equal(overflow.close(),false);
  assert.deepEqual(saves.read(path),data(1));
  assert.deepEqual(saves.stats(),{used:data(1).length,files:1,writers:0});
});

for (const part of ['latest','previous']) test('delete only '+part+' and keep the live autosave writable',async()=>{
  const db=storage(),state=await restoreSaves(db,context);
  const bak=saveDir+'\\autosave.bak';
  await write(state,data(1));
  assert.equal(state.saves.rotate(path,bak),0);
  await write(state,data(2));
  const key='autosave.ess',entry={key,part,checksum:db.rows[0][part].checksum};
  const read=state.saves.reader(path);
  await assert.rejects(state.deleteSave({...entry,checksum:'old'}),/changed/);
  db.failure=Error('transaction aborted');
  await assert.rejects(state.deleteSave(entry),/aborted/);
  db.failure=null;
  assert.deepEqual(state.saves.read(path),data(2));
  assert.deepEqual(state.saves.read(bak),data(1));
  await state.deleteSave(entry);
  const kept=data(part==='latest'?1:2);
  assert.deepEqual(state.saves.read(path),kept);
  assert.deepEqual(read(0,100),data(2));
  assert.equal(state.saves.stat(bak),undefined);
  assert.equal(state.saves.stats().used,kept.length);
  assert.deepEqual((await restoreSaves(db,context)).saves.read(path),kept);
  assert.equal(state.saves.rotate(path,bak),0);
  await write(state,data(3));
  assert.deepEqual((await restoreSaves(db,context)).saves.read(bak),kept);
  for (const part of ['previous','latest'])
    await state.deleteSave({key,part,checksum:db.rows[0][part].checksum});
  assert.equal(db.rows.length,0);
  assert.equal(state.saves.stats().used,0);
  await write(state,data(4));
  assert.deepEqual(state.revisions(),[1]);
});

const manual=saveDir+'\\Save 1 - Test - Imperial Prison, Level 1, Playing Time 00.03.13.ess';
function overwriteMenu(state) {
  const guest=new Uint8Array(0x20000),view=new DataView(guest.buffer);
  const {call}=readFiles(guest,state);
  const sp=0x18000,p=65536;
  const put=value=>{guest.set(encode(value+'\0'),p);return p;};
  function select(name=path,caller=0x45c21a) {
    view.setUint32(sp,0x453fcc,true);
    view.setUint32(sp+20,caller,true);
    return call('DeleteFileA',[put(name)],1,{start:sp,end:sp+8});
  }
  const open=(name,mode,thread=1)=>call('CreateFileA',[put(name),0xc0000000,3,0,mode,128,0],thread);
  const close=h=>call('CloseHandle',[h],1,{start:sp,end:sp+8});
  async function save(name,bytes,error) {
    const h=open(name,2).eax;
    assert.deepEqual(close(h),{eax:1});
    const second=open(name,3).eax;
    guest.set(bytes,p+512);
    assert.equal(call('WriteFile',[second,p+512,bytes.length,p+480,0]).eax,1);
    const pending=close(second);
    assert.equal(pending.pending,'io');
    await pending.ready;
    assert.deepEqual(close(second),error?{eax:0,error}:{eax:1});
  }
  return {select,open,close,save};
}

test('manual overwrite keeps the selected ESS until a complete renamed save replaces it',async()=>{
  const db=storage(),state=await restoreSaves(db,context);
  await write(state,data(1));
  const {select,open,close,save}=overwriteMenu(state);
  const pinned=state.saves.reader(path);
  assert.ok(select(path,0x5a0f14).pending);
  assert.equal(select(manual).error,2);
  const h=open(path,3).eax;
  assert.equal(select().error,32);
  assert.equal(close(h).eax,1);
  assert.equal(select(path.toUpperCase()).eax,1);
  assert.equal(open(manual,2,2).error,32);
  assert.deepEqual((await restoreSaves(db,context)).saves.read(path),data(1));
  assert.throws(()=>state.saves.planSlotChange('autosave.ess',0),/progress/);
  await save(manual,data(2));
  assert.deepEqual(pinned(0,100),data(1));
  assert.deepEqual(state.saves.stats(),{used:data(2).length,files:1,writers:0});
  const fresh=await restoreSaves(db,context);
  assert.equal(fresh.saves.stat(path),undefined);
  assert.deepEqual(fresh.saves.read(manual),data(2));
  assert.deepEqual(fresh.revisions(),[2]);
  const good=db.load();
  db.rows[0].latest.bytes[12]^=1;
  assert.deepEqual((await restoreSaves(db,context)).saves.read(manual),data(1));
  db.rows=good;
  assert.equal(select(manual).eax,1);
  await save(manual,data(3));
  assert.deepEqual((await restoreSaves(db,context)).saves.read(manual),data(3));
});

test('failed manual overwrite retains the selected file and its backup for retry',async()=>{
  const db=storage(),state=await restoreSaves(db,context);
  const bak=saveDir+'\\autosave.bak';
  await write(state,data(1));
  state.saves.rotate(path,bak);
  await write(state,data(2));
  const {select,save}=overwriteMenu(state);
  for (const [name,code] of [['QuotaExceededError',112],['SaveConflict',32]]) {
    assert.equal(select().eax,1);
    db.failure=Object.assign(Error(name),{name});
    await save(manual,data(3),code);
    assert.deepEqual(state.saves.read(path),data(2));
    assert.deepEqual(state.saves.read(bak),data(1));
    assert.equal(state.saves.stat(manual),undefined);
    assert.deepEqual((await restoreSaves(db,context)).saves.read(path),data(2));
  }
  db.failure=null;
  assert.equal(select().eax,1);
  await save(manual,data(3));
  assert.equal(state.saves.stat(bak),undefined);
  assert.deepEqual(state.saves.stats(),{used:data(3).length,files:1,writers:0});
});

test('abandoned menu overwrites cannot claim the next manual save',async()=>{
  const db=storage(),state=await restoreSaves(db,context);
  await write(state,data(1));
  const {select,open,close,save}=overwriteMenu(state);
  assert.equal(select().eax,1);
  const h=open(manual,2).eax;
  assert.equal(close(h).eax,1);
  state.saves.endFrame();
  assert.equal(state.saves.stat(manual),undefined);
  await save(manual,data(2));
  assert.deepEqual(state.saves.read(path),data(1));
  assert.deepEqual(state.saves.read(manual),data(2));
  assert.equal(select().eax,1);
  assert.equal(open(manual,2).error,32);
  state.saves.endFrame();
  assert.deepEqual(state.saves.read(path),data(1));
  const fresh=await restoreSaves(db,context);
  assert.deepEqual(fresh.saves.read(path),data(1));
  assert.deepEqual(fresh.saves.read(manual),data(2));
});
