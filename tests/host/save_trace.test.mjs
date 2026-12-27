import assert from 'node:assert/strict';
import {test} from 'node:test';
import {saveTrace} from '../../tools/save_trace.mjs';
import {saveDir} from '../../web/vfs/profile.mjs';

test('save trace measures accepted bytes and seeks without recording guest names or payload',()=>{
  const guest=new Uint8Array(100000),v=new DataView(guest.buffer),build={sceneSwaps:87};
  const trace=saveTrace(build,guest,p=>v.getUint32(p,true));
  const sp=66000,name=67000,buf=68000,count=69000,h=0x62000000;
  function observe(op,result,args,handled=true) {
    args.forEach((x,i)=>v.setUint32(sp+4+i*4,x,true));
    trace({symbol:'kernel32.dll!'+op,eax:result,esp:sp,handled});
  }
  const text=(p,str)=>guest.set(new TextEncoder().encode(str+'\0'),p);
  text(name,'other.ess');
  observe('CreateFileA',h,[name,0x40000000,3,0,2]);
  observe('CloseHandle',1,[h]);
  assert.equal(build.saveOpens,undefined);
  text(name,saveDir+'\\private.ess');
  observe('CreateFileA',h,[name,0xc0000000,3,0,3]);
  text(buf,'TES4SAVEGAME-secret');
  v.setUint32(count,12,true);
  const write=[h,buf,20,count,0];
  observe('WriteFile',1,write,false);
  observe('WriteFile',1,write);
  observe('SetFilePointer',3,[h,3,0,0]);
  observe('WriteFile',0,write);
  observe('ReadFile',1,write);
  observe('CloseHandle',1,[h]);
  observe('WriteFile',1,write);
  assert.equal(build.saveOpens.length,1);
  assert.deepEqual(build.saveIO.events.map(e=>e.at),[0,12,3,3,15]);
  assert.equal(build.saveIO.events[0].tes4Signature,true);
  assert.equal(build.saveIO.events[2].bytes,0);
  assert.deepEqual([build.saveIO.writes,build.saveIO.accepted],[2,12]);
  assert.equal(build.saveOpens[0].quick,false);
  text(name,saveDir+'\\QuickSave.ESS');
  observe('CreateFileA',h,[name,0x80000000,3,0,3]);
  observe('ReadFile',1,write);
  observe('CloseHandle',1,[h]);
  assert.equal(build.saveOpens[1].quick,true);
  assert.deepEqual(build.saveIO.events.slice(-3).map(e=>e.quick),[false,true,true]);
  text(name,saveDir+'\\AutoSave.ESS');
  observe('CreateFileA',h,[name,0x80000000,3,0,3]);
  assert.deepEqual(build.saveOpens.map(o=>o.auto),[false,false,true]);
  assert.doesNotMatch(JSON.stringify(build),/private|secret|TES4SAVEGAME|quicksave|autosave/i);
});

test('save trace ignores unrelated imports without touching their stack frames',()=>{
  const guest=new Uint8Array(100000),v=new DataView(guest.buffer);
  const trace=saveTrace({},guest,p=>v.getUint32(p,true));
  const sp=66000,name=67000;
  v.setUint32(sp+4,name,true);
  guest.set(new TextEncoder().encode(saveDir+'\\autosave.ess\0'),name);
  const other={symbol:'kernel32.dll!GetLastError',handled:true,esp:guest.length-4};
  trace(other);
  trace({...other,symbol:'kernel32.dll!ReadFile'});
  trace({symbol:'kernel32.dll!CreateFileA',handled:true,esp:sp,eax:0x62000000});
  for (let i=0;i<1000;i++) trace(other);
  assert.throws(()=>trace({...other,symbol:'kernel32.dll!ReadFile'}),RangeError);
});

test('the quick slot must rotate to its own backup',()=>{
  const guest=new Uint8Array(100000),v=new DataView(guest.buffer),build={sceneSwaps:1982};
  const trace=saveTrace(build,guest,p=>v.getUint32(p,true));
  const esp=66000;
  for (const dest of ['Quicksave.bak','autosave.bak']) {
    for (const [i,leaf] of ['QuickSave.ESS',dest].entries()) {
      const p=67000+i*512;
      guest.set(new TextEncoder().encode(saveDir+'\\'+leaf+'\0'),p);
      v.setUint32(esp+4*(i+1),p,true);
    }
    trace({symbol:'kernel32.dll!MoveFileA',handled:true,esp,eax:1});
  }
  assert.deepEqual(build.saveRotation.map(r=>[r.auto,r.quick,r.backup]),[[false,true,true],[false,true,false]]);
});
