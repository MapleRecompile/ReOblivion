import {test} from 'node:test';
import assert from 'node:assert/strict';
import {mkdtemp,readdir,readFile,rm} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {playStops} from '../../tools/play_stops.mjs';

test('player traces retain only a validated address pair per Wasm and PC',async t=>{
  const dir=await mkdtemp(join(tmpdir(),'reoblivion-stop-'));
  t.after(()=>rm(dir,{recursive:true,force:true}));
  const profile='tes4-1.0.228-cb6aa2fb',wasmSha256='a'.repeat(64);
  const build={profile,wasm:{sha256:wasmSha256}};
  const save=playStops(dir,build);
  const sample={reason:'unmapped',pc:0x5d5b79,site:0x5d5a2b,wasmSha256,stack:['private']};
  for (const invalid of [{reason:'budget'},{pc:-1},{pc:2**32},{site:1.5},{wasmSha256:'b'.repeat(64)}])
    assert.equal(await save({...sample,...invalid}),400);
  assert.deepEqual(await readdir(dir),[]);
  assert.equal(await save(sample),201);
  assert.equal(await save({...sample,site:1}),204);
  assert.equal(await playStops(dir,build)({...sample,site:2}),204);
  const [name]=await readdir(dir);
  assert.deepEqual(JSON.parse(await readFile(join(dir,name))),{profile,wasmSha256,
    stop:{reason:'unmapped',pc:'0x005d5b79',site:'0x005d5a2b'}});
  const newer='b'.repeat(64);
  assert.equal(await playStops(dir,{profile,wasm:{sha256:newer}})({...sample,wasmSha256:newer}),201);
  assert.equal((await readdir(dir)).length,2);
});

test('indirect stop hints are bounded, redacted, and preserve different return sites',async t=>{
  const {indirectHints}=await import('../../web/host/indirect.mjs');
  const dir=await mkdtemp(join(tmpdir(),'reoblivion-indirect-'));
  t.after(()=>rm(dir,{recursive:true,force:true}));
  const wasmSha256='b'.repeat(64);
  const save=playStops(dir,{profile:'tes4-1.0.228-cb6aa2fb',wasm:{sha256:wasmSha256}});
  const view=new DataView(new ArrayBuffer(0xab0000)),registers=new Uint32Array(8);
  const base=0xa00000,pc=0x507720,esp=0x10000;
  registers[4]=esp;registers[1]=0x20000;registers[0]=base;
  view.setUint32(esp,0x50cbc4,true);
  view.setUint32(registers[1],base,true);
  for (let i=0;i<6;i++) view.setUint32(base+4*i,pc,true);
  const hints=()=>indirectHints({view,registers},{pc,esp});
  assert.equal(hints().candidates.length,4);
  view.setUint32(base+4,0,true);
  assert.deepEqual(hints(),{returnPC:0x50cbc4,candidates:[{base,offset:0}]});
  const sample={pc,site:pc,reason:'unmapped',wasmSha256,...hints()};
  for (const invalid of [{returnPC:0x20000},{candidates:[{base,offset:1}]},
    {candidates:[{base:0xaa15d4,offset:0}]},{candidates:Array(5).fill({base,offset:4})}])
    assert.equal(await save({...sample,...invalid}),400);
  sample.candidates[0].ptr=0x20000;
  assert.equal(await save(sample),201);
  assert.equal(await save(sample),204);
  assert.equal(await save({...sample,returnPC:0x50cdff}),201);
  const files=await readdir(dir);
  assert.equal(files.length,2);
  for (const file of files) {
    const {stop}=JSON.parse(await readFile(join(dir,file)));
    assert.deepEqual(stop.candidates,[{base:'0x00a00000',offset:0}]);
  }
  registers[4]=0xffffffff;
  assert.deepEqual(hints(),{});
});

test('diagnostic single stepping skips host stops, deduplicates edges and reports overflow',async()=>{
  const {traceIndirect}=await import('../../tools/analyze/indirect.mjs');
  const audit={imports:{wasmSha256:'a'},indirect:[{block:'0x401100',site:'0x401102'}]};
  const results=[0,0,2,0],targets=[0x401200,0x401200,0x401230];
  const w={run:n=>{assert.equal(n,1);return results.shift();},pc:()=>targets.shift(),last:()=>0x401100};
  assert.throws(()=>traceIndirect(w,audit,'b'),/wrong indirect/);
  const {driver,sample}=traceIndirect(w,audit,'a',{limit:1});
  assert.equal(driver.run(4),2);
  assert.equal(sample.overflow,false);
  assert.equal(driver.run(1),0);
  assert.equal(sample.overflow,true);
  assert.deepEqual(sample.edges,[{block:0x401100,site:0x401102,target:0x401200,hits:2}]);
});
