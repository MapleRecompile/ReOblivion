import test from 'node:test';
import assert from 'node:assert/strict';
import {processInfo,GAME_DIR} from '../../web/host/process.mjs';
import {virtualMemory} from '../../web/host/virtual.mjs';

function create() {
  const guest=new Uint8Array(0x70000);
  const layout={regions:{
    virtualAlloc:{startVA:0x30000,endVA:0x70000},
    heap:{startVA:0x20000,endVA:0x30000},
    'Oblivion.exe':{startVA:0x10000,endVA:0x20000}
  }};
  const virtual=virtualMemory(guest,layout);
  const process=processInfo(guest,virtual,layout);
  const call=(name,...args)=>process.call(name,args,1,{start:0x28000,end:0x28010});
  return {guest,virtual,call};
}
test('GUI startup has no redirected handles and validates output before changing guest bytes',()=>{
  const {guest,call}=create();
  guest.fill(0xaa);
  for (const p of [0,0x1fff0,0x27fff,0x28008,0x32000,0xfffffff0])
    assert.throws(()=>call('GetStartupInfoA',p),RangeError);
  assert.ok(guest.every(b=>b===0xaa));
  call('GetStartupInfoA',0x20000);
  assert.equal(guest[0x20000],68);
  assert.ok(guest.subarray(0x20001,0x20044).every(b=>b===0));
  assert.equal(guest[0x20044],0xaa);
  for (const k of [-10,-11,-12]) assert.equal(call('GetStdHandle',k>>>0).eax,0);
  assert.equal(call('GetFileType',0).error,6);
  assert.ok(call('GetFileType',10).pending);
  assert.equal(call('SetHandleCount',32).eax,32);
});
test('command and XP module path share a stable image name, short output has no NUL',()=>{
  const {guest,call}=create();
  const path=GAME_DIR+'\\Oblivion.exe', ptr=call('GetCommandLineA').eax;
  const read=(p,n)=>new TextDecoder().decode(guest.slice(p,p+n));
  assert.equal(read(ptr,path.length+1),path+'\0');
  assert.equal(call('GetCommandLineA').eax,ptr);
  guest.fill(0xaa,0x20000,0x20100);
  assert.deepEqual(call('GetModuleFileNameA',0,0x20000,8),{eax:8,error:0});
  assert.equal(read(0x20000,8),path.slice(0,8));
  assert.equal(guest[0x20008],0xaa);
  assert.equal(call('GetModuleFileNameA',0x10000,0x20000,260).eax,path.length);
  assert.equal(read(0x20000,path.length+1),path+'\0');
  assert.ok(call('GetModuleFileNameA',7,0x20000,260).pending);
  assert.equal(call('GetCurrentDirectoryA',0,0).eax,GAME_DIR.length+1);
  assert.equal(call('GetCurrentDirectoryA',256,0x20000).eax,GAME_DIR.length);
  assert.equal(read(0x20000,GAME_DIR.length+1),GAME_DIR+'\0');
});
test('ANSI and UTF-16 environment copies are paired with their owning API',()=>{
  const {guest,virtual,call}=create();
  const a=call('GetEnvironmentStrings').eax, w=call('GetEnvironmentStringsW').eax;
  assert.ok(w && a && w!==a);
  const read=(p,enc)=>new TextDecoder(enc).decode(guest.slice(p,p+1024)).split('\0\0')[0];
  const text=read(a,'utf-8');
  assert.equal(read(w,'utf-16le'),text);
  assert.ok(text.includes('USERPROFILE=C:\\Documents and Settings\\Player'));
  assert.equal(call('FreeEnvironmentStringsA',w).error,87);
  assert.equal(call('FreeEnvironmentStringsW',w).eax,1);
  assert.equal(call('FreeEnvironmentStringsW',w).error,87);
  assert.equal(call('FreeEnvironmentStringsA',a).eax,1);
  assert.equal(virtual.stats().reserved,0);
});
test('top-level exception filter is process-wide and returns the previous handler',()=>{
  const {call}=create();
  const set=p=>call('SetUnhandledExceptionFilter',p);
  assert.equal(set(0x10100).eax,0);
  assert.ok(set(0x29000).pending);
  assert.equal(set(0x10104).eax,0x10100);
  assert.equal(set(0).eax,0x10104);
  assert.equal(set(0).eax,0);
});
test('memory status counts heap use, commit and reservation separately',()=>{
  const guest=new Uint8Array(0x70000);
  const layout={regions:{
    virtualAlloc:{startVA:0x30000,endVA:0x70000},
    heap:{startVA:0x20000,endVA:0x30000},
    'Oblivion.exe':{startVA:0x10000,endVA:0x20000}
  }};
  const vm=virtualMemory(guest,layout);
  const info=processInfo(guest,vm,layout,{stats:()=>({used:512})});
  const base=vm.call('VirtualAlloc',[0,0x10000,0x2000,4]).eax;
  vm.call('VirtualAlloc',[base,0x1000,0x1000,4]);
  info.call('GlobalMemoryStatus',[0x20000]);
  const a=new Uint32Array(guest.buffer,0x20000,8);
  assert.equal(a[0],32);
  assert.equal(a[2],guest.length);
  assert.equal(a[3],0x50000-512-4096);
  assert.equal(a[7],0x50000-512-65536);
});
test('32-bit guest system information is independent of the physical host',()=>{
  const {guest,call}=create();
  call('GetSystemInfo',0x20000);
  assert.deepEqual([...new Uint32Array(guest.buffer,0x20000,9)],
    [0,4096,65536,guest.length-1,1,1,586,65536,0x0a000006]);
  assert.throws(()=>call('GetSystemInfo',0x27ff8),RangeError);
});

test('GetFullPathNameA resolves relative archive lookups without probing the host',()=>{
  const {call,guest}=create(), view=new DataView(guest.buffer);
  const src=0x10000,dst=0x10120,leaf=0x10300;
  const input=s=>guest.set(Buffer.from(s+'\0'),src);
  const text=p=>String.fromCharCode(...guest.subarray(p,guest.indexOf(0,p)));
  input('Data/FaceGen/../FaceGen/si.ctl');
  const expected=GAME_DIR+'\\Data\\FaceGen\\si.ctl';
  const path=(n=260,out=dst,end=leaf)=>call('GetFullPathNameA',src,n,out,end);
  guest.fill(0xcd,dst,leaf+4);
  assert.equal(path(0,0,0).eax,expected.length+1);
  assert.equal(path(expected.length).eax,expected.length+1);
  assert.equal(guest[dst],0xcd);
  assert.throws(()=>path(260,dst,0x28008),RangeError);
  assert.throws(()=>path(260,dst,dst+4),/overlap/);
  assert.equal(guest[dst],0xcd);
  assert.equal(path().eax,expected.length);
  assert.equal(text(dst),expected);
  assert.equal(text(view.getUint32(leaf,true)),'si.ctl');
  input('C:/a/../');
  assert.equal(path().eax,3);
  assert.equal(text(dst),'C:\\');
  assert.equal(view.getUint32(leaf,true),0);
  input('\\\\remote\\x');
  assert.ok(path().pending);
});
