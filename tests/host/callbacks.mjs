// Exercise nested Wasm -> host -> guest calls using the real WndProc.
// The test owns the initial trigger, independent of later window services.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {createRuntime} from '../../web/host/runtime.mjs';

const config=async file=>JSON.parse(await readFile(file));
const {layout}=await config('generated/post/initializers/initializers.json');
const imports=await config('profiles/tes4-1.0.228-cb6aa2fb/imports.json');
const {instance:{exports:w}}=await WebAssembly.instantiate(await readFile('build/post/oblivion.wasm'),{});
function setup() {
  const req=(msg,data)=>({target:0x405b00,args:[0x66000000,msg,0,null],data});
  const trigger={words:n=>n==='GetVersionExA'?1:undefined,
    call(){return {sequence:(function*(){
      const reply=yield req(0x81,new Uint8Array(48));
      assert.equal(reply.eax,42);
      assert.equal(reply.data[0],17);
      return 1;
    })()};}};
  const receiver={dll:'user32.dll',words:n=>n==='DefWindowProcA'?4:undefined,
    call(name,[hwnd,msg,wp,lp]) {
      assert.equal(hwnd,0x66000000);
      if (msg===1) return {eax:41};
      rt.guest[lp]=17;
      return {sequence:(function*(){
        const {eax}=yield req(1,new Uint8Array(48));
        return eax+1;
      })()};
    }};
  const rt=createRuntime(w,{layout,imports,services:[trigger,receiver]});
  return rt;
}
const rt=setup();
const first=rt.step();
assert.equal(first.depth,1);
const second=rt.step();
assert.equal(second.depth,2);
assert.equal(rt.step().eax,41);
assert.equal(rt.step().eax,42);
const done=rt.step();
assert.equal(done.next,0x9641e2);
assert.equal(done.eax,1);
assert.equal(rt.registers[4],first.esp+8);
assert.equal(rt.stats().calls['user32.dll!DefWindowProcA'],2);
assert.equal(rt.stats().callbackDepth,0);
const bad=setup();
const frame=bad.step();
bad.guest[frame.esp]^=1;
bad.step(); bad.step(); bad.step();
assert.throws(()=>bad.step(),/corrupted caller/);
console.log('Nested original WndProc calls, stack data and corruption rejection verified');
