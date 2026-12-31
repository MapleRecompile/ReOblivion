// Exercise the original lookup, parser and command bodies without WinMain,
// a game installation, a save, a renderer or a window.
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
import {join} from 'node:path';
import {createRuntime} from '../../web/host/runtime.mjs';
import {legacyMenu} from '../../web/host/menu_settings.mjs';
import {load} from '../../tools/perf/trial_wasm.mjs';

const dir=process.argv[2]??'build/release';
const {w}=await load(dir);
const {layout}=JSON.parse(await readFile('generated/release/engine/initializers/initializers.json'));
const imports=JSON.parse(await readFile('profiles/tes4-1.0.228-cb6aa2fb/imports.json'));
const rt=createRuntime(w,{layout,imports});
const original=globalThis.fetch;
let supplement;
try {
  globalThis.fetch=async()=>new Response(await readFile(join(dir,'menu_blocks_local.mjs')));
  supplement=await legacyMenu(w);
} finally {globalThis.fetch=original;}
const r=new Uint32Array(w.memory.buffer,w.regs(),9),g=rt.guest;
const get=p=>rt.view.getUint32(p,true),put=(p,x)=>rt.view.setUint32(p,x,true);
const str=p=>Buffer.from(g.subarray(p,p+64)).toString('ascii').split('\0')[0];
const sp=0x19010000,ret=0x50cbc4,buf=0x19040000;
const output=[];

// The CRT's C-locale slot is normally created before the first command.
const tls=0x190a0000,index=rt.locals.call('TlsAlloc',[],1).eax;
put(0xad3c4c,index);
put(0xb54658,get(0x9eb1e0));
put(0xb54a84,tls+0x100);
put(tls+0x60,get(0xb54a84));
put(tls+0x64,get(0xad382c));
function call(pc,...args) {
  w.enter(pc);
  assert.equal(rt.locals.call('TlsSetValue',[index,tls],1).eax,1);
  r[4]=sp;
  g.fill(0,sp-8192,sp+128);
  put(sp,ret);
  args.forEach((x,i)=>put(sp+4+i*4,x));
  for (let i=0;r[8]!==ret;i++) {
    assert.ok(i<250000,'guest call did not return');
    if (r[8]===0x56cf70) {
      // Observe the console's printf arguments without creating a UI.
      output.push([str(get(r[4]+4)),str(get(r[4]+8))]);
      r[8]=get(r[4]);r[4]+=4;
      continue;
    }
    const result=w.run(1);
    if (!result) continue;
    if (result===2) {
      assert.equal(rt.step(1).handled,true);
      continue;
    }
    assert.equal(result,3,r[8].toString(16));
    assert.equal(supplement(w.regs(),w.guest()),1,r[8].toString(16));
  }
  assert.equal(r[4],sp+4);
  return r[0];
}

const commands=new Map(),handlers=new Set();
for (let i=0;i<131;i++) {
  const entry=call(0x4f2ad0,0x100+i);
  assert.equal(entry,0xab6ee0+i*40);
  const handler=get(entry+24);
  handlers.add(handler);
  assert.equal(get(entry+28),0x4f3d90);
  for (const at of [entry,entry+4]) if (get(at)) {
    const name=str(get(at)).toLowerCase();
    if (name) commands.set(name,entry);
  }
}
assert.equal(handlers.size,129);
assert.equal(call(0x4f2ad0,0x183),0);
assert.equal(commands.get('tgm'),commands.get('togglegodmode'));
assert.equal(get(commands.get('tgm')+24),0x4f77a0);
for (const name of ['tgm','togglegodmode']) {
  assert.equal(call(get(commands.get(name)+24))&255,1);
  assert.equal(g[0xae475f],Number(name==='tgm'));
}
assert.deepEqual(output,[['God Mode %s','enabled.'],['God Mode %s','disabled.']]);

// The invalid argument path formats a diagnostic using the CRT heap.
w.enter(Number(imports.find(i=>i.name==='HeapCreate').stubVA));
r[4]=sp;
put(sp,ret);put(sp+4,0);put(sp+8,0);put(sp+12,0);
assert.equal(rt.step(1).handled,true);
assert.ok(r[0]);
put(0xb54cdc,r[0]);

function parse(name,text) {
  const entry=commands.get(name);
  g.fill(0,buf,buf+0x2000);
  g.set(Buffer.from(text+'\0'),buf+4);
  const ok=call(get(entry+28),get(entry+16)>>>16,get(entry+20),buf,buf+0x1000);
  return [ok&255,...g.slice(buf+0x20c,buf+0x20c+get(buf+0x40c))];
}
assert.deepEqual(parse('tai',''),[1,0,0]);
// Pass the compiled empty argument list through the real command
// handlers. The synthetic world has no selected reference or loaded cell.
put(0xad51b0,buf+0x4000);
for (const [name,flag] of [['tai',0xae4ce4],['tcai',0xabfebc],['tcl',0xad730c]]) {
  const entry=commands.get(name),initial=g[flag];
  for (const expected of [initial^1,initial]) {
    put(buf+0x3000,0);
    assert.equal(call(get(entry+24),get(entry+20),buf+0x20c,0,0,buf+0x1000,0,buf+0x2000,buf+0x3000)&255,1,name);
    assert.equal(g[flag],expected,name);
  }
}
assert.deepEqual(parse('help',''),[1,0,0]);
assert.deepEqual(parse('fov','85'),[1,1,0,110,85,0,0,0]);
assert.deepEqual(parse('tmm','1'),[1,1,0,110,1,0,0,0]);
assert.deepEqual(parse('fov',''),[0,1,0]);
const cell='ICMarketDistrict';
assert.deepEqual(parse('coc',cell),[1,1,0,cell.length,0,...Buffer.from(cell)]);
w.enter(0x4f77a1);
assert.equal(supplement(w.regs(),w.guest()),0);
assert.equal(w.pc(),0x4f77a1);
console.log('131 console records, god mode, AI, combat AI, collision, optional, numeric, missing and string arguments passed');
