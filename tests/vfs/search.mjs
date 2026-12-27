import {test} from 'node:test';
import assert from 'node:assert/strict';
import {fileSearch,fatMillis} from '../../web/vfs/search.mjs';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';

function fixture() {
  const source={files:[
    {path:'Data/Alpha.bsa',bytes:4294967301,fatTime:0x343d7eb4},
    {path:'Data/Bravo.bsa',bytes:20},
    {path:'Data/Extra.esp',bytes:10},
    {path:'Data/Sub/foo.txt',bytes:20}
  ],readAt(){ throw Error('metadata only'); }};
  const mount=mountReadOnly([{id:'game',source}],4);
  const guest=new Uint8Array(0x20000).fill(0x55), dest=0x11001;
  const pluginPlan={ordered:[{key:'extra.esp',modifiedMs:Date.UTC(2006,0,1)}]};
  const service=fileSearch(guest,{mount,pluginPlan});
  function search(name) {
    guest.set(Buffer.from(name+'\0'),65536);
    return service.call('FindFirstFileA',[65536,dest]);
  }
  const record=new DataView(guest.buffer,dest,320);
  const leaf=()=>Buffer.from(guest.subarray(dest+44,guest.indexOf(0,dest+44))).toString();
  return {guest,dest,record,leaf,search,...service};
}
test('file search records, snapshot cursors, guarded output and end of list',()=>{
  const {guest,dest,record,leaf,search,call,count}=fixture();
  const h=search('C:\\Games\\Oblivion\\Data\\*.BSA').eax;
  assert.equal(leaf(),'Alpha.bsa');
  assert.equal(record.getUint32(0,true),32);
  assert.equal(record.getUint32(28,true),1);
  assert.equal(record.getUint32(32,true),5);
  assert.equal(record.getBigUint64(20,true),116444736000000000n+BigInt(Date.UTC(2006,0,29,15,53,40))*10000n);
  assert.equal(guest[dest-1],0x55);
  assert.equal(guest[dest+320],0x55);
  assert.throws(()=>call('FindNextFileA',[h,dest],1,{start:dest+300,end:dest+330}),RangeError);
  assert.equal(call('FindNextFileA',[h,dest]).eax,1);
  assert.equal(leaf(),'Bravo.bsa');
  assert.equal(call('FindNextFileA',[h,dest]).error,18);
  assert.equal(call('FindClose',[h]).eax,1);
  assert.equal(call('FindClose',[h]).error,6);
  assert.equal(count(),0);
});
test('virtual timestamps and mounted directory scope',()=>{
  const {record,leaf,search}=fixture();
  assert.equal(search('./Data/*.esp').error,undefined);
  assert.equal(leaf(),'Extra.esp');
  assert.equal(record.getBigUint64(20,true),116444736000000000n+BigInt(Date.UTC(2006,0,1))*10000n);
  assert.equal(search('Data/Sub').error,undefined);
  assert.equal(record.getUint32(0,true),16);
  assert.equal(search('Data/no.bsa').error,2);
  assert.equal(search('Data/missing/*').error,3);
  assert.equal(search('Data/../*').error,123);
  assert.ok(search('C:/Windows/*').pending);
  for (const bad of [-1,0,0x343d7ebf,0x345f0000]) assert.throws(()=>fatMillis(bad),RangeError);
});

test('bare master probes stay in the virtual working directory',()=>{
  const {search,count,leaf,record,call}=fixture();
  for (const prefix of ['', '.\\', 'C:\\Games\\Oblivion\\'])
    assert.deepEqual(search(prefix+'Extra.esp'),{eax:0xffffffff,error:2});
  assert.ok(search('\\Extra.esp').pending);
  assert.ok(search('..\\Extra.esp').pending);
  assert.equal(search('x'.repeat(256)).error,206);
  assert.equal(count(),0);
  const dir=search('Data').eax;
  assert.equal(record.getUint32(0,true),16);
  assert.equal(call('FindClose',[dir]).eax,1);
  const plugin=search('Data\\Extra.esp').eax;
  assert.equal(leaf(),'Extra.esp');
  assert.equal(call('FindClose',[plugin]).eax,1);
});

test('fresh player save search is empty and restricted to the virtual profile',()=>{
  const {search,count,guest,dest}=fixture();
  const root='C:/Documents and Settings/Player/My Documents/My Games/Oblivion/Saves/';
  for (const name of [root+'*.ess',root.toUpperCase().replaceAll('/','\\')+'*.ESS'])
    assert.deepEqual(search(name),{eax:0xffffffff,error:2});
  for (const name of [root+'*.esp',root+'../*.ess','Saves/*.ess',root.replace('Player','Other')+'*.ess'])
    assert.ok(search(name).pending);
  assert.ok(guest.subarray(dest,dest+320).every(b=>b===0x55));
  assert.equal(count(),0);
});

test('extended attributes match the find record without reading contents or allocating handles',()=>{
  const {guest,call,words,dest,search,count}=fixture();
  const api='GetFileAttributesExA',out=dest+512;
  assert.equal(words(api),3);
  function stat(path,level=0,ptr=out,frame) {
    guest.set(Buffer.from(path+'\0'),65536);
    return call(api,[65536,level,ptr],1,frame);
  }
  for (const path of ['Data/Alpha.bsa','Data/Extra.esp','Data/Sub']) {
    const h=search(path).eax;
    assert.equal(call('FindClose',[h]).eax,1);
    assert.deepEqual(stat('C:\\Games\\Oblivion\\'+path.toUpperCase()),{eax:1});
    assert.deepEqual(guest.slice(out,out+36),guest.slice(dest,dest+36));
    assert.equal(guest[out-1],0x55);
    assert.equal(guest[out+36],0x55);
  }
  const before=guest.slice(out,out+36);
  assert.deepEqual(stat('Data/no.esp'),{eax:0,error:2});
  assert.deepEqual(stat('Meshes/Characters/Imperial/HeadHuman.egm'),{eax:0,error:3});
  assert.deepEqual(stat('Data/Alpha.bsa',1),{eax:0,error:87});
  for (const path of ['Data/*.esp','../Data/Alpha.bsa','Z:/Data/Alpha.bsa','Data//file'])
    assert.deepEqual(stat(path),{eax:0,error:123});
  assert.throws(()=>stat('Data/Alpha.bsa',0,guest.length-35),RangeError);
  assert.throws(()=>stat('Data/Alpha.bsa',0,out,{start:out+35,end:out+52}),RangeError);
  assert.deepEqual(guest.slice(out,out+36),before);
  assert.equal(count(),0);
});

test('death menu XBoxSaves probe reports a missing directory without touching the ESS profile',()=>{
  const {search,guest,dest,count}=fixture();
  for (const name of ['XBoxSaves\\*.*','./xboxsaves/*.*','C:\\Games\\Oblivion\\XBOXSAVES\\*.*'])
    assert.deepEqual(search(name),{eax:0xffffffff,error:3});
  for (const name of ['../XBoxSaves/*.*','XBoxSaves/../*.*','C:/XBoxSaves/*.*','XBoxSaves/*.ess'])
    assert.ok(search(name).pending);
  assert.equal(count(),0);
  assert.ok(guest.subarray(dest,dest+320).every(b=>b===0x55));
});
