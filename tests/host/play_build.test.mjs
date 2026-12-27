import {test} from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {mkdir,mkdtemp,rename,rm,writeFile} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {playBuild} from '../../tools/play_build.mjs';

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
