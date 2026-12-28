import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {mkdir,mkdtemp,rename,rm,writeFile} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {playBuild,interactiveBuild} from '../../tools/play_build.mjs';

test('promotion keeps active transfers pinned and rejects mismatched builds',async t=>{
  const dir=await mkdtemp(join(tmpdir(),'player-build-'));
  t.after(()=>rm(dir,{recursive:true,force:true}));
  const path=join(dir,'build/post'),init=join(dir,'generated/post/initializers');
  await mkdir(path,{recursive:true});
  await mkdir(init,{recursive:true});
  const layout=n=>writeFile(join(init,'initializers.json'),JSON.stringify({layout:{arena:n}}));
  const hash=bytes=>createHash('sha256').update(bytes).digest('hex');
  const put=async (data,sha256=hash(data))=>{
    await writeFile(join(path,'next'),data);
    await rename(join(path,'next'),join(path,'oblivion.wasm'));
    await writeFile(join(path,'objects.json'),JSON.stringify({
      profile:'tes4-1.0.228-cb6aa2fb',wasm:{path:'oblivion.wasm',sha256}}));
  };
  await layout(1);
  await put('first');
  const {acquire,capture}=await playBuild(dir);
  const a=await acquire();
  await put('other',hash('first'));
  await assert.rejects(acquire,/stale/);
  await put('other');
  const b=await acquire();
  for (const [{file,sha,size},expected] of [[a,'first'],[b,'other']]) {
    let data='';
    for await (const bytes of file.createReadStream({start:0})) data+=bytes;
    assert.equal(data,expected);
    assert.equal(sha,hash(expected));
    assert.equal(size,expected.length);
    assert.equal(await capture({reason:'unmapped',pc:1,site:2,wasmSha256:sha}),201);
  }
  await layout(2);
  await assert.rejects(acquire,/layout/);
  assert.equal(await capture({reason:'unmapped',pc:1,site:2,wasmSha256:hash('unknown')}),400);
});

test('independent trial pins its Wasm and only accepts a dispatch change',async t=>{
  const root=await mkdtemp(join(tmpdir(),'player-trial-'));
  t.after(()=>rm(root,{recursive:true,force:true}));
  const trial=join(root,'probe'),base=join(root,'build/post'),init=join(root,'generated/post/initializers');
  for (const path of [trial,base,init]) await mkdir(path,{recursive:true});
  await writeFile(join(init,'initializers.json'),'{"layout":{}}');
  const hash=data=>createHash('sha256').update(data).digest('hex');
  const put=async (path,data,extra=[])=>{
    await writeFile(join(path,'oblivion.wasm'),data);
    const objects=['driver.cpp','regions.cpp','initializers/initializers.cpp','page.cpp',...extra]
      .map(source=>({source,sha256:hash(source+(source==='driver.cpp'||source==='regions.cpp'?data:''))}));
    const build={profile:'tes4-1.0.228-cb6aa2fb',schema:1,objects,wasm:{path:'oblivion.wasm',sha256:hash(data)}};
    await writeFile(join(path,'objects.json'),JSON.stringify(build));
  };
  await put(base,'stable');
  const approved={baseline:hash('stable'),wide:hash('fast'),visits:hash('faster')};
  const choose=override=>interactiveBuild(root,override,approved);
  const wide=join(root,'build/fps-wide/candidate');
  assert.equal((await choose()).sha,hash('stable'));
  await mkdir(wide,{recursive:true});
  await put(wide,'unmeasured');
  assert.equal((await choose()).sha,hash('stable'));
  await put(wide,'fast');
  await writeFile(join(wide,'oblivion.wasm'),'broken');
  assert.equal((await choose()).sha,hash('stable'));
  await assert.rejects(choose(wide),/stale player Wasm/);
  await put(wide,'fast');
  const preferred=await choose();
  assert.equal(preferred.zones,723);
  assert.equal(preferred.sha,hash('fast'));
  assert.equal((await choose('')).sha,hash('stable'));
  await put(wide,'replacement');
  await assert.rejects(preferred.acquire,/trial changed/);
  assert.equal((await choose(wide)).sha,hash('replacement'));
  await put(wide,'fast');
  const visits=join(root,'build/fps-visits/candidate');
  await mkdir(visits,{recursive:true});
  await put(visits,'faster',['other.cpp']);
  assert.equal((await choose()).sha,hash('fast'));
  await put(visits,'faster');
  const fastest=await choose();
  assert.equal(fastest.zones,1439);
  assert.equal(fastest.sha,hash('faster'));
  assert.equal((await choose(wide)).sha,hash('fast'));
  assert.equal((await choose('')).sha,hash('stable'));
  await writeFile(join(visits,'oblivion.wasm'),'damaged');
  assert.equal((await choose()).sha,hash('fast'));
  await assert.rejects(fastest.acquire,/stale player Wasm/);
  await put(visits,'faster');
  await put(base,'next');
  assert.equal((await choose()).sha,hash('next'));
  await put(base,'stable');
  await put(trial,'fast');
  const service=await playBuild(root,trial);
  assert.equal(service.sha,hash('fast'));
  assert.equal((await playBuild(root)).sha,hash('stable'));
  await put(trial,'alt');
  await assert.rejects(service.acquire,/trial changed/);
  await put(trial,'fast',['driver.cpp']);
  await assert.rejects(service.acquire,/invalid dispatch/);
  await put(trial,'fast',['other.cpp']);
  await assert.rejects(service.acquire,/incompatible dispatch/);
  await put(trial,'stable');
  await assert.rejects(service.acquire,/incompatible dispatch/);
});
