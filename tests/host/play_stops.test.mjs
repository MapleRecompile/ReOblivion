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
