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
