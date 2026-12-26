import {test} from 'node:test';
import assert from 'node:assert/strict';
import {profileServices,documents,userIni} from '../../web/vfs/profile.mjs';
import {guestLogs} from '../../web/vfs/logs.mjs';

function fixture(options) {
  const guest=new Uint8Array(0x20000);
  const [kernel,shell]=profileServices(guest,options);
  function put(index,text) {
    const ptr=0x10000+index*512;
    guest.set(new TextEncoder().encode(text+'\0'),ptr);
    return ptr;
  }
  const dir=path=>kernel.call('CreateDirectoryA',[put(0,path),0]);
  const get=path=>kernel.call('GetPrivateProfileIntA',[put(0,'GENERAL'),
    put(1,'bUseMyGamesDirectory'),1,put(2,path)]);
  return {guest,put,shell,kernel,dir,get};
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
