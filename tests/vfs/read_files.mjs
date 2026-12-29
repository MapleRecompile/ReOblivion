import {test} from 'node:test';
import assert from 'node:assert/strict';
import {mountReadOnly} from '../../web/vfs/readonly.mjs';
import {readFiles,rendererPath} from '../../web/vfs/read_files.mjs';

test('a split BSA read retries atomically after a short second range',async()=>{
  const guest=new Uint8Array(512*1024), view=new DataView(guest.buffer);
  const path=65536, count=66000, out=70000, size=256*1024;
  const log=[];
  let fault=true;
  const source={files:[{path:'Data/Test.bsa',bytes:size}],async readAt(name,start,n) {
    log.push([name,start,n]);
    return new Uint8Array(n-(fault && start?1:0)).fill(start?2:1);
  }};
  const mount=mountReadOnly([{id:'game',source}],1);
  const {call,stats}=readFiles(guest,{mount});
  function open(name) {
    guest.set(Buffer.from(name+'\0'),path);
    return call('CreateFileA',[path,0x80000000,3,0,3,128,0]);
  }
  assert.ok(open('../Data/test.bsa').pending);
  assert.equal(open('Data/missing.bsa').error,2);
  const h=open('DATA\\test.BSA').eax;
  const args=[h,out,size,count,0];
  assert.throws(()=>call('ReadFile',[h,out,size,out,0]),/overlapping/);
  assert.throws(()=>call('ReadFile',args,1,{start:out,end:out+4}),/invalid/);
  const failed=call('ReadFile',args,1);
  assert.equal(failed.pending,'io');
  assert.equal(call('ReadFile',args,1).ready,failed.ready);
  assert.equal(call('ReadFile',args,2).pending,'file busy');
  assert.equal(call('SetFilePointer',[h,0,0,0]).pending,'file busy');
  await assert.rejects(failed.ready,/short read/);
  assert.equal(stats().read,0);
  fault=false;
  await call('ReadFile',args,1).ready;
  assert.equal(call('ReadFile',[h,out+1,size,count,0],1).pending,'file busy');
  assert.equal(guest[out],0);
  assert.equal(view.getUint32(count,true),0);
  assert.equal(call('ReadFile',args,1).eax,1);
  assert.equal(view.getUint32(count,true),size);
  assert.equal(guest[out],1);
  assert.equal(guest[out+size-1],2);
  assert.deepEqual(log,[0,1,0,1].map(i=>['Data/Test.bsa',i*131072,131072]));
  assert.equal(call('ReadFile',args,1).eax,1);
  assert.equal(view.getUint32(count,true),0);
  assert.equal(call('CloseHandle',[h]).eax,1);
  assert.deepEqual(stats(),{opens:1,read:size,handles:0});
});

test('voice directory reads stay sequential and each range is bounded',async()=>{
  const size=0x18c000, out=70000, count=66000, guest=new Uint8Array(out+size);
  let pos=0,active=0;
  const source={files:[{path:'Data/Voice.bsa',bytes:size}],
    async readAt(name,start,n) {
      assert.equal(start,pos);
      assert.ok(n<=128*1024);
      assert.equal(active++,0);
      await Promise.resolve();
      pos+=n;
      active--;
      return new Uint8Array(n).fill(0xab);
    }};
  const mount=mountReadOnly([{id:'game',source}],1);
  const {call}=readFiles(guest,{mount});
  guest.set(Buffer.from('Data/voice.bsa\0'),65536);
  const h=call('CreateFileA',[65536,0x80000000,3,0,3,128,0]).eax;
  const args=[h,out,size,count,0];
  await call('ReadFile',args).ready;
  assert.equal(pos,size);
  assert.equal(guest[out],0);
  assert.equal(call('ReadFile',args).eax,1);
  assert.equal(new DataView(guest.buffer).getUint32(count,true),size);
  assert.ok(guest.subarray(out).every(n=>n===0xab));
});

test('renderer log is bounded, isolated, truncatable and private to the guest process',()=>{
  const guest=new Uint8Array(0x40000),path=0x10000,src=0x11000,count=0x10500;
  const vfs=readFiles(guest),{call}=vfs;
  const open=name=>{
    guest.set(Buffer.from(name+'\0'),path);
    return call('CreateFileA',[path,0x40000000,3,0,2,128,0]);
  };
  assert.ok(open('RendererInfo.txt').pending);
  assert.ok(open(rendererPath+'.bak').pending);
  const {eax:h,error}=open(rendererPath);
  assert.equal(error,0);
  guest.set([1,2,3],src);
  assert.equal(call('WriteFile',[h,src,3,count,0]).eax,1);
  assert.equal(new DataView(guest.buffer).getUint32(count,true),3);
  guest[src]=4;
  assert.equal(call('ReadFile',[h,src,1,count,0]).error,5);
  assert.equal(call('SetFilePointer',[h,1,0,0]).eax,1);
  assert.equal(call('WriteFile',[h,src,1,count,0]).eax,1);
  assert.equal(call('WriteFile',[h,src,65536,count,0]).error,112);
  assert.throws(()=>call('WriteFile',[h,src,1,src,0]),/overlapping/);
  assert.equal(vfs.rendererInfo(),undefined);
  assert.equal(call('CloseHandle',[h]).eax,1);
  assert.equal(call('WriteFile',[h,src,1,count,0]).error,6);
  assert.deepEqual([...vfs.rendererInfo()],[1,4,3]);
  vfs.rendererInfo().fill(42);
  assert.equal(vfs.rendererInfo()[1],4);
  assert.equal(readFiles(guest).rendererInfo(),undefined);
  const again=open(rendererPath.toLowerCase());
  assert.equal(again.error,183);
  call('CloseHandle',[again.eax]);
  assert.equal(vfs.rendererInfo().length,0);
});

test('numbered shader packages are read-only, lazy and scoped to the mounted Shaders directory',async()=>{
  const guest=new Uint8Array(0x20000),path=65536;
  const name='Data/Shaders/shaderpackage002.sdp',log=[];
  const source={files:[{path:name,bytes:13}],async readAt(...args) {
    log.push(args);
    return new Uint8Array(args[2]).fill(23);
  }};
  const api=readFiles(guest,{mount:mountReadOnly([{id:'base',source}],1)});
  function open(s,mode=0x80000000) {
    guest.set(Buffer.from(s+'\0'),path);
    return api.call('CreateFileA',[path,mode,3,0,3,128,0],3);
  }
  for (const p of ['Data/Shaders/x.sdp','Data/shaderpackage002.sdp','Data/Shaders/../shaderpackage002.sdp'])
    assert.ok(open(p).pending);
  assert.ok(open(name,0x40000000).pending);
  assert.equal(open(name.replace('002','003')).error,2);
  const h=open('DATA\\shaders\\ShaderPackage002.SDP').eax;
  assert.deepEqual(log,[]);
  const read=()=>api.call('ReadFile',[h,70000,4096,68000,0],3);
  await read().ready;
  assert.equal(read().eax,1);
  assert.deepEqual(log,[[name,0,13]]);
  assert.equal(new DataView(guest.buffer).getUint32(68000,true),13);
  assert.equal(guest[70012],23);
  assert.equal(guest[70013],0);
});

test('only virtual menu XML can open as read-only loose menu data',async()=>{
  const guest=new Uint8Array(0x20000),path=65536,count=66000,out=70000;
  const menu='Data/Menus/Options/Main_Menu.xml';
  const bytes=Buffer.from('<menu/>');
  const requests=[];
  const source={
    files:[menu,'Data/Menus/Other.xml/b.bin','Data/Menus/Options/Main_Menu.bin',
      'Data/Textures/Options/Main_Menu.xml'].map(path=>({path,bytes:bytes.length})),
    async readAt(name,start,size) {
      requests.push([name,start,size]);
      return bytes.slice(start,start+size);
    }
  };
  const mount=mountReadOnly([{id:'game',source}],5);
  const {call,stats}=readFiles(guest,{mount});
  function open(name,access=0x80000000,creation=3) {
    guest.set(Buffer.from(name+'\0'),path);
    return call('CreateFileA',[path,access,3,0,creation,128,0]);
  }
  for (const unsafe of ['../'+menu,'C:/'+menu,'/'+menu,'Data/Menus/../x.xml','Data/Menus/./x.xml',
    'Data/Menus/Options//x.xml','Data/Menus/con.xml','Data/Menus/x:alt.xml','Data/Menus/é.xml',
    'Data/Textures/Options/Main_Menu.xml','Data/Menus/Options/Main_Menu.bin',menu+'.bak',
    'Data/Menus2/main.xml','Data/Options/Main_Menu.xml'])
    assert.equal(open(unsafe).pending,'unmounted file',unsafe);
  for (const access of [0,0x40000000,0xc0000000])
    assert.equal(open(menu,access).pending,'unsupported file mode');
  assert.equal(open(menu,0x80000000,2).pending,'unsupported file mode');
  assert.equal(open('Data/Menus/Other.xml').error,2);
  assert.equal(open('Data/Menus/missing.xml').error,2);
  const {eax:h}=open('DATA\\menus\\options\\main_menu.XML');
  assert.equal(call('GetFileSize',[h,0]).eax,bytes.length);
  assert.equal(call('WriteFile',[h,out,1,count,0]).error,5);
  assert.deepEqual(requests,[]);
  const args=[h,out,100,count,0];
  await call('ReadFile',args).ready;
  assert.equal(call('ReadFile',args).eax,1);
  assert.equal(new DataView(guest.buffer).getUint32(count,true),bytes.length);
  assert.deepEqual(Buffer.from(guest.subarray(out,out+bytes.length)),bytes);
  assert.deepEqual(requests,[[menu,0,bytes.length]]);
  assert.equal(call('CloseHandle',[h]).eax,1);
  assert.deepEqual(stats(),{opens:1,read:bytes.length,handles:0});
});

test('mounted DDS textures use the same read-only path checks as XML',async()=>{
  const guest=new Uint8Array(0x20000),path=65536,count=66000,out=70000;
  const texture='Data/Textures/Menus/Loading/Blocks.dds';
  const source={files:[{path:texture,bytes:8}],async readAt(name,pos,size) {
    assert.equal(name,texture);
    assert.equal(pos,0);
    return new Uint8Array(size).fill(42);
  }};
  const mount=mountReadOnly([{id:'game',source}],1);
  const {call}=readFiles(guest,{mount});
  function open(name,access=0x80000000,creation=3) {
    guest.set(Buffer.from(name+'\0'),path);
    return call('CreateFileA',[path,access,3,0,creation,128,0]);
  }
  for (const path of ['../'+texture,'Data/Textures/../a.dds','Data/Textures//a.dds',
    'Data/Textures/CON.dds','Data/Textures/é.dds','Data/Menus/a.dds','Data/Textures/a.xml',
    'Data/Textures/a.dds.bak','Data/Textures/a.dds:stream','Data/Textures/a.dds/b'])
    assert.equal(open(path).pending,'unmounted file',path);
  assert.equal(open(texture,0xc0000000).pending,'unsupported file mode');
  assert.equal(open(texture,0x80000000,2).pending,'unsupported file mode');
  assert.equal(open('Data/Textures/absent.dds').error,2);
  const {eax:h}=open(texture.replaceAll('/','\\').toUpperCase());
  assert.equal(call('WriteFile',[h,out,1,count,0]).error,5);
  const args=[h,out,16,count,0];
  await call('ReadFile',args).ready;
  assert.equal(call('ReadFile',args).eax,1);
  assert.equal(new DataView(guest.buffer).getUint32(count,true),8);
  assert.ok(guest.subarray(out,out+8).every(n=>n===42));
  assert.equal(call('CloseHandle',[h]).eax,1);
});

test('resident guest reads skip only a fresh call and preserve the owner of an outstanding retry',async()=>{
  const guest=new Uint8Array(256*1024),view=new DataView(guest.buffer);
  const path=65536,count=66000,out=70000;
  let cache=false,probes=0;
  const source={files:[{path:'Data/Test.bsa',bytes:20}],
    readAt(name,pos,n){return new Uint8Array(n).fill(4);},
    readCachedAt(name,pos,n){
      probes++;
      assert.equal(name,'Data/Test.bsa');
      if (cache) return new Uint8Array(n).fill(pos);
    }};
  const mount=mountReadOnly([{id:'base',source}],1);
  const {call,stats}=readFiles(guest,{mount,cachedReads:true});
  guest.set(Buffer.from('DATA/test.bsa'),path);
  const h=call('CreateFileA',[path,0x80000000,3,0,3,128,0]).eax;
  const args=[h,out,12,count,0];
  const io=call('ReadFile',args,1);
  cache=true;
  await io.ready;
  assert.equal(guest[out],0);
  assert.equal(view.getUint32(count,true),0);
  assert.equal(call('ReadFile',args,2).pending,'file busy');
  assert.equal(call('ReadFile',args,1).eax,1);
  assert.equal(guest[out],4);
  assert.equal(probes,1);
  assert.throws(()=>call('ReadFile',[h,out,12,out,0],2),/overlap/);
  assert.equal(probes,1);
  assert.equal(call('ReadFile',args,2).eax,1);
  assert.equal(probes,2);
  assert.equal(view.getUint32(count,true),8);
  assert.equal(guest[out],12);
  assert.equal(guest[out+8],4);
  assert.equal(stats().read,20);
  assert.equal(call('ReadFile',args,2).eax,1);
  assert.equal(view.getUint32(count,true),0);
  assert.equal(probes,2);
});

test('a resident read cannot bypass an overlay or return a short range',()=>{
  const path='Data/Meshes/file.nif';
  const layer=(id,readCachedAt)=>({id,source:{files:[{path,bytes:20}],readAt(){},readCachedAt}});
  const base=layer('base',assert.fail);
  const overlay=mountReadOnly([base,layer('mod',undefined)],2);
  const h=overlay.open(path);
  assert.equal(overlay.readCachedAt(h,0,8),undefined);
  assert.throws(()=>overlay.readCachedAt(h,-1,8),/invalid read/);
  overlay.close(h);
  assert.throws(()=>overlay.readCachedAt(h,0,8),/closed handle/);
  for (const invalid of [new Uint8Array(7),Promise.resolve(new Uint8Array(8))]) {
    const mount=mountReadOnly([layer('mod',()=>invalid)],3);
    assert.throws(()=>mount.readCachedAt(mount.open(path),0,8),/invalid cached/);
  }
});

test('only a base sound window can extend a range, and failed windows never publish partial bytes',async()=>{
  const page=65536, size=7*page+13, out=70000, count=66000;
  const path='Data/Oblivion - Sounds.bsa';
  for (const [id,soundWindow] of [['base',true],['base',false],['overlay',true]]) {
    const guest=new Uint8Array(out+size), view=new DataView(guest.buffer);
    let fault=true;
    const ranges=[];
    const source={files:[{path,bytes:size+1}],async readAt(name,start,n) {
      ranges.push([start,n]);
      return new Uint8Array(n-(fault && ranges.length===2?1:0)).fill(ranges.length);
    }};
    const mount=mountReadOnly([{id,source}],1);
    const {call,stats}=readFiles(guest,{mount,soundWindow});
    guest.set(Buffer.from(path.toUpperCase()+'\0'),65536);
    const h=call('CreateFileA',[65536,0x80000000,3,0,3,128,0]).eax;
    assert.equal(call('SetFilePointer',[h,1,0,0]).eax,1);
    const read=()=>call('ReadFile',[h,out,size+1,count,0]);
    // Clip at EOF before validating the destination and assigning windows.
    const failed=read();
    assert.equal(ranges.length,1);
    assert.equal(read().ready,failed.ready);
    await assert.rejects(failed.ready,/short read/);
    const expected=soundWindow && id==='base'?
      [[1,3*page-1],[3*page,3*page],[6*page,page+14]]:
      [[1,2*page],[1+2*page,2*page],[1+4*page,2*page],[1+6*page,page+13]];
    assert.deepEqual(ranges,expected.slice(0,2));
    assert.equal(stats().read,0);
    assert.equal(view.getUint32(count,true),0);
    assert.equal(guest[out],0);
    fault=false;
    ranges.length=0;
    await read().ready;
    assert.deepEqual(ranges,expected);
    assert.equal(guest[out],0);
    assert.equal(read().eax,1);
    assert.equal(view.getUint32(count,true),size);
    for (const [i,[pos,n]] of expected.entries())
      assert.ok(guest.subarray(out+pos-1,out+pos-1+n).every(v=>v===i+1));
    assert.equal(read().eax,1);
    assert.equal(view.getUint32(count,true),0);
  }
});
