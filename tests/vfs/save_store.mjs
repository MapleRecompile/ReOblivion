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
    replace(row) {
      if (this.failure) throw this.failure;
      this.rows=[structuredClone(row)];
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
