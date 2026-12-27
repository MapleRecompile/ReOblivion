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
  async function write(profile) {
    const {call}=readFiles(guest,profile);
    const h=call('CreateFileA',[p,0x40000000,3,0,2,128,0]).eax;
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
    return 'restored';
  } finally { a.close();b.close(); }
}
