import { test } from 'node:test';
import assert from 'node:assert/strict';
import { boundModules } from '../../web/host/modules.mjs';

test('named modules are case-insensitive, symbols preserve case and ordinal identity',()=>{
  const bytes=new Uint8Array(0x40000);
  const put=(ptr,s)=>bytes.set(new TextEncoder().encode(s+'\0'),ptr);
  put(0x10000,'FiLe.dll'); put(0x10100,'Test'); put(0x10200,'test'); put(0x10300,'#11');
  const imports=[{dll:'file.dll',name:'Test',stubVA:0x20000},
                 {dll:'file.dll',ordinal:11,stubVA:0x20010}];
  const layout={regions:{imports:{startVA:0x20000,endVA:0x40000}}};
  const api=boundModules(imports,layout,bytes);
  const handle=api.handle(0x10000);
  assert.equal(handle,0x30000);
  assert.equal(api.address(handle,0x10100),0x20000);
  assert.equal(api.address(handle,11),0x20010);
  for (const p of [0x10200,0x10300,12]) assert.equal(api.address(handle,p),undefined);
  assert.equal(api.address(handle+1,11),undefined);
  assert.throws(()=>api.handle(1),/invalid ANSI/);
  bytes.fill(65,0x20000,0x20200);
  assert.throws(()=>api.handle(0x20000),/terminated/);
  assert.throws(()=>boundModules([{...imports[0],stubVA:handle}],layout,bytes),/collision/);
});

test('late exports have separate deterministic stubs with checked bounds and signatures',async()=>{
  const {dynamicImports}=await import('../../web/host/modules.mjs');
  const bytes=new Uint8Array(0x50000);
  const layout={regions:{imports:{startVA:0x20000,endVA:0x50000}}};
  const w={dynamic_base:()=>0x30000};
  const imports=[{dll:'kernel32.dll',name:'Known',stubVA:0x20000}];
  const provider={dynamic:['Known','Extra'],words:()=>1};
  const table=dynamicImports(w,layout,imports,[provider]);
  assert.equal(table.length,2);
  assert.equal(imports.length,1);
  assert.equal(table[1].stubVA,0x30000);
  assert.equal(table[1].stackWords,1);
  const modules=boundModules(table,layout,bytes);
  bytes.set(new TextEncoder().encode('KERNEL32\0Extra\0'),0x10000);
  assert.equal(modules.address(modules.handle(0x10000),0x10009),0x30000);
  assert.throws(()=>dynamicImports(w,layout,table,[]),/collision/);
  assert.throws(()=>dynamicImports(w,layout,imports,[{...provider,words:()=>undefined}]),/signature/);
  assert.equal(dynamicImports({},layout,imports,[provider]),imports);
});

test('late-only modules require an explicit load and release balanced references',async()=>{
  const {dynamicImports}=await import('../../web/host/modules.mjs');
  const guest=new Uint8Array(0x50000);
  const layout={regions:{imports:{startVA:0x20000,endVA:0x50000}}};
  const table=dynamicImports({dynamic_base:()=>0x30000},layout,[],[
    {dll:'d3d9.dll',dynamic:['Direct3DCreate9'],loadRequired:true,words:()=>1}]);
  const api=boundModules(table,layout,guest);
  const p=65536;
  guest.set(Buffer.from('D3D9.DLL\0Direct3DCreate9\0../d3d9.dll\0'),p);
  assert.ok(api.provider.call('LoadLibraryA',[p+25]).pending);
  guest.set(Buffer.from('NVCPL.dll\0other.dll\0'),p+64);
  assert.deepEqual(api.provider.call('LoadLibraryA',[p+64]),{eax:0,error:126});
  assert.equal(api.provider.call('LoadLibraryA',[p+74]).pending,'unmounted library');
  assert.deepEqual(api.references(),{});
  assert.equal(api.handle(p),undefined);
  const h=api.provider.call('LoadLibraryA',[p]).eax;
  assert.equal(api.provider.call('LoadLibraryA',[p]).eax,h);
  assert.equal(api.address(h,p+9),0x30000);
  assert.deepEqual(api.references(),{'d3d9.dll':2});
  assert.equal(api.provider.call('FreeLibrary',[h]).eax,1);
  assert.equal(api.handle(p),h);
  assert.equal(api.provider.call('FreeLibrary',[h]).eax,1);
  assert.equal(api.address(h,p+9),undefined);
  assert.equal(api.provider.call('FreeLibrary',[h]).error,6);
});

test('import inventory uses real startup bindings without dispatching or counting dynamic stubs',async()=>{
  const {startupHost}=await import('../../web/host/startup.mjs');
  const w={memory:{buffer:new ArrayBuffer(65536)},guest:()=>0,capacity:()=>65536,
    cpu_bytes:()=>36,module_count:()=>1,regs:()=>0,module_table:()=>64};
  const services=[{words:n=>n==='Provided'?0:undefined,call(){assert.fail('unexpected execution');}}];
  const rows=['Provided','GetProcAddress','GetModuleHandleA','GetVersionExA','Absent','Late']
    .map((name,i)=>({name,dll:'kernel32.dll',stubVA:0x20000+16*i,iatRva:i===5?undefined:i*4}));
  const host=startupHost(w,rows,{services,modules:{}});
  assert.deepEqual(host.importGaps(),[{symbol:'kernel32.dll!Absent',iatRva:16}]);
  assert.equal(new Uint8Array(w.memory.buffer).some(Boolean),false);
});

test('completed counts include aliases exactly once per successful return, also with mutable providers',async()=>{
  const {startupHost}=await import('../../web/host/startup.mjs');
  for (const mutableBindings of [false,true]) {
    const buffer=new ArrayBuffer(0x40000),view=new DataView(buffer);
    const put=(p,v)=>view.setUint32(p,v,true);
    const w={memory:{buffer},guest:()=>0,capacity:()=>buffer.byteLength,pc:()=>view.getUint32(32,true),
      stop_reason:()=>2,cpu_bytes:()=>36,module_count:()=>1,regs:()=>0,module_table:()=>64};
    put(64,0x10000);
    put(68,0x1000);
    const rows=[0x20000,0x20010].map(stubVA=>({name:'Test',dll:'kernel32.dll',stubVA}));
    let result={pending:'wait',handle:1,deadline:Infinity};
    const host=startupHost(w,rows,{services:[{mutableBindings,words:()=>0,call:()=>result}]});
    const arm=pc=>{put(32,pc);put(16,0x30000);put(0x30000,0x10001);};
    arm(0x20000);
    assert.equal(host.handle().reason,'wait');
    assert.equal(host.completed().size,0);
    result=77;
    assert.equal(host.handle().eax,77);
    const before=host.completed();
    arm(0x20010);
    assert.equal(host.handle().eax,77);
    arm(0x20000);
    result={sequence:[]};
    assert.deepEqual(host.handle().sequence,[]);
    assert.equal(before.get('kernel32.dll!Test'),1);
    assert.deepEqual([...host.completed()],[['kernel32.dll!Test',2]]);
  }
});

test('fixed scalar bindings validate each frame before committing a return',async()=>{
  const {startupHost}=await import('../../web/host/startup.mjs');
  const buffer=new ArrayBuffer(0x40000),view=new DataView(buffer);
  const put=(p,v)=>view.setUint32(p,v,true);
  const w={memory:{buffer},guest:()=>0,capacity:()=>buffer.byteLength,pc:()=>view.getUint32(32,true),
    stop_reason:()=>2,cpu_bytes:()=>36,module_count:()=>1,regs:()=>0,module_table:()=>64};
  put(64,0x10000);
  put(68,0x1000);
  const rows=[0,1].map(stackWords=>({name:'TlsGetValue',dll:'kernel32.dll',stubVA:0x20000+16*stackWords,stackWords}));
  let calls=0;
  const locals={words:()=>1,scalar:()=> (thread,arg)=>{calls++;return thread+arg;}};
  const host=startupHost(w,rows,{locals});
  put(32,0x20000);
  put(16,0x30000);
  assert.throws(()=>host.handle(),/signature/);
  put(32,0x20010);
  assert.throws(()=>host.handle(),/return PC/);
  put(16,0x3fffc);
  assert.throws(()=>host.handle(),/stack/);
  assert.equal(calls,0);
  assert.equal(host.completed().size,0);
  put(16,0x30000);
  put(0x30000,0x10001);
  put(0x30004,11);
  assert.deepEqual(host.handle(2),{handled:true,pc:0x20010,symbol:'kernel32.dll!TlsGetValue',
    esp:0x30000,next:0x10001,eax:13});
  assert.equal(view.getUint32(16,true),0x30008);
  assert.equal(calls,1);
  assert.equal(host.completed().get('kernel32.dll!TlsGetValue'),1);
});

test('host rechecks the live stop word and EIP on every pending retry',async()=>{
  const {startupHost}=await import('../../web/host/startup.mjs');
  const buffer=new ArrayBuffer(0x40000),view=new DataView(buffer);
  const put=(p,v)=>view.setUint32(p,v,true);
  const unexpected=()=>assert.fail('redundant Wasm status query');
  const w={memory:{buffer},guest:()=>0,capacity:()=>buffer.byteLength,pc:unexpected,
    stop_reason:unexpected,stop_address:()=>80,cpu_bytes:()=>36,module_count:()=>1,
    regs:()=>0,module_table:()=>64};
  put(64,0x10000);
  put(68,0x1000);
  put(16,0x30000);
  put(32,0x20000);
  put(0x30000,0x10001);
  const rows=[{name:'Test',dll:'kernel32.dll',stubVA:0x20000}];
  let calls=0;
  const host=startupHost(w,rows,{services:[{words:()=>0,
    call:()=>++calls===1?{pending:'wait',handle:1,deadline:Infinity}:55}]});
  assert.throws(()=>host.handle(),/no pending host call/);
  put(80,2);
  assert.equal(host.handle().reason,'wait');
  put(80,6);
  assert.throws(()=>host.handle(),/no pending host call/);
  put(32,0x20001);
  put(80,2);
  assert.throws(()=>host.handle(),/unexpected import/);
  put(32,0x20000);
  assert.equal(host.handle().eax,55);
  assert.equal(calls,2);
  assert.equal(host.completed().get('kernel32.dll!Test'),1);
});

test('dense stdcall lookup matches exact addresses and falls back across holes',async()=>{
  const {startupHost}=await import('../../web/host/startup.mjs');
  const buffer=new ArrayBuffer(0x40000),view=new DataView(buffer);
  const put=(p,v)=>view.setUint32(p,v,true);
  const w={memory:{buffer},guest:()=>0,capacity:()=>buffer.byteLength,pc:()=>view.getUint32(32,true),
    stop_reason:()=>2,cpu_bytes:()=>36,module_count:()=>1,regs:()=>0,module_table:()=>64};
  put(64,0x10000);
  put(68,0x1000);
  put(0x30000,0x10001);
  w.dynamic_base=()=>0x30000;
  const rows=[0x20000,0x20010,0x20030,0x1fff0,0xfffffff0,0x30000,0x30010,0x30030]
    .map((stubVA,i)=>({stubVA,name:'Test'+i,dll:'kernel32.dll'}));
  const services=[{words:()=>0,call:name=>Number(name.slice(4))}];
  const host=startupHost(w,rows,{services});
  for (const [i,row] of rows.entries()) {
    put(32,row.stubVA);
    put(16,0x30000);
    assert.equal(host.handle().eax,i);
  }
  for (const pc of [0x20001,0x2001f,0x20020,0x30001,0x3001f,0x30020,0xfffffff1,0]) {
    put(32,pc);
    const before=buffer.slice(0);
    assert.throws(()=>host.handle(),/unexpected import/);
    assert.deepEqual(buffer,before);
  }
  assert.deepEqual([...host.completed().values()],rows.map(()=>1));
  assert.throws(()=>startupHost(w,[...rows,rows[0]],{services}),/invalid stub/);
});
