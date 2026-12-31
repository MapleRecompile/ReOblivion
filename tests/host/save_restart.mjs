import {openSaveStore} from '../../web/vfs/save_store.mjs';
import {readFiles} from '../../web/vfs/read_files.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';

export async function check() {
  const path=saveDir+'\\autosave.ess';
  const guest=new Uint8Array(0x22000),encode=s=>new TextEncoder().encode(s);
  const p=0x10000,buf=p+512,count=p+480;
  guest.set(encode(path+'\0'),p);
  const sample=encode('TES4SAVEGAME-synthetic-123456789');
  const open=()=>openSaveStore('test','test-install:plugins-v1');
  const a=await open(),b=await open();
  function expect(ok,label) {if (!ok) throw Error(label);}
  async function write(profile,destination=path) {
    guest.set(encode(destination+'\0'),p);
    const {call}=readFiles(guest,profile);
    const h=call('CreateFileA',[p,0x40000000,3,0,2,128,0],1).eax;
    guest.set(sample,buf);
    expect(call('WriteFile',[h,buf,sample.length,count,0]).eax,'write');
    const first=call('CloseHandle',[h],1);
    expect(first.pending==='io','pending');
    expect(call('CloseHandle',[h],2).error===32,'other thread');
    await first.ready;
    return call('CloseHandle',[h],1);
  }
  try {
    if (!a.saves.list().length) {
      expect((await write(a)).eax===1,'first write');
      expect((await write(b)).error===32,'stale generation');
      expect(!b.saves.list().length,'conflicting handle published');
      return 'stored';
    }
    expect(a.revisions()[0]===1 && !a.recovered.length,'generation');
    const {call}=readFiles(guest,a);
    const h=call('CreateFileA',[p,0x80000000,3,0,3,128,0]).eax;
    expect(call('ReadFile',[h,buf,sample.length,count,0]).eax &&
      sample.every((v,i)=>guest[buf+i]===v),'readback');
    expect(call('CloseHandle',[h]).eax,'close reader');
    expect((await write(a)).eax===1 && a.revisions()[0]===2,'replacement');
    expect((await write(b)).error===32,'stale replacement');
    // Both tabs see generation 2. A later insert occupies the proposed
    // destination without changing the source generation.
    const other=await open();
    const occupied=saveDir+'\\Save 1 - Occupied.ess',free=saveDir+'\\Save 2 - Free.ess';
    try {
      expect((await write(a,occupied)).eax===1,'reserve destination');
      expect(other.saves.beginOverwrite(path,1)===0,'begin collision');
      expect((await write(other,occupied)).error===32,'destination collision');
      expect(other.saves.stat(path) && !other.saves.stat(occupied),'collision rollback');
      expect(other.saves.beginOverwrite(path,1)===0,'retry overwrite');
      expect((await write(other,free)).eax===1,'rename after collision');
      expect((await write(a)).error===32,'stale source after rename');
      const fresh=await open();
      try {
        expect(!fresh.saves.stat(path) && fresh.saves.stat(occupied) &&
          fresh.saves.stat(free) && fresh.saves.list().length===2,'durable rename');
        expect(fresh.revisions().includes(3),'rename generation');
      } finally {fresh.close();}
    } finally {other.close();}
    return 'restored';
  } finally { a.close();b.close(); }
}
